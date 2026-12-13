#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""为 solutions/<题目>/ 里新增或代码有改动的题解生成 AI 复杂度评审。

输出：solutions/<题目>/ai-review.md
文件头带 `<!-- ai-review-meta: source-sha256:... -->`，源码未变且已有评审完整则跳过，
因此重试循环 / 重复触发都不会重复调用 LLM（幂等，不重复计费）。

完整性校验：LLM 偶尔只回一段开头就截断（695 曾只剩 66 字）。这类残文不落盘、
不写 sha，下次触发自动重生成；已存的残缺评审（sha 对得上但正文不完整）也会被识别并重生成，
不会像以前那样被 sha 命中后永久跳过。

手写笔记不受影响（notes.md），本脚本只写 ai-review.md。
"""
from __future__ import annotations

import json
import os
import sys
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))

from tools.solutions import (  # noqa: E402
    AI_REVIEW_FILE,
    META_FILE,
    pick_code_file,
    read_meta,
    sha256_text,
)
from tools.catalog import AI_META_PREFIX, solutions_root  # noqa: E402

PROMPT = """请作为资深算法面试官，对以下 LeetCode AC 代码进行精炼分析（用中文 Markdown 输出）：
1. **时间复杂度**：给出 Big-O 及一句话推导；
2. **空间复杂度**：给出 Big-O（区分额外辅助空间与输出空间）；
3. **最优性判断**：是否已达理论最优？若非最优请指出更优解思路；
4. **工程与常数项体检**：检查引用传参(&)防深拷贝、容器选型、整数溢出或极端边界；
5. **30秒面试口述话术**：提炼核心不变量与复杂度结论。

