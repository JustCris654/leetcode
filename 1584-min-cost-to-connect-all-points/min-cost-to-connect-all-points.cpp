class Solution {
private:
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
        bool operator()(const vector<int>& a, const vector<int>& b) const {
            return (a[2] < b[2]);
        }
    };

    int kruskal(vector<vector<int>>& v, int nodes) {
        Mfset mf(nodes);

        int c = 0;
        std::size_t i = 0;
        int res = 0;

        while (c < nodes - 1 && i < v.size()) {
            if (mf.find(v[i][0]) != mf.find(v[i][1])) {
                mf.merge(v[i][0], v[i][1]);
                res += v[i][2];
                c++;
            }
            i++;
        }

        return res;
    }

public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        int n = points.size();
        vector<vector<int>> v(n * (n - 1) / 2, vector<int>(3, 0));
        std::size_t v_i = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                v[v_i][0] = i;
                v[v_i][1] = j;
                v[v_i++][2] = abs(points[i][0] - points[j][0]) +
                              abs(points[i][1] - points[j][1]);
            }
        }

        sort(v.begin(), v.end(), less_than());

        return kruskal(v, n);
    }
};
