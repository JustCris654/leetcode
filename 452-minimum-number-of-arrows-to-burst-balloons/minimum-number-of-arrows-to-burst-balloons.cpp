// Minimum Number of Arrows to Burst Balloons tramite approccio greedy (cap. 14, §14.2).
// Ordinamento per estremo sinistro e mantenimento dell'estremo destro minimo b2 del gruppo corrente.
class Solution {
public:
    int findMinArrowShots(vector<vector<int>>& points) {
        std::sort(points.begin(), points.end(),
                  [](const vector<int>& a, const vector<int>& b) {
                      return a[0] < b[0];
                  });

        int shots = 1;
        int b2 = points[0][1];

        for (std::size_t i = 1; i < points.size(); i++) {
            if (points[i][0] > b2) {
                shots++;
                b2 = points[i][1];
            } else {
                b2 = min(b2, points[i][1]);
            }
        }

        return shots;
    }
};
