// Rotting Oranges tramite BFS multi-sorgente su griglia.
// Tempo O(m * n), spazio O(m * n).
class Solution {
private:
    vector<vector<int>> dirs{{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

    struct Pos {
        int x;
        int y;
        int time;
    };

public:
    int orangesRotting(vector<vector<int>>& grid) {
        int a = static_cast<int>(grid.size());
        int b = static_cast<int>(grid[0].size());

        queue<Pos> q;
        vector<bool> visited(a * b, false);

        for (int i = 0; i < a; i++) {
            for (int j = 0; j < b; j++) {
                if (grid[i][j] == 2) {
                    q.push(Pos{i, j, 0});
                    visited[i * b + j] = true;
                }
            }
        }

        int time = 0;
        while (!q.empty()) {
            Pos p = q.front();
            q.pop();

            for (const auto& dir : dirs) {
                int x = p.x + dir[0];
                int y = p.y + dir[1];
                time = max(time, p.time);

                if (x >= 0 && x < a && y >= 0 && y < b && grid[x][y] == 1 &&
                    !visited[b * x + y]) {
                    visited[b * x + y] = true;
                    grid[x][y] = 2;
                    q.push(Pos{x, y, p.time + 1});
                }
            }
        }

        for (int i = 0; i < a; i++) {
            for (int j = 0; j < b; j++) {
                if (grid[i][j] == 1) {
                    return -1;
                }
            }
        }

        return time;
    }
};
