class Solution {
public:
    int jump(vector<int>& nums) {
        int end = 0;
        int maxFarthest = 0;
        int jumpNum = 0;
        for (int i = 0; i < nums.size() - 1; ++i) {
            maxFarthest = max(maxFarthest, i + nums[i]);
            if (end == i) {
                ++jumpNum;
                end = maxFarthest;
            }
        }
        return jumpNum;
    }
};