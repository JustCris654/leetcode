// Longest Common Subsequence tramite programmazione dinamica top-down con memoization (cap. 13, §§13.6-13.7).
// Tempo O(n * m), spazio O(n * m) per la tabella d e O(n + m) per lo stack ricorsivo.
class Solution {
private:
    int lcs(vector<vector<int>>& d, const string& t1, const string& t2, int i,
            int j) {
        if (i == -1 || j == -1) {
            return 0;
        }

        if (d[i][j] == -1) {
            if (t1[i] == t2[j]) {
                d[i][j] = lcs(d, t1, t2, i - 1, j - 1) + 1;
            } else {
                d[i][j] = max(lcs(d, t1, t2, i - 1, j),
                              lcs(d, t1, t2, i, j - 1));
            }
        }

        return d[i][j];
    }

public:
    int longestCommonSubsequence(string text1, string text2) {
        vector<vector<int>> d(text1.size(), vector<int>(text2.size(), -1));
        return lcs(d, text1, text2, static_cast<int>(text1.size()) - 1,
                   static_cast<int>(text2.size()) - 1);
    }
};
