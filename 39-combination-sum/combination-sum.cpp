// Combination Sum tramite backtracking ricorsivo con riuso consentito dell'indice j (cap. 16, §16.2).
class Solution {
private:
    void cs(vector<int>& c, int t, int i, vector<int>& cur, int pSum,
            vector<vector<int>>& res) {
        if (pSum > t) {
            return;
        }

        if (pSum == t) {
            res.push_back(cur);
            return;
        }

        for (int j = i; j >= 0; j--) {
            int n = c[j];
            cur.push_back(n);
            pSum += n;
            cs(c, t, j, cur, pSum, res);
            cur.pop_back();
            pSum -= n;
        }
    }

public:
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        vector<int> cur;
        int pSum = 0;
        vector<vector<int>> res;

        cs(candidates, target, static_cast<int>(candidates.size()) - 1, cur,
           pSum, res);

        return res;
    }
};
