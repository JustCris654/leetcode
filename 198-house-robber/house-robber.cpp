class Solution {
public:
    int rob(vector<int>& nums) {
        vector<int> dp(nums.size(), 0);

        if (nums.size() == 1) {
            return nums[0];
        }

        dp[0] = nums[0];
        if (nums[1] > nums[0]) {
            dp[1] = nums[1];
        } else {
            dp[1] = nums[0];
        }

        for (int i = 2; i < nums.size(); i++) {
            int dp1 = nums[i] + dp[i-2];
            int dp2 = dp[i-1];
            if (dp1 >= dp2) {
                dp[i] = dp1;
            } else {
                dp[i] = dp2;
            }
        }

        return dp[dp.size() - 1];
    }
};
