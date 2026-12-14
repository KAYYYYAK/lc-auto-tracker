class Solution {
public:
    // big interger implementation
    string multiply(string num1, string num2) {
        if (num1 == "0" || num2 == "0")
            return "0";
        int size1 = static_cast<int>(num1.size());
        int size2 = static_cast<int>(num2.size());

        vector<int> n1(size1);
        vector<int> n2(size2);
        // reverse the number for convinience of calculation
        for (int i = 0; i < size1; ++i) {
            n1[size1 - 1 - i] = num1[i] - '0';
        }
        for (int i = 0; i < size2; ++i) {
            n2[size2 - 1 - i] = num2[i] - '0';
        }
        vector<int> ansInt(size1 + size2, 0);

        for (int i = 0; i < size1; ++i) {
            for (int j = 0; j < size2; ++j) {
                int mult = n1[i] * n2[j] + ansInt[i + j];
                ansInt[i + j] = (mult) % 10;
                ansInt[i + j + 1] += mult / 10;
            }
        }
        string ansStr = "";
        ansStr.reserve(size1 + size2);
        bool prefix0 = true;
        for (int i = size1 + size2 - 1; i >= 0; --i) {
            if (prefix0 && ansInt[i] == 0)
                continue;
            if (ansInt[i] != 0)
                prefix0 = false;
            ansStr.push_back(static_cast<char>('0' + ansInt[i]));
        }
        return ansStr == "" ? "0" : ansStr;
    }
};