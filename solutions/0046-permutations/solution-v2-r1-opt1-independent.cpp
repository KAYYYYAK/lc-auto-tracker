class Solution {
public:
    vector<vector<int>> permute(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        int total = 1;
        for (int i = 2; i <= n; ++i) total *= i;

        vector<vector<int>> ans;
        ans.reserve(total);

        vector<int> path;
        path.reserve(n);
        vector<bool> used(n, false);

        dfs(nums, used, path, ans);
        return ans;
    }

private:
    void dfs(const vector<int>& nums, vector<bool>& used,
             vector<int>& path, vector<vector<int>>& ans) {
        if (path.size() == nums.size()) {
            ans.push_back(path);
            return;
        }

        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            if (used[i]) continue;

            used[i] = true;
            path.push_back(nums[i]);
            dfs(nums, used, path, ans);
            path.pop_back();
            used[i] = false;
        }
    }
};