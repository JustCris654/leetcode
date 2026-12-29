// Is Graph Bipartite? tramite 2-colorazione con BFS su tutte le componenti connesse (cap. 9, Esercizi 9.3-9.4).
// Tempo O(n + m), spazio O(n) per vettore dei colori e coda.
class Solution {
public:
    bool isBipartite(vector<vector<int>>& graph) {
        vector<int> c(graph.size(), -1);

        for (int i = 0; i < static_cast<int>(c.size()); i++) {
            if (c[i] == -1) {
                c[i] = 0;
                queue<int> s;
                s.push(i);
                while (!s.empty()) {
                    int x = s.front();
                    s.pop();
                    for (const auto& el : graph[x]) {
                        if (c[el] == -1) {
                            c[el] = 1 - c[x];
                            s.push(el);
                        } else if (c[el] == c[x]) {
                            return false;
                        }
                    }
                }
            }
        }

        return true;
    }
};
