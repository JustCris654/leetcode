// Generazione di tutti i sottoinsiemi tramite backtracking ricorsivo (cap. 16, §16.2).
// A ogni livello i si decide se includere o escludere nums[i] (scelta -> ricorsione -> ripristino).
// Tempo: O(n * 2^n), spazio ausiliario: O(n) per cur e stack di ricorsione (O(n * 2^n) con l'output).
class Solution {
private:
    void backtrack(std::size_t i, const vector<int>& nums, vector<int>& cur, vector<vector<int>>& ans) {
        if (i == nums.size()) {
            ans.push_back(cur);
            return;
        }

        cur.push_back(nums[i]);
        backtrack(i + 1, nums, cur, ans);
        cur.pop_back();

        backtrack(i + 1, nums, cur, ans);
    }

public:
    vector<vector<int>> subsets(vector<int>& nums) {
        vector<vector<int>> ans;
        vector<int> cur;

        backtrack(0, nums, cur, ans);

        return ans;
    }
};
