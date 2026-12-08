// N-Queens tramite backtracking ricorsivo riga per riga (cap. 16, §16.2).
// A ogni riga i si prova ogni colonna j compatibile con le regine gia' piazzate.
class Solution {
private:
    vector<vector<int>> dirs = {{1, 1}, {1, -1}, {-1, 1}, {-1, -1}};

    bool checkPos(int x, int y, int n, const vector<string>& cur) {
        for (int i = 0; i < n; i++) {
            if (cur[i][y] == 'Q') return false;
            if (cur[x][i] == 'Q') return false;
        }

        for (const auto& dir : dirs) {
            bool exit = false;
            int xd = x;
            int yd = y;
            while (!exit) {
                xd += dir[0];
                yd += dir[1];

                if (xd >= 0 && xd < n && yd >= 0 && yd < n) {
                    if (cur[xd][yd] == 'Q') return false;
                } else {
                    exit = true;
                }
            }
        }

        return true;
    }

    void backtrack(int i, int n, vector<string>& cur, vector<vector<string>>& ans) {
        if (i == n) {
            ans.push_back(cur);
            return;
        }

        for (int j = 0; j < n; j++) {
            bool c = checkPos(i, j, n, cur);
            if (c) {
                cur[i][j] = 'Q';
                backtrack(i + 1, n, cur, ans);
                cur[i][j] = '.';
            }
        }
    }

public:
    vector<vector<string>> solveNQueens(int n) {
        vector<string> cur(n, string(n, '.'));
        vector<vector<string>> ans;

        backtrack(0, n, cur, ans);

        return ans;
    }
};
