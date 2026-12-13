// K Closest Points to Origin tramite selezione probabilistica / Quickselect (cap. 17, §17.1).
// Scelta casuale del perno in [start, end] per ottenere tempo atteso O(n).
class Solution {
private:
    int pivot(vector<vector<int>>& v, int start, int end) {
        auto x = v[start];
        int j = start;

        for (int i = start; i <= end; i++) {
            if (pow(v[i][0], 2) + pow(v[i][1], 2) <
                pow(v[start][0], 2) + pow(v[start][1], 2)) {
                j++;
                int tmpx = v[i][0];
                int tmpy = v[i][1];
                v[i][0] = v[j][0];
                v[i][1] = v[j][1];
                v[j][0] = tmpx;
                v[j][1] = tmpy;
            }
        }

        v[start] = v[j];
        v[j] = x;

        return j;
    }

    int selection(vector<vector<int>>& v, int start, int end, int k,
                  std::mt19937& gen) {
        if (start >= end)
            return start;

        int r = std::uniform_int_distribution<>(start, end)(gen);
        int tmpx = v[r][0];
        int tmpy = v[r][1];
        v[r][0] = v[start][0];
        v[r][1] = v[start][1];
        v[start][0] = tmpx;
        v[start][1] = tmpy;

        int j = pivot(v, start, end);
        int q = j - start + 1;
        if (k == q) {
            return j;
        } else if (k < q) {
            return selection(v, start, j - 1, k, gen);
        } else {
            return selection(v, j + 1, end, k - q, gen);
        }
    }

public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        std::random_device rd;
        std::mt19937 gen(rd());

        selection(points, 0, static_cast<int>(points.size()) - 1, k, gen);
        points.resize(k);

        return points;
    }
};
