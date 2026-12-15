class Solution {
public:
/*
swap 原地交换方案的核心思想是：把同一个 nums 数组切分成“已选前缀”和“待选后缀”，通过交换元素位置来决定“当前这一格（idx）由谁来坐”，从而省掉 path 路径数组和 used 标记数组。

1. 怎么切分数组？（关键不变量）
在递归函数 dfs(idx, nums, ans) 中，始终维持一个状态划分：

[0, idx - 1]：已经确定好位置的前缀（本层及更深层不再改动这一段）。

[idx, n - 1]：当前层还能挑谁放到 idx 位置的待选后缀。

当 idx == n 时，说明 0 .. n-1 每一个位置都已经落定，当前 nums 就是一条完整的排列，直接 ans.push_back(nums)。

2. 手算走一遍 nums = [1, 2, 3]
看清“交换 → 递归 → 换回来”是如何把整棵树走完的：

第 0 层（idx = 0），待选 [1, 2, 3]，决定下标 0 放谁：

i = 0：swap(nums[0], nums[0]) → [1, 2, 3]，进入 idx = 1：

idx = 1, i = 1：swap(1, 1) → [1, 2, 3] → idx = 2 → [1, 2, 3]、[1, 3, 2]。

idx = 1, i = 2：swap(2, 3) → [1, 3, 2] → idx = 2 → [1, 3, 2]、[1, 2, 3]。

（注意：在 idx = 2 走完后，必须 swap 换回来，否则回到 idx = 1 时数组顺序已经被改乱了！）

回到 idx = 0，把刚才 i = 0 的操作还原，接着试 i = 1：

swap(nums[0], nums[1]) → 把 2 换到首位，变成 [2, 1, 3]，进入 idx = 1 枚举 2 开头的所有排列（[2, 1, 3]、[2, 3, 1]）。

结束后再 swap(nums[0], nums[1]) 换回 [1, 2, 3]。

回到 idx = 0，再试 i = 2：

swap(nums[0], nums[2]) → 把 3 换到首位，变成 [3, 2, 1]，进入 idx = 1 枚举 3 开头的所有排列（[3, 2, 1]、[3, 1, 2]）。

结束后再 swap(nums[0], nums[2]) 换回原状。

3. 为什么效率高、代码短？
零路径拷贝与 pop_back：不用单独维护 vector<int> path 跟着递归深浅做 push_back / pop_back，到达叶子时 nums 本身就是完整排列。

零 used 标记数组：因为“已选”都在 0 .. idx - 1，“可选”都在 idx .. n - 1，下标区间天然互斥，根本不需要 used 数组记录谁被用过。

回溯现场恢复极其对称：每次 swap(nums[idx], nums[i]) 之后，只要在递归返回后再调用一次完全相同的 swap(nums[idx], nums[i])，就能把数组恢复到进入这一轮循环前的状态。

4. 使用 swap 方案的两个注意事项
输出顺序不是字典序：由于 swap 会打乱后缀的相对顺序，结果顺序和常规 used 写法不同（LeetCode 46 题目允许任意顺序返回，所以完全没问题）。

如果数组里有重复元素（LeetCode 47），直接 swap 会产生重复排列：因为同一个值可能被多次交换到 idx 位置。去重时通常改用排序 + used 数组（或每层用 unordered_set<int> 记录本层已换到 idx 的数值并跳过），逻辑上比 used 版多一层去重判断。
*/
    vector<vector<int>> permute(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        int total = 1;
        for (int i = 2; i <= n; ++i) total *= i;

        vector<vector<int>> ans;
        ans.reserve(total);
        dfs(0, nums, ans);
        return ans;
    }

private:
    void dfs(int idx, vector<int>& nums, vector<vector<int>>& ans) {
        if (idx == static_cast<int>(nums.size())) {
            ans.push_back(nums);
            return;
        }

        for (int i = idx; i < static_cast<int>(nums.size()); ++i) {
            swap(nums[idx], nums[i]);
            dfs(idx + 1, nums, ans);
            swap(nums[idx], nums[i]);
        }
    }
};