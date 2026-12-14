class Solution {
public:
    bool canPartition(vector<int>& nums) {
        int totalSum = 0;
        int maxVal = 0;
        for (const auto num : nums) {
            totalSum += num;
            maxVal = max(maxVal, num);
        }
        if (totalSum % 2 == 1 || maxVal * 2 > totalSum)
            return false;
        int target = totalSum / 2;
        vector<bool> dp(target + 1, false);
        dp[0] = true;
        for (int i = 0; i < nums.size(); ++i) {
            for (int j = target; j >= nums[i]; --j) {
                dp[j] = dp[j] || dp[j - nums[i]];
            }
            if (dp[target])
                return true;
        }
        return false;
    }
};