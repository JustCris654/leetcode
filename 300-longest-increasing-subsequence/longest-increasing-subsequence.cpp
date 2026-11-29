class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        vector<int> dp(nums.size(), 1);

        for (int i = 0; i < nums.size(); i++) {
            int max = 1;
            for (int j = 0; j < i; j++) {
                if (nums[j] < nums[i]) {
                    if (dp[i] + dp[j] > max) {
                        max = dp[i] + dp[j];
                    }
                }
            }
            dp[i] = max;
        }

        int max = 0;
        for (auto& el : dp) {
            // cout << el << " ";
            if (el > max) max = el;
        }
        cout << endl;

        return max;
    }
};
