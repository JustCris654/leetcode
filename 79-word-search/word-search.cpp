// Word Search tramite backtracking ricorsivo su griglia (cap. 16, §16.2).
// Tempo O(m * n * 3^L), spazio O(m * n + L) con L = word.size().
class Solution {
private:
    vector<vector<int>> dirs{{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

    bool dfs(const vector<vector<char>>& board, int x, int y, int pos,
             const string& word, vector<vector<bool>>& v) {
        if (pos == static_cast<int>(word.size())) {
            return true;
        }

        int rows = static_cast<int>(board.size());
        int cols = static_cast<int>(board[0].size());

        for (const auto& dir : dirs) {
            int nx = x + dir[0];
            int ny = y + dir[1];
            if (nx >= 0 && nx < rows && ny >= 0 && ny < cols && !v[nx][ny] &&
                board[nx][ny] == word[pos]) {
                v[nx][ny] = true;
                pos++;
                if (dfs(board, nx, ny, pos, word, v))
                    return true;
                v[nx][ny] = false;
                pos--;
            }
        }

        return false;
    }

public:
    bool exist(vector<vector<char>>& board, string word) {
        vector<pair<int, int>> starts;
        int rows = static_cast<int>(board.size());
        int cols = static_cast<int>(board[0].size());

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (board[i][j] == word[0]) {
                    starts.push_back(make_pair(i, j));
                }
            }
        }

        vector<vector<bool>> visited(rows, vector<bool>(cols, false));

        for (const auto& el : starts) {
            for (int i = 0; i < rows; i++) {
                for (int j = 0; j < cols; j++) {
                    visited[i][j] = false;
                }
            }
            visited[el.first][el.second] = true;
            if (dfs(board, el.first, el.second, 1, word, visited))
                return true;
        }

        return false;
    }
};
