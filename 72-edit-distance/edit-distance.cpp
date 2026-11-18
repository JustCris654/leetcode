class Solution {
public:
    int minDistance(string word1, string word2) {
        const int n = static_cast<int>(word1.size());
        const int m = static_cast<int>(word2.size());
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

        for (int i = 1; i <= n; i++) {
            dp[i][0] = i;
        }
        for (int j = 1; j <= m; j++) {
            dp[0][j] = j;
        }

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                int t = dp[i - 1][j - 1] + (word1[i - 1] == word2[j - 1] ? 0 : 1);
                t = min(t, dp[i - 1][j] + 1);
                t = min(t, dp[i][j - 1] + 1);
                dp[i][j] = t;
            }
        }

        return dp[n][m];
    }
};
