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

        for (int i = 0; i < a; i++) {
            for (int j = 0; j < b; j++) {
                if (grid[i][j] == 2) {
                    q.push(Pos{i, j, 0});
                }
            }
        }

        int time = 0;
        while (!q.empty()) {
            Pos p = q.front();
            q.pop();
            time = max(time, p.time);

            for (const auto& dir : dirs) {
                int x = p.x + dir[0];
                int y = p.y + dir[1];

                if (x >= 0 && x < a && y >= 0 && y < b && grid[x][y] == 1) {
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
