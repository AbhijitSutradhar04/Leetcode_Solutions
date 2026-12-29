class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        int maxMask = 1 << n;
        
        // need[v] stores a bitmask of all nodes u that must come before v
        vector<int> need(n, 0);
        for (const auto& edge : edges) {
            need[edge[1]] |= (1 << edge[0]);
        }
        
        // dp[mask] = max profit using the subset of nodes in mask
        vector<int> dp(maxMask, -1);
        dp[0] = 0;
        
        for (int mask = 0; mask < maxMask; ++mask) {
            if (dp[mask] == -1) continue;
            
            // 1-based position for the next node to be placed
            int pos = __builtin_popcount(mask) + 1;
            
            for (int i = 0; i < n; ++i) {
                // Skip if node i is already in the mask
                if (mask & (1 << i)) continue;
                
                // Check if all prerequisites of node i are satisfied
                if ((mask & need[i]) == need[i]) {
                    int nextMask = mask | (1 << i);
                    dp[nextMask] = max(dp[nextMask], dp[mask] + score[i] * pos);
                }
            }
        }
        
        return dp[maxMask - 1];
    }
};