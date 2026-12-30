// Decode Ways tramite programmazione dinamica 1D sui prefissi.
// Tempo O(n), spazio O(n) (ottimizzabile a O(1) mantenendo solo gli ultimi due stati).
class Solution {
public:
    int numDecodings(string s) {
        const int len = static_cast<int>(s.size());
        vector<int> dp(len + 1, 0);

        if (s[0] == '0') {
            return 0;
        }

        dp[0] = 1;
        dp[1] = 1;

        for (int i = 2; i <= len; i++) {
            int n = s[i - 1] - '0';
            int p = s[i - 2] - '0';
            if (n > 0 && n <= 9) {
                dp[i] += dp[i - 1];
            }

            if (p == 1 || (p == 2 && (n >= 0 && n <= 6))) {
                dp[i] += dp[i - 2];
            }

            if (n == 0 && (p == 0 || p >= 3)) {
                return 0;
            }
        }

        return dp[dp.size() - 1];
    }
};
