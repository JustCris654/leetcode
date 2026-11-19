class Solution {
public:
    bool canPartition(vector<int>& nums) {

        if (nums.size() == 1)
            return false;

        int sum = 0;
        for (auto& el: nums) {
            sum += el;
        }

        if (sum % 2 != 0) return false;

        sum = sum/2;
        vector<vector<bool>> dp(nums.size()+1, vector<bool>(sum+1, false));

        dp[0][0] = true;

        for (int i = 1; i <= nums.size(); i++) {
            for (int j = 0; j < sum; j++) {
                int x = nums[i-1];
                if (dp[i-1][j]) {
                    dp[i][j] = true;
                    if (j+x <= sum) {
                        dp[i][j+x] = true;
                    }
                }
            }
        }

        for (int i = 0; i < dp.size(); i++) {
            if (dp[i][sum]) return true;
        }
        return false;
    }
};
