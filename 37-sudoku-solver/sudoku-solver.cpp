// Sudoku Solver tramite backtracking cella per cella (cap. 16, §16.3).
// Controllo di ammissibilita' in O(1) con tre matrici booleane row, col e box.
class Solution {
private:
    vector<char> elements{'1', '2', '3', '4', '5', '6', '7', '8', '9'};

    bool backtrack(int pos, vector<vector<char>>& board,
                   vector<vector<bool>>& row, vector<vector<bool>>& col,
                   vector<vector<bool>>& box) {
        if (pos == 81) {
            return true;
        }

        int x = pos / 9;
        int y = pos % 9;

        if (board[x][y] != '.') {
            return backtrack(pos + 1, board, row, col, box);
        }

        int b = (x / 3) * 3 + (y / 3);
        for (char el : elements) {
            int elN = el - '1';
            bool test = !row[x][elN] && !col[y][elN] && !box[b][elN];
            if (test) {
                board[x][y] = el;
                row[x][elN] = true;
                col[y][elN] = true;
                box[b][elN] = true;

                if (backtrack(pos + 1, board, row, col, box)) {
                    return true;
                }

                board[x][y] = '.';
                row[x][elN] = false;
                col[y][elN] = false;
                box[b][elN] = false;
            }
        }

        return false;
    }

public:
    void solveSudoku(vector<vector<char>>& board) {
        int n = static_cast<int>(board.size());

        vector<vector<bool>> row(n, vector<bool>(n, false));
        vector<vector<bool>> col(n, vector<bool>(n, false));
        vector<vector<bool>> box(n, vector<bool>(n, false));

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (board[i][j] != '.') {
                    int el = board[i][j] - '1';
                    row[i][el] = true;
                    col[j][el] = true;

                    int b = (i / 3) * 3 + (j / 3);
                    box[b][el] = true;
                }
            }
        }

        backtrack(0, board, row, col, box);
    }
};
