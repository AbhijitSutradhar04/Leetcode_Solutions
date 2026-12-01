class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        // Use long long to prevent integer overflow during LCM multiplication
        long long la = a, lb = b, lc = c;
        
        // Precompute pairwise and triple LCMs
        long long ab = std::lcm(la, lb);
        long long ac = std::lcm(la, lc);
        long long bc = std::lcm(lb, lc);
        long long abc = std::lcm(la, bc);
        
        long long left = 1;
        long long right = 2000000000; // Problem guarantees answer <= 2 * 10^9
        
        while (left < right) {
            long long mid = left + (right - left) / 2;
            
            // Inclusion-Exclusion Principle to count numbers <= mid divisible by a, b, or c
            long long count = (mid / la) + (mid / lb) + (mid / lc)
                            - (mid / ab) - (mid / ac) - (mid / bc)
                            + (mid / abc);
            
            if (count >= n) {
                right = mid; // mid could be the answer, search left half
            } else {
                left = mid + 1; // Not enough ugly numbers yet, search right half
            }
        }
        
        return static_cast<int>(left);
    }
};