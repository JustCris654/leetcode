class Solution {

private:
    struct less_than_key {
        inline bool operator()(const vector<int>& int1,
                               const vector<int>& int2) const {
            return (int1[1] < int2[1]);
        }
    };

public:
    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end(), less_than_key());

        int end = intervals[0][1];
        int erased = 0;
        for (std::size_t i = 1; i < intervals.size(); i++) {
            if (intervals[i][0] >= end) {
                end = intervals[i][1];
            } else {
                erased++;
            }
        }

        return erased;
    }
};
