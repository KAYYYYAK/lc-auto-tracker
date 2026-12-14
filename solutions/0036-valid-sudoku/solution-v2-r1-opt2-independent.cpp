class Solution {
public:
    bool isValidSudoku(vector<vector<char>>& board) {

        for (int i = 0; i < 9; ++i) {
            vector<bool> rowVisited(9, false);
            vector<bool> colVisited(9, false);
            for (int j = 0; j < 9; ++j) {
                if (board[i][j] != '.') {
                    if (rowVisited[board[i][j] - '1'])
                        return false;
                    rowVisited[board[i][j] - '1'] = true;
                }
                if (board[j][i] != '.') {
                    if (colVisited[board[j][i] - '1'])
                        return false;
                    colVisited[board[j][i] - '1'] = true;
                }
            }
        }

        vector<pair<int, int>> baseCoor{{0, 0}, {0, 3}, {0, 6}, {3, 0}, {3, 3},
                                        {3, 6}, {6, 0}, {6, 3}, {6, 6}};

        for (const auto& base : baseCoor) {
            vector<bool> boxVisited(9, false);
            int rowIndexBase = base.first;
            int colIndexBase = base.second;
            for (int i = 0; i < 3; ++i) {
                for (int j = 0; j < 3; ++j) {
                    if (board[rowIndexBase + i][colIndexBase + j] != '.') {
                        if (boxVisited[board[rowIndexBase + i]
                                            [colIndexBase + j] -
                                       '1'])
                            return false;
                        boxVisited[board[rowIndexBase + i][colIndexBase + j] -
                                   '1'] = true;
                    }
                }
            }
        }
        return true;
    }
};