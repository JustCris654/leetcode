// Jump Game tramite approccio greedy O(n) tempo e O(1) spazio (cap. 14).
// Mantiene l'indice massimo raggiungibile maxReach scorrendo il vettore da sinistra a destra.
class Solution {
public:
    bool canJump(vector<int>& nums) {
        int maxReach = 0;
        int n = static_cast<int>(nums.size());
        for (int i = 0; i < n; i++) {
            if (i > maxReach) return false;

            maxReach = max(maxReach, i + nums[i]);
        }

        return maxReach >= n - 1;
    }
};
