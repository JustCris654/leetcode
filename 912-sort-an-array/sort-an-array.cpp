// Sort an Array tramite Quicksort probabilistico con partizione a 3 vie (cap. 12, §12.2; cap. 17, §17.1).
// Perno scelto casualmente in [start, end] e partizione Dutch National Flag per gestire duplicati in O(n log n) atteso.
class Solution {
private:
    pair<int, int> pivot(vector<int>& v, int start, int end, std::mt19937& gen) {
        int r = std::uniform_int_distribution<>(start, end)(gen);

        swap(v[start], v[r]);

        int x = v[start];
        int lt = start, i = start, gt = end;

        while (i <= gt) {
            if (v[i] < x) {
                swap(v[lt], v[i]);
                lt++;
                i++;
            } else if (v[i] > x) {
                swap(v[i], v[gt]);
                gt--;
            } else {
                i++;
            }
        }

        return {lt, gt};
    }

    void qs(vector<int>& v, int start, int end, std::mt19937& gen) {
        if (start >= end)
            return;

        auto [lt, gt] = pivot(v, start, end, gen);

        qs(v, start, lt - 1, gen);
        qs(v, gt + 1, end, gen);
    }

public:
    vector<int> sortArray(vector<int>& nums) {
        std::random_device rd;
        std::mt19937 gen(rd());

        qs(nums, 0, static_cast<int>(nums.size()) - 1, gen);

        return nums;
    }
};
