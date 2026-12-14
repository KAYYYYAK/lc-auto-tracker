class Solution {
public:
    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        vector<set<vector<int>>> dp(target + 1);
        dp[0] = {{}};
        for (int i = 0; i < candidates.size(); ++i) {
            for (int j = target; j >= 0; --j) {
                if(j - candidates[i] >= 0){
                    auto temp = dp[j - candidates[i]];
                    for(auto ele: temp){
                        ele.push_back(candidates[i]);
                        sort(ele.begin(), ele.end());
                        dp[j].insert(ele);
                    }
                    // dp[j]+=(temp);
                }
            }
        }
        vector<vector<int>> ans;
        for(auto ele: dp[target])
            ans.push_back(ele);
        return ans;
    }
};