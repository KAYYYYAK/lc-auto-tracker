class Solution {
public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};

        vector<string> mappings = {"abc", "def",  "ghi", "jkl",
                                   "mno", "pqrs", "tuv", "wxyz"};

        int total = 1;
        for (char digit : digits) {
            total *= static_cast<int>(mappings[digit - '2'].size());
        }

        vector<string> ans(total, "");
        int stride = total;

        for (char digit : digits) {
            const string& letters = mappings[digit - '2'];
            int k = static_cast<int>(letters.size());
            stride /= k;

            for (int i = 0; i < total; ++i) {
                ans[i] += letters[(i / stride) % k];
            }
        }

        return ans;
    }
};