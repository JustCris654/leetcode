class Solution {
public:
    int longestCommonSubsequence(string text1, string text2) {
        const auto n = text1.size();
        const auto m = text2.size();
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

        for (size_t i = 1; i <= n; i++) {
            for (size_t j = 1; j <= m; j++) {
                if (text1[i - 1] == text2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1] + 1;
                } else {
                    dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
                }
            }
        }

        return dp[n][m];
    }
};
