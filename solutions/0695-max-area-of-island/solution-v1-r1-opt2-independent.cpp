class Solution {
public:
    int maxAreaOfIsland(vector<vector<int>>& grid) {
        rowSize = static_cast<int>(grid.size());
        colSize = static_cast<int>(grid[0].size());
        newIndex.reserve(4);
        newIndex.push_back({-1,0});
        newIndex.push_back({1,0});
        newIndex.push_back({0,1});
        newIndex.push_back({0,-1});

        int ans = 0;
        for (int i = 0; i < rowSize; ++i) {
            for (int j = 0; j < colSize; ++j) {
                if (grid[i][j] == 1) {
                    int size = dfs(i, j, grid);
                    ans = max(ans, size);
                }
            }
        }
        return ans;
    }

    int dfs(int row, int col, vector<vector<int>>& grid) {
        if (grid[row][col] == 0)
            return 0;
        grid[row][col] = 0;
        int ans = 1;

        for (const auto& coor : newIndex) {
            int newRow = row + coor[0];
            int newCol = col + coor[1];
            if (newRow >= 0 && newRow < rowSize && newCol >= 0 &&
                newCol < colSize) {
                ans += dfs(newRow, newCol, grid);
            }
        }
        
        return ans;
    }

private:
    int rowSize;
    int colSize;
    vector<vector<int>> newIndex;
};