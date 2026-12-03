// BFS multi-sorgente per la distanza di Manhattan dai ladri, poi Prim con max-heap.
// Il fattore di sicurezza massimo e' il minimo delle priorita' estratte fino a (n-1, n-1).
class Solution {

private:
    vector<vector<int>> dirs = {{-1, 0}, {0, -1}, {1, 0}, {0, 1}};

    struct PQNode {
        int x, y;
        int priority{};

        friend bool operator<(PQNode const& lhs, PQNode const& rhs) {
            return lhs.priority < rhs.priority;
        }
    };

    struct QNode {
        int x, y;
    };

    void bfs(vector<vector<int>>& grid) {
        int gridSize = static_cast<int>(grid.size());
        queue<QNode> q;
        vector<vector<bool>> visited(gridSize, vector<bool>(gridSize, false));

        for (int i = 0; i < gridSize; i++) {
            for (int j = 0; j < gridSize; j++) {
                if (grid[i][j] == 1) {
                    q.push(QNode{i, j});
                    grid[i][j] = -1;
                    visited[i][j] = true;
                }
            }
        }

        while (!q.empty()) {
            QNode n = q.front();
            q.pop();
            for (auto& dir : dirs) {
                int x = n.x + dir[0];
                int y = n.y + dir[1];
                if (x >= 0 && x < gridSize && y >= 0 && y < gridSize) {
                    int dist = grid[n.x][n.y] == -1 ? 1 : grid[n.x][n.y] + 1;
                    if (grid[x][y] > dist || grid[x][y] == 0)
                        grid[x][y] = dist;
                    if (!visited[x][y]) {
                        visited[x][y] = true;
                        q.push(QNode{x, y});
                    }
                }
            }
        }
    }

public:
    int maximumSafenessFactor(vector<vector<int>>& grid) {
        int gridSize = static_cast<int>(grid.size());

        vector<vector<bool>> inTree(gridSize, vector<bool>(gridSize, false));
        vector<vector<int>> key(gridSize, vector<int>(gridSize, INT_MIN));
        priority_queue<PQNode> q;

        bfs(grid);

        key[0][0] = grid[0][0];
        q.push(PQNode{0, 0, grid[0][0]});

        int res = INT_MAX;

        while (!q.empty()) {
            PQNode n = q.top();
            q.pop();

            if (inTree[n.x][n.y])
                continue;
            inTree[n.x][n.y] = true;

            res = min(res, n.priority);

            if (n.x == gridSize - 1 && n.y == gridSize - 1) {
                return max(res, 0);
            }

            for (auto& el : dirs) {
                int x = n.x + el[0];
                int y = n.y + el[1];

                if (x >= 0 && x < gridSize && y >= 0 && y < gridSize) {
                    int w = grid[x][y];
                    if (w > key[x][y]) {
                        key[x][y] = min(grid[n.x][n.y], w);
                        q.push(PQNode{x, y, w});
                    }
                }
            }
        }

        return max(res, 0);
    }
};
