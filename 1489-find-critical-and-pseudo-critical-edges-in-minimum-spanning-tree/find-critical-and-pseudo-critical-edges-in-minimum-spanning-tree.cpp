class Solution {

private:
    struct Edge {
        int u, v, w, id;
    };

    struct Mfset {
        std::vector<int> p;
        std::vector<int> rank;

        explicit Mfset(int n) : p(n), rank(n, 0) {
            std::iota(p.begin(), p.end(), 0); // p[i] = i per i = 0 .. n-1
        }

        int find(int x) {
            if (p[x] != x) {
                p[x] = find(p[x]); // compressione dei percorsi
            }
            return p[x];
        }

        void merge(int x, int y) {
            int rx = find(x);
            int ry = find(y);
            if (rx != ry) {
                if (rank[rx] > rank[ry]) {
                    p[ry] = rx;
                } else if (rank[ry] > rank[rx]) {
                    p[rx] = ry;
                } else {
                    p[rx] = ry;
                    rank[ry] += 1;
                }
            }
        }
    };

    struct less_than {
        bool operator()(const Edge& a, const Edge& b) const {
            return (a.w < b.w);
        }
    };

    // start: posizione (nel vettore ordinato) dell'arco da forzare, -1 se nessuno
    // exclude: posizione dell'arco da saltare, -1 se nessuno
    // Restituisce INT_MAX se gli archi presi non coprono tutti i nodi.
    int kruskal(vector<Edge>& v, int nodes, int start, int exclude) {
        Mfset mf(nodes);

        int c = 0;
        int i = 0;
        int res = 0;

        if (start != -1) {
            mf.merge(v[start].u, v[start].v);
            res += v[start].w;
            c++;
        }

        while (c < nodes - 1 && i < (int)v.size()) {
            if (i == start || i == exclude) {
                i++;
                continue;
            }

            if (mf.find(v[i].u) != mf.find(v[i].v)) {
                mf.merge(v[i].u, v[i].v);
                res += v[i].w;
                c++;
            }
            i++;
        }

        if (c < nodes - 1) {
            return INT_MAX;
        }

        return res;
    }

public:
    vector<vector<int>>
    findCriticalAndPseudoCriticalEdges(int n, vector<vector<int>>& edges) {
        vector<Edge> v(edges.size());
        for (std::size_t i = 0; i < edges.size(); i++) {
            v[i].id = i;
            v[i].u = edges[i][0];
            v[i].v = edges[i][1];
            v[i].w = edges[i][2];
        }

        sort(v.begin(), v.end(), less_than());

        int c = kruskal(v, n, -1, -1);

        vector<vector<int>> res(2);
        for (int i = 0; i < (int)edges.size(); i++) {
            int c_e = kruskal(v, n, -1, i);
            if (c_e > c) {
                res[0].push_back(v[i].id); // critico
                continue;
            }

            c_e = kruskal(v, n, i, -1);
            if (c_e == c) {
                res[1].push_back(v[i].id); // pseudo-critico
            }
        }

        return res;
    }
};
