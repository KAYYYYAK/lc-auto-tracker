class Solution {
public:
    vector<string> generateParenthesis(int n) {
        vector<string> ans;
        return dfs(2 * n, 0, n);
    }

private:
    vector<string> dfs(int restNum, int openNum, int restOpenNum) {
        if (restNum == 0)
            return {""};
        if (openNum == 0 && restNum > 0) {
            auto ans = dfs(restNum - 1, openNum + 1, restOpenNum - 1);
            for (auto& ele : ans)
                ele = "(" + ele;
            return ans;
        } else if (restOpenNum == 0) {
            vector<string> ans = {""};
            while (restNum--) {
                ans[0] += ")";
            }
            return ans;
        } else {
            vector<string> ans;
            auto firstOpen = dfs(restNum - 1, openNum + 1, restOpenNum - 1);
            for (auto& ele : firstOpen) {
                ans.push_back("(" + ele);
            }
            auto firstClose = dfs(restNum - 1, openNum - 1, restOpenNum);
            for (auto& ele : firstClose) {
                ans.push_back(")" + ele);
            }
            return ans;
        }
    }
};