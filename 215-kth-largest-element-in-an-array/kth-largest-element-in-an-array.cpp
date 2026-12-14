// Kth Largest Element in an Array tramite selezione probabilistica con perno casuale (cap. 17, §17.1).
// Raggruppamento dei duplicati uguali al perno (j .. eqEnd) per evitare degenerazioni su input con molti duplicati.
class Solution {
private:
    int pivot(vector<int>& nums, int first, int last, std::mt19937& gen) {
        int r = std::uniform_int_distribution<>(first, last)(gen);
        swap(nums[r], nums[first]);
        int x = nums[first];
        int j = first;
        for (int i = first; i <= last; i++) {
            if (nums[i] < x) {
                j++;
                int tmp = nums[i];
                nums[i] = nums[j];
                nums[j] = tmp;
            }
        }
        nums[first] = nums[j];
        nums[j] = x;
        return j;
    }

public:
    int selection(vector<int>& nums, int first, int last, int k,
                  std::mt19937& gen) {
        if (first == last) return nums[first];

        int j = pivot(nums, first, last, gen);

        int eqEnd = j;
        for (int i = j + 1; i <= last; i++) {
            if (nums[i] == nums[j]) {
                eqEnd++;
                int tmp = nums[i];
                nums[i] = nums[eqEnd];
                nums[eqEnd] = tmp;
            }
        }

        int qMax = last - j + 1;
        int qMin = last - eqEnd + 1;
        if (k <= qMax && k >= qMin) {
            return nums[j];
        } else if (k > qMax) {
            return selection(nums, first, j - 1, k - qMax, gen);
        } else {
            return selection(nums, eqEnd + 1, last, k, gen);
        }
    }

    int findKthLargest(vector<int>& nums, int k) {
        int prev = INT_MAX;
        std::random_device rd;
        std::mt19937 gen(rd());
        for (std::size_t i = 0; i < nums.size(); i++) {
            if (nums[i] > prev) {
                return selection(nums, 0, static_cast<int>(nums.size()) - 1, k,
                                 gen);
            } else {
                prev = nums[i];
            }
        }

        return nums[k - 1];
    }
};
