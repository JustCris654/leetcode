// Coin Change tramite programmazione dinamica 1D (cap. 13).
// dp[i] = numero minimo di monete necessarie per formare la somma i; amount + 1 funge da +infinito.
class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        vector<int> dp(amount + 1, amount + 1);
        dp[0] = 0;

        for (int i = 1; i <= amount; i++) {
            for (std::size_t j = 0; j < coins.size(); j++) {
                if (coins[j] > i) {
                    continue;
                }

                dp[i] = min(dp[i - coins[j]] + 1, dp[i]);
            }
        }

        if (dp[amount] <= amount) return dp[amount];
        else return -1;
    }
};
