class Solution {
public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};

        vector<string> mappings = {"abc", "def",  "ghi", "jkl",
                                   "mno", "pqrs", "tuv", "wxyz"};
        vector<string> ans = {""};

        for (char digit : digits) {
            const string& letters = mappings[digit - '2'];
            vector<string> next;
            next.reserve(ans.size() * letters.size());

            for (const string& prefix : ans) {
                for (char ch : letters) {
                    next.push_back(prefix + ch);
                }
            }
            ans = std::move(next);
        }

        return ans;
    }
};