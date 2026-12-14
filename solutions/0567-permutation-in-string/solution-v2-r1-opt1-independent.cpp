class Solution {
public:
    bool checkInclusion(string s1, string s2) {
        int n1 = static_cast<int>(s1.size());
        int n2 = static_cast<int>(s2.size());
        if (n1 > n2)
            return false;
                if (n1 == 0)
            return true;
        int count[26] = {0};
        for (int i = 0; i < n1; ++i) {
            ++count[s1[i] - 'a'];
        }

        int surplus = 0;
        for (int i = 0; i < n2; ++i) {
            if (count[s2[i] - 'a'] <= 0)
                ++surplus;
            --count[s2[i] - 'a'];
            if (i >= n1) {
                if (count[s2[i - n1] - 'a'] < 0) {
                    --surplus;
                }
                ++count[s2[i - n1] - 'a'];
            }
            if (i >= n1 - 1 && surplus == 0)
                return true;
        }
        return false;
    }
};