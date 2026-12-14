class Solution {
public:
    // 0-1 背包问题
    int findTargetSumWays(vector<int>& nums, int target) {
        int totalSum = 0;
        for (auto& num : nums) {
            totalSum += num;
        }
        if (totalSum < abs(target))
            return 0;
        int gap = totalSum - target;
        if (gap % 2 != 0)
            return 0;
        int minusSetSum = gap / 2;

        vector<int> dp(minusSetSum + 1, 0);
        dp[0] = 1;

        for (int i = 0; i < nums.size(); ++i) {
            for (int j = minusSetSum; j >= nums[i]; --j) {
                dp[j] += dp[j - nums[i]];
            }
        }
        return dp[minusSetSum];
    }
};