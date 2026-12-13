class Solution {
public:
    int maxAreaOfIsland(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty())
            return 0;
        int rowSize = static_cast<int>(grid.size());
        int colSize = static_cast<int>(grid[0].size());
        int ans = 0;
        for (int i = 0; i < rowSize; ++i) {
            for (int j = 0; j < colSize; ++j) {
                if (grid[i][j] == 1) {
                    ans = max(ans, dfs(i, j, grid, rowSize, colSize));
                }
            }
        }
        return ans;
    }

private:
    static constexpr int dirs[4][2] = {{-1, 0}, {1, 0}, {0, 1}, {0, -1}};

    int dfs(int row, int col, vector<vector<int>>& grid, int rowSize,
            int colSize) {
        grid[row][col] = 0;
        int ans = 1;

        for (const auto& coor : dirs) {
            int newRow = row + coor[0];
            int newCol = col + coor[1];
            if (newRow >= 0 && newRow < rowSize && newCol >= 0 &&
                newCol < colSize && grid[newRow][newCol] == 1) {
                ans += dfs(newRow, newCol, grid, rowSize, colSize);
            }
        }
        return ans;
    }
};