class Solution {
public:
    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end());
        vector<vector<int>> ans;
        vector<int> path;
        backtrack(candidates, target, 0, path, ans);
        return ans;
    }

private:
    void backtrack(const vector<int>& candidates, int remain, int start,
                   vector<int>& path, vector<vector<int>>& ans) {
        if (remain == 0) {
            ans.push_back(path);
            return;
        }

        for (int idx = start; idx < static_cast<int>(candidates.size());
             ++idx) {
            if (candidates[idx] > remain) {
                break;
            }
            if (idx > start && candidates[idx] == candidates[idx - 1]) {
                continue;
            }

            path.push_back(candidates[idx]);
            backtrack(candidates, remain - candidates[idx], idx + 1, path, ans);
            path.pop_back();
        }
    }
};