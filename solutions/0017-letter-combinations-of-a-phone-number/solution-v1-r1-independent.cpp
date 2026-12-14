class Solution {
public:
    vector<string> letterCombinations(string digits) {
        vector<string> mappings = {"abc", "def",  "ghi", "jkl",
                                   "mno", "pqrs", "tuv", "wxyz"};

        int size = 1;
        for (auto digit : digits) {
            if (digit == '7' || digit == '9')
                size *= 4;
            else
                size *= 3;
        }
        // ans.reverve(size);
        vector<string> ans(size, "");

        int round;
        if (digits[0] == '7' || digits[0] == '9')
            round = 4;
        else
            round = 3;

        if (digits.size() == 1) {
            vector<string> small;
            small.reserve(round);
            for (int i = 0; i < round; ++i) {
                small.push_back(string(1, mappings[digits[0] - '2'][i]));
                // cout << " " << string(1, mappings[digits[0] - '2'][i]);
            }
            return small;
        }

        auto temp = letterCombinations(digits.substr(1));
        int tempIndex = 0;
        for (int i = 0; i < size; ++i) {

            ans[i] =
                mappings[digits[0] - '2'][i / (size / round)] + temp[tempIndex];
            tempIndex++;
            tempIndex = tempIndex % temp.size();
        }

        // for (int i = 0; i < size; ++i) {
        //     int total = size;
        //     int temp = i;
        //     cout<<"index: " <<i<<endl;
        //     for (auto digit : digits) {
        //         int round;
        //         if (digit == '7' || digit == '9')
        //             round = 4;
        //         else
        //             round = 3;
        //         cout<<digit<<" digit: "<<(temp/total) % round<<endl;
        //         ans[i] += mappings[digit - '2'][(temp/total) % round];
        //         total = total/round;
        //     }

        //     cout<<"index i "<< ans[i]<<endl;
        // }
        return ans;
    }
};