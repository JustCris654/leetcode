// Generazione iterativa (a cascata) di tutti i sottoinsiemi:
// a ogni passo i, duplica i 2^i sottoinsiemi gia' costruiti aggiungendo nums[i].
// Tempo: O(n * 2^n), spazio: O(n * 2^n) per l'output.
class Solution {
public:
    vector<vector<int>> subsets(vector<int>& nums) {
        vector<vector<int>> res;

        res.push_back({});
        res.push_back({nums[0]});

        for (std::size_t i = 1; i < nums.size(); i++) {
            std::size_t b = res.size();

            for (std::size_t j = 0; j < b; j++) {
                vector<int> toAdd = res[j];
                toAdd.push_back(nums[i]);
                res.push_back(toAdd);
            }
        }

        return res;
    }
};
