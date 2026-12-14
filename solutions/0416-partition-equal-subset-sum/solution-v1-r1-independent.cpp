class Solution {
public:
    bool canPartition(vector<int>& nums) {
        int totalSum = 0;
        for (const auto num : nums) {
            totalSum += num;
        }
        if (totalSum % 2 == 1)
            return false;
        int target = totalSum / 2;
        vector<unsigned long long> dp(target + 1);
        dp[0] = 1;
        for (int i = 0; i < nums.size(); ++i) {
            for (int j = target; j >= nums[i]; j--) {
                dp[j] = dp[j] + dp[j - nums[i]];
                if (j == target && dp[j] > 0)
                    return true;
            }
        }
        return false;
    }
};