// Prim con coda con priorita' e inserimenti duplicati (al posto di decrease).
// Lo sforzo minimo e' il massimo delle priorita' estratte fino alla cella d'arrivo.
class Solution {

private:
    struct Node {
        int priority{};
        int x, y;

        // invertito: priority_queue estrae il massimo, cosi' estrae la priorita' minima
        friend bool operator<(Node const& lhs, Node const& rhs) {
            return lhs.priority > rhs.priority;
        }
    };

public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        int rows = heights.size();
        int cols = heights[0].size();

        vector<vector<int>> dirs = {{-1, 0}, {0, -1}, {1, 0}, {0, 1}};

        vector<vector<bool>> inTree(rows, vector<bool>(cols, false));
        vector<vector<int>> key(rows, vector<int>(cols, INT_MAX));
        priority_queue<Node> q;

        key[0][0] = 0;
        q.push(Node{0, 0, 0});

        int res = 0;

        while (!q.empty()) {
            Node n = q.top(); q.pop();

            if (inTree[n.x][n.y]) continue; // duplicato vecchio
            inTree[n.x][n.y] = true;

            res = max(res, n.priority);

            if (n.x == rows-1 && n.y == cols-1) {
                return res;
            }

            for (auto& el: dirs) {
                int x = n.x + el[0];
                int y = n.y + el[1];
                if (x < rows && x >= 0 && y < cols && y >= 0) {
                    int w = abs(heights[n.x][n.y] - heights[x][y]);
                    if (w < key[x][y]) {
                        key[x][y] = w;
                        q.push(Node{w, x, y});
                    }
                }
            }
        }

        return res;
    }
};
