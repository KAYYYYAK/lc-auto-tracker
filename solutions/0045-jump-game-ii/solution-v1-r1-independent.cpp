class Solution {
public:
    int jump(vector<int>& nums) {
        vector<int> dp(nums.size() + 1, INT_MAX);
        dp[0] = 0;
        for (int i = 0; i < nums.size(); ++i) {
            // cout << "dpi " << i << " " << dp[i] << endl;
            for (int j = i; j <= i + nums[i] && j <= nums.size(); ++j) {
                dp[j] = min(dp[j], dp[i] + 1);
                // cout << "dpj " << j << " " << dp[j] << endl;
            }
        }
        return dp[nums.size() - 1];
    }
};