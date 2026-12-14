class Solution {
public:
    bool checkInclusion(string s1, string s2) {
        if (s1.size() > s2.size())
            return false;
        int count[26] = {0};
        for (int i = 0; i < s1.size(); ++i) {
            ++count[s1[i] - 'a'];
        }

        int misNum = 0;
        for (int i = 0; i < s2.size(); ++i) {
            if (count[s2[i] - 'a'] <= 0)
                ++misNum;
            --count[s2[i] - 'a'];
            if (i >= s1.size()) {
                if (count[s2[i - s1.size()] - 'a'] < 0) {
                    --misNum;
                }
                ++count[s2[i - s1.size()] - 'a'];
            }
            if (i >= s1.size() - 1 && misNum == 0)
                return true;
        }
        return false;
    }
};