class Solution {
public:
    bool checkValidString(string s) {
        int minOpen = 0;
        int maxOpen = 0;
        for (int i = 0; i < s.size(); ++i) {
            if (s[i] == '(') {
                ++minOpen;
                ++maxOpen;
            } else if (s[i] == ')') {
                --minOpen;
                --maxOpen;
                minOpen = max(minOpen, 0);
                if (maxOpen < 0)
                    return false;
            } else {
                --minOpen;
                ++maxOpen;
                minOpen = max(minOpen, 0);
            }
        }
        return minOpen == 0;
    }
};