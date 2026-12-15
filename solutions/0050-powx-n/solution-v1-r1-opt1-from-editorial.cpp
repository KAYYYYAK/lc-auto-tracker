class Solution {
public:
    double myPow(double x, int n) {
        if (n == 0) {
            return 1.0;
        }
        long long exp = n;
        bool neg = false;
        if (exp < 0) {
            exp = -exp;
            neg = true;
        }

        double ans = 1.0;
        while (exp > 0) {
            if (exp & 1LL) {
                ans *= x;
            }
            x *= x;
            exp >>= 1;
        }
        return neg ? (1.0 / ans) : ans;
    }
};