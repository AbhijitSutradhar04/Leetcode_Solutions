class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> prefixNums(n + 1, 0);
        vector<long long> prefixCost(n + 1, 0);
        
        // Precompute prefix sums for O(1) range sum queries
        for (int i = 0; i < n; ++i) {
            prefixNums[i + 1] = prefixNums[i] + nums[i];
            prefixCost[i + 1] = prefixCost[i] + cost[i];
        }
        
        // dp[i] = minimum cost to partition subarray nums[i..n-1]
        vector<long long> dp(n + 1, LLONG_MAX);
        dp[n] = 0;
        
        for (int i = n - 1; i >= 0; --i) {
            long long suffixCost = prefixCost[n] - prefixCost[i];
            for (int j = i; j < n; ++j) {
                long long currentSubarrayCost = prefixCost[j + 1] - prefixCost[i];
                long long totalCost = prefixNums[j + 1] * currentSubarrayCost + (long long)k * suffixCost;
                
                if (dp[j + 1] != LLONG_MAX) {
                    dp[i] = min(dp[i], totalCost + dp[j + 1]);
                }
            }
        }
        
        return dp[0];
    }
};