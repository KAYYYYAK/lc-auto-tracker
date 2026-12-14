class Solution {
public:
    vector<string> generateParenthesis(int n) {
        vector<vector<string>> dp(n + 1);
        dp[0] = {""};
        dp[1] = {"()"};
        for (int i = 2; i <= n; i++) {
            set<string> nextAns;
            for (auto& str : dp[i - 1]) {
                int leftNum = 1;
                for (int j = 0; j < str.size(); ++j) {
                    if (str[j] == '(')
                        ++leftNum;
                    else
                        leftNum--;
                    if (leftNum > 0) {
                        string newStr = "(" + str.substr(0, j) + ")" +
                                        str.substr(j, str.size() - j);
                        if (isLeagal(newStr))
                            nextAns.insert(newStr);
                    }
                }
            }
            for (auto ele : nextAns) {
                dp[i].push_back(ele);
            }
        }
        return dp[n];
    }

private:
    bool isLeagal(string str) {
        int count = 0;
        for (auto ch : str) {
            if (ch == '(')
                ++count;
            else
                --count;

            if (count < 0)
                return false;
        }
        return count == 0;
    }
};