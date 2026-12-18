
class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();

        vector<long long> prefNums(n + 1, 0);
        vector<long long> prefCost(n + 1, 0);

        for (int i = 0; i < n; i++) {
            prefNums[i + 1] = prefNums[i] + nums[i];
            prefCost[i + 1] = prefCost[i] + cost[i];
        }

        const long long INF = LLONG_MAX / 2;

        vector<long long> dp(n + 1, INF);

        dp[0] = 0;

        for (int i = 1; i <= n; i++) {
            for (int j = 0; j < i; j++) {

                long long current =
                    dp[j]
                    + prefNums[i] * (prefCost[i] - prefCost[j])
                    + 1LL * k * (prefCost[n] - prefCost[j]);

                dp[i] = min(dp[i], current);
            }
        }

        return dp[n];
    }
};
