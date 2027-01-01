#include <vector>
using namespace std;

class Solution {
public:
    int longestSubsequence(vector<int>& nums) {
        int totalXor = 0;
        bool hasNonZero = false;
        
        for (int num : nums) {
            totalXor ^= num;
            if (num != 0) {
                hasNonZero = true;
            }
        }
        
        // Case 1: Total XOR is already non-zero, take the entire array
        if (totalXor != 0) {
            return nums.size();
        }
        
        // Case 2: Total XOR is zero, remove any single non-zero element
        if (hasNonZero) {
            return nums.size() - 1;
        }
        
        // Case 3: All elements are zero
        return 0;
    }
};
