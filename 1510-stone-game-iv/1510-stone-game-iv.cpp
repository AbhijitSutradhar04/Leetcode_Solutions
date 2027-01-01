#include <vector>
using namespace std;

class Solution {
public:
    bool winnerSquareGame(int n) {
        // dp[i] represents whether the current player can win with i stones remaining
        vector<bool> dp(n + 1, false);
        
        for (int i = 1; i <= n; ++i) {
            // Try removing every possible non-zero square number of stones (k * k)
            for (int k = 1; k * k <= i; ++k) {
                // If leaving (i - k*k) stones causes the opponent to lose, current player wins
                if (!dp[i - k * k]) {
                    dp[i] = true;
                    break;
                }
            }
        }
        
        return dp[n];
    }
};
