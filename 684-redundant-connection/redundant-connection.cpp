// Redundant Connection tramite struttura MFSET con euristica del rango e compressione dei cammini (cap. 10, §10.2).
// Tempo O(n * alpha(n)), spazio O(n): il primo arco che unisce due nodi gia' nella stessa componente chiude l'unico ciclo.
class Solution {
private:
    struct MFSET {
        vector<int> p;
        vector<int> rank;

        MFSET(int n) : p(n), rank(n, 0) {
            for (int i = 0; i < n; i++) p[i] = i;
        }

        int find(int x) {
            if (p[x] != x) p[x] = find(p[x]);
            return p[x];
        }

        bool merge(int x, int y) {
            int rx = find(x);
            int ry = find(y);
            if (rx == ry) return true;

            if (rank[rx] > rank[ry]) {
                p[ry] = rx;
            } else if (rank[rx] < rank[ry]) {
                p[rx] = ry;
            } else {
                p[ry] = rx;
                rank[rx]++;
            }

            return false;
        }
    };

public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        MFSET mf(static_cast<int>(edges.size()) + 1);
        for (const auto& e : edges) {
            if (mf.merge(e[0] - 1, e[1] - 1)) {
                return e;
            }
        }

        return {};
    }
};
