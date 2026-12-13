// K Closest Points to Origin tramite selezione probabilistica con partizione a 3 vie (cap. 17, §17.1).
// Distanza al quadrato intera, std::swap e partizione Dutch National Flag per gestire duplicati in O(n) atteso.
class Solution {
private:
    int dist2(const vector<int>& p) { return p[0] * p[0] + p[1] * p[1]; }

    pair<int, int> pivot(vector<vector<int>>& v, int start, int end,
                         std::mt19937& gen) {
        int r = std::uniform_int_distribution<>(start, end)(gen);
        int pivotDist = dist2(v[r]);

        int lt = start, i = start, gt = end;
        while (i <= gt) {
            int d = dist2(v[i]);
            if (d < pivotDist) {
                swap(v[lt], v[i]);
                lt++;
                i++;
            } else if (d > pivotDist) {
                swap(v[i], v[gt]);
                gt--;
            } else {
                i++;
            }
        }

        return {lt, gt};
    }

    int selection(vector<vector<int>>& v, int start, int end, int target,
                  std::mt19937& gen) {
        if (start >= end)
            return start;

        auto [lt, gt] = pivot(v, start, end, gen);

        if (target < lt) {
            return selection(v, start, lt - 1, target, gen);
        } else if (target > gt) {
            return selection(v, gt + 1, end, target, gen);
        } else {
            return target;
        }
    }

public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        std::random_device rd;
        std::mt19937 gen(rd());

        selection(points, 0, static_cast<int>(points.size()) - 1, k - 1, gen);
        points.resize(k);

        return points;
    }
};
