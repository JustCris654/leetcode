// Generazione di tutte le permutazioni tramite backtracking ricorsivo (cap. 16, §16.2).
// cur mantiene l'ordine della permutazione parziale, used traccia gli indici gia' scelti.
// Tempo: O(n * n!), spazio ausiliario: O(n) (O(n * n!) con l'output).
class Solution {
private:
    void backtrack(const vector<int>& nums, vector<int>& cur,
                   vector<bool>& used, vector<vector<int>>& ans) {
        if (cur.size() == nums.size()) {
            ans.push_back(cur);
            return;
        }

        for (std::size_t j = 0; j < nums.size(); j++) {
            if (!used[j]) {
                int n = nums[j];
                cur.push_back(n);
                used[j] = true;
                backtrack(nums, cur, used, ans);
                cur.pop_back();
                used[j] = false;
            }
        }
    }

public:
    vector<vector<int>> permute(vector<int>& nums) {
        vector<vector<int>> ans;
        vector<int> cur;
        vector<bool> used(nums.size(), false);
        backtrack(nums, cur, used, ans);

        return ans;
    }
};