文件路径: {path}
```
{code}
```"""


def sha_of(code: str) -> str:
    return sha256_text(code)[:16]


def existing_sha(review_path: Path) -> str | None:
    if not review_path.exists():
        return None
    try:
        first = review_path.read_text(encoding="utf-8").splitlines()[:3]
    except Exception:
        return None
    for line in first:
        if line.startswith(AI_META_PREFIX):
            body = line[len(AI_META_PREFIX):]
            for part in body.split():
                if part.startswith("source-sha256:"):
                    return part.split(":", 1)[1].strip()
    return None


MIN_REVIEW_CHARS = 300


# 完整回答的结尾：句号/问号/感叹号、引号收尾（…风险。”）、括号、代码围栏、粗体收尾等都算正常收束。
_REVIEW_ENDINGS = ("。", ".", "！", "!", "？", "?", "」", "』", "”", '"', "'", "）", ")", "]", "}", "```", "**", "*", "`")


def is_complete_review(text) -> bool:
    """评审是否完整：五段式 prompts 的正常产出实际在 500~1300 字且必含时间/空间复杂度；
    66 字的截断残文（只有开场白）必然不满足。结尾检查不分长短：703 曾在第 5 段话术
    中间断句（956 字、断在「在维护过程中」），739 曾断在「面试者」——被截断的回答
    无论多长都不会以正常标点收尾。"""
    b = (text or "").strip()
    if len(b) < MIN_REVIEW_CHARS:
        return False
    if "时间" not in b or "空间" not in b:
        return False
    if not b.endswith(_REVIEW_ENDINGS):
        return False
    return True


def existing_review_incomplete(review_path: Path) -> bool:
    """已存评审是否残缺（含文件不存在/为空）。sha 命中但正文残缺时必须重生成，
    否则残文会被永久跳过（695 的故障形态）。
    注意：这里直接读文件，不要用 read_ai_review——它的参数是目录、内部会再拼 AI_REVIEW_FILE。"""
    if not review_path.exists():
        return True
    try:
        text = review_path.read_text(encoding="utf-8").strip()
    except Exception:
        return True
    if text.startswith(AI_META_PREFIX) and "-->" in text:
        text = text.split("-->", 1)[-1].strip()
    return not is_complete_review(text)


def http_detail(exc) -> str:
    try:
        body = exc.read().decode("utf-8", "replace")[:400].replace("\n", " ")
    except Exception:
        body = ""
    return f"{exc} body={body!r}"


def call_llm(prompt: str, env: dict) -> str:
    gemini_key = env.get("GEMINI_API_KEY", "").strip()
    openai_key = env.get("OPENAI_API_KEY", "").strip()
    deepseek_key = env.get("DEEPSEEK_API_KEY", "").strip()
    glm_key = env.get("GLM_API_KEY", "").strip()

    if gemini_key:
        model = env.get("GEMINI_MODEL", "").strip() or "gemini-3.5-flash-lite"
        body = json.dumps({"contents": [{"parts": [{"text": prompt}]}]}).encode()
        req = urllib.request.Request(
            f"https://generativelanguage.googleapis.com/v1beta/models/{model}:generateContent",
            data=body,
            headers={"Content-Type": "application/json", "x-goog-api-key": gemini_key},
        )
        with urllib.request.urlopen(req, timeout=60) as resp:
            data = json.loads(resp.read().decode())
        cand = data["candidates"][0]
        finish = cand.get("finishReason")
        if finish and finish != "STOP":
            raise RuntimeError(f"Gemini response truncated (finishReason={finish})")
        return cand["content"]["parts"][0]["text"]

    if glm_key:
        model = env.get("GLM_MODEL", "").strip() or "glm-5.3-flashx"
        urls = [u for u in [env.get("GLM_BASE_URL", "").strip()] if u] + [
            "https://open.bigmodel.cn/api/paas/v4/chat/completions",
            "https://api.z.ai/api/paas/v4/chat/completions",
        ]
        payload = json.dumps(
            {"model": model, "messages": [{"role": "user", "content": prompt}], "temperature": 0.2}
        ).encode()
        last = "unknown"
        for url in dict.fromkeys(urls):
            req = urllib.request.Request(
                url, data=payload,
                headers={"Content-Type": "application/json", "Authorization": f"Bearer {glm_key}"},
            )
            try:
                with urllib.request.urlopen(req, timeout=60) as resp:
                    choice = json.loads(resp.read().decode())["choices"][0]
                if choice.get("finish_reason") == "length":
                    raise RuntimeError("GLM response truncated (finish_reason=length)")
                return choice["message"]["content"]
            except Exception as exc:  # noqa: BLE001
                last = http_detail(exc)
        raise RuntimeError(f"all GLM endpoints failed: {last}")

    if deepseek_key or openai_key:
        is_ds = bool(deepseek_key)
        url = "https://api.deepseek.com/chat/completions" if is_ds else "https://api.openai.com/v1/chat/completions"
        key = deepseek_key or openai_key
        model = "deepseek-chat" if is_ds else "gpt-4o-mini"
        payload = json.dumps(
            {"model": model, "messages": [{"role": "user", "content": prompt}], "temperature": 0.2}
        ).encode()
        req = urllib.request.Request(
            url, data=payload,
            headers={"Content-Type": "application/json", "Authorization": f"Bearer {key}"},
        )
        with urllib.request.urlopen(req, timeout=60) as resp:
            choice = json.loads(resp.read().decode())["choices"][0]
        if choice.get("finish_reason") == "length":
            raise RuntimeError("LLM response truncated (finish_reason=length)")
        return choice["message"]["content"]

    return ""


def generate_review(prompt: str, env: dict, attempts: int = 2) -> str:
    """调用 LLM 并校验完整性：截断/残缺响应不算成功，重试 attempts 次；
    全部失败抛 RuntimeError（由调用方记为 failed 且不落盘，下次触发自动再试）。"""
    last_err = "empty response"
    for _ in range(attempts):
        try:
            text = call_llm(prompt, env)
        except Exception as exc:  # noqa: BLE001
            last_err = str(exc)
            continue
        if is_complete_review(text):
            return text.strip()
        last_err = f"incomplete response ({len((text or '').strip())} chars)"
    raise RuntimeError(last_err)


def main() -> int:
    env_keys = ("GEMINI_API_KEY", "OPENAI_API_KEY", "DEEPSEEK_API_KEY", "GLM_API_KEY")
    has_key = any(os.environ.get(k, "").strip() for k in env_keys)

    root = solutions_root()
    if not root.is_dir():
        print("no solutions directory, nothing to review")
        return 0

    targets = []
    for dpath in sorted(p for p in root.iterdir() if p.is_dir()):
        rounds = read_meta(dpath)
        if not rounds:
            continue
        picked = pick_code_file(dpath, rounds[-1].get("lang"))
        if not picked:
            continue
        code_file = dpath / picked
        try:
            code = code_file.read_text(encoding="utf-8")
        except Exception:
            continue
        cur = sha_of(code)
        prev = existing_sha(dpath / AI_REVIEW_FILE)
        if prev == cur and not existing_review_incomplete(dpath / AI_REVIEW_FILE):
            print(f"skip (unchanged): {dpath.name}")
            continue
        if prev == cur:
            print(f"regenerate (incomplete existing review): {dpath.name}")
        targets.append((dpath, code_file, code, cur))

    print(f"AI review targets: {', '.join(t[0].name for t in targets) if targets else '(none)'}")
    if not targets:
        return 0

    if not has_key:
        print(
            "::warning::AI review skipped (no provider key) - indexes will still be rebuilt. "
            "Add a repo Secret named one of: GEMINI_API_KEY / OPENAI_API_KEY / DEEPSEEK_API_KEY / GLM_API_KEY"
        )
        return 0

    written, failed = [], []
    for dpath, code_file, code, cur in targets:
        try:
            # 校验完整性并重试：截断残文绝不落盘（落盘并记 sha 后会被永久跳过）。
            review = generate_review(PROMPT.format(path=code_file.as_posix(), code=code), os.environ)
        except Exception as exc:  # noqa: BLE001
            failed.append(f"{code_file.as_posix()}: {exc}")
            print(f"LLM review failed for {code_file}: {exc}")
            continue
        out = dpath / AI_REVIEW_FILE
        out.write_text(f"{AI_META_PREFIX} source-sha256:{cur} -->\n{review}\n", encoding="utf-8")
        written.append(out.as_posix())
        print(f"reviewed: {out}")

    summary = os.environ.get("GITHUB_STEP_SUMMARY")
    if summary:
        with open(summary, "a", encoding="utf-8") as fh:
            fh.write("## 🤖 AI Review\n\n")
            fh.write(f"- Targets: **{len(targets)}** | Written: **{len(written)}** | Failed: **{len(failed)}**\n")
            for path in written:
                fh.write(f"- ✅ {path}\n")
            for fail in failed:
                fh.write(f"- ❌ {fail}\n")

    if failed:
        print("::error::AI review FAILED for: " + " | ".join(f.replace("\n", " ") for f in failed))
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
