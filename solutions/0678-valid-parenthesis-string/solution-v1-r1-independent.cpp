class Solution {
public:
    bool checkValidString(string s) {
        if(s.empty())
            return true;
        vector<int> temp(s.size() + 1, -1);
        vector<vector<int>> dp(s.size() + 1, temp);
        return bfs(0, s, 0, dp);
    }

    bool bfs(int leftParenthesisSize, string& s, int loc,
             vector<vector<int>>& dp) {
        if (dp[loc][leftParenthesisSize] != -1)
            return dp[loc][leftParenthesisSize] == 1;
        int leftSize = leftParenthesisSize;
        for (int i = loc; i < s.size(); ++i) {
            if (s[i] == '(')
                ++leftSize;
            if (s[i] == ')') {
                if (leftSize == 0) {
                    dp[loc][leftParenthesisSize] = 0;
                    return false;
                }
                --leftSize;
            }
            if (s[i] == '*') {
                bool ans = bfs(leftSize, s, i + 1, dp) ||
                       bfs(leftSize + 1, s, i + 1, dp) ||
                       (leftSize > 0 &&
                        bfs(leftSize - 1, s, i + 1, dp));
                dp[loc][leftParenthesisSize] = ans;
                return ans;
            }
        }
        dp[loc][leftParenthesisSize] = (leftSize ==0);
        return leftSize == 0;
    }
};