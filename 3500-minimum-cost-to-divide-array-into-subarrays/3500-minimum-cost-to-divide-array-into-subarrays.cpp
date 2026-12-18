class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();

        vector<long long> pre(n + 1, 0);
        vector<long long> c(n + 1, 0);
        vector<long long> dp(n + 1, LLONG_MAX);

        for (int i = 0; i < n; i++) {
            pre[i + 1] = pre[i] + nums[i];
            c[i + 1] = c[i] + cost[i];
        }

        dp[0] = 0;

        for (int i = 1; i <= n; i++) {
            for (int j = 0; j < i; j++) {
                dp[i] = min(dp[i], dp[j] +
                    pre[i] * (c[i] - c[j]) +
                    1LL * k * (c[n] - c[j]));
            }
        }

        return dp[n];
    }
};