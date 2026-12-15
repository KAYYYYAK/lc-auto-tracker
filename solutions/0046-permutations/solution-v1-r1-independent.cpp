class Solution {
public:
    vector<vector<int>> permute(vector<int>& nums) {
        vector<vector<int>> ans;
        int numsSize = static_cast<int>(nums.size());
        int ansSize = 1;
        while (numsSize > 1) {
            ansSize *= numsSize;
            --numsSize;
        }
        ans.reserve(ansSize);
        vector<int> path;
        path.reserve(nums.size());
        dfs(0, nums, path, ans);
        return ans;
    }

private:
    void dfs(int pos, vector<int>& nums, vector<int>& path,
             vector<vector<int>>& ans) {
        if (path.size() == nums.size()) {
            ans.push_back(path);
            return;
        }
        for (int i = 0; i < nums.size(); ++i) {
            if (find(path.begin(), path.end(), nums[i]) == path.end()) {
                path.push_back(nums[i]);
                dfs(i + 1, nums, path, ans);
                path.pop_back();
            }
        }
    }
};