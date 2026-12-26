// Path with Maximum Probability tramite Dijkstra/Johnson in versione max-heap (cap. 11, §11.4).
// Liste di adiacenza non orientate e scarto delle voci obsolete in coda; tempo O((n + m) log n), spazio O(n + m).
class Solution {
private:
    struct Edge {
        int node;
        double prob;
        double totalProb;

        friend bool operator<(Edge const& l, Edge const& r) {
            return l.totalProb < r.totalProb;
        }
    };

public:
    double maxProbability(int n, vector<vector<int>>& edges,
                          vector<double>& succProb, int start_node,
                          int end_node) {
        vector<double> d(n, 0.0);

        vector<vector<pair<int, double>>> adj(n);
        for (std::size_t i = 0; i < edges.size(); i++) {
            adj[edges[i][0]].push_back({edges[i][1], succProb[i]});
            adj[edges[i][1]].push_back({edges[i][0], succProb[i]});
        }

        d[start_node] = 1.0;
        priority_queue<Edge> s;
        s.push({start_node, 1.0, 1.0});

        while (!s.empty()) {
            Edge e = s.top();
            s.pop();

            if (e.totalProb < d[e.node]) continue;

            for (auto [v, w] : adj[e.node]) {
                if (d[e.node] * w > d[v]) {
                    s.push({v, w, d[e.node] * w});
                    d[v] = d[e.node] * w;
                }
            }
        }

        return d[end_node];
    }
};
