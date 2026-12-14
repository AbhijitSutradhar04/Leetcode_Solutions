class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        // Count regular pyramids
        int ans = count(grid);
        
        // Reverse the grid vertically to turn inverse pyramids into regular ones
        reverse(grid.begin(), grid.end());
        ans += count(grid);
        
        return ans;
    }

private:
    int count(vector<vector<int>> dp) {
        int m = dp.size();
        int n = dp[0].size();
        int ans = 0;

        // Iterate bottom-up from the second-to-last row
        for (int i = m - 2; i >= 0; --i) {
            for (int j = 1; j < n - 1; ++j) {
                if (dp[i][j] == 1) {
                    // Maximum height with apex at (i, j) depends on the 3 cells directly below
                    dp[i][j] = min({dp[i + 1][j - 1], dp[i + 1][j], dp[i + 1][j + 1]}) + 1;
                    
                    // A pyramid of height h forms (h - 1) valid pyramids (height >= 2)
                    ans += dp[i][j] - 1;
                }
            }
        }
        return ans;
    }
};