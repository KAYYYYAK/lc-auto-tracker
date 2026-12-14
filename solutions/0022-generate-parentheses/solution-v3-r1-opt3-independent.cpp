class Solution {
public:
    vector<string> generateParenthesis(int n) {
        vector<string> ans;
        string curr;
        curr.reserve(2 * n);
        backtrack(n, 0, 0, curr, ans);
        return ans;
    }

private:
    void backtrack(int n, int open, int close, string& curr, vector<string>& ans) {
        if (static_cast<int>(curr.size()) == 2 * n) {
            ans.push_back(curr);
            return;
        }
        if (open < n) {
            curr.push_back('(');
            backtrack(n, open + 1, close, curr, ans);
            curr.pop_back();
        }
        if (close < open) {
            curr.push_back(')');
            backtrack(n, open, close + 1, curr, ans);
            curr.pop_back();
        }
    }
};