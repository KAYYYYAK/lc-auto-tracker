class Solution {
public:
    int change(int amount, vector<int>& coins) {
        sort(coins.begin(), coins.end());
        vector<unsigned long long> dp(amount + 1, 0);
        dp[0] = 1;
        for (int i = 0; i < coins.size(); ++i) {
            // cout << "i: " << i << endl;
            for (int j = coins[i]; j <= amount; ++j) {
                // cout << "j: " << j << endl;
                if (j - coins[i] >= 0) {
                    dp[j] += dp[j - coins[i]];
                }
            }
            
        }
        return dp[amount];
    }
};