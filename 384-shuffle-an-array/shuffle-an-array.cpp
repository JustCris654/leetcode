// Shuffle an Array tramite algoritmo di Fisher-Yates (cap. 17, permutazione casuale uniforme).
// Tempo O(n) per shuffle() e reset(), spazio ausiliario O(1) in shuffle().
class Solution {
private:
    vector<int> v;
    vector<int> original;
    std::mt19937 gen;

public:
    Solution(vector<int>& nums) : v(nums), original(nums) {
        std::random_device rd;
        std::mt19937 g(rd());
        gen = g;
    }

    vector<int> reset() {
        v = original;
        return v;
    }

    vector<int> shuffle() {
        for (int i = static_cast<int>(v.size()) - 1; i >= 1; i--) {
            int r = std::uniform_int_distribution<>(0, i)(gen);
            int tmp = v[i];
            v[i] = v[r];
            v[r] = tmp;
        }

        return v;
    }
};
