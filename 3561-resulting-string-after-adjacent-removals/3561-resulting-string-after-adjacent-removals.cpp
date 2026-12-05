class Solution {
public:
    string resultingString(string s) {
        string ans; // Used directly as a stack
        for (char c : s) {
            // Check if the top character and current character are consecutive
            // Difference of 1 handles standard pairs ('a' & 'b')
            // Difference of 25 handles circular wrap-around ('a' & 'z')
            if (!ans.empty() && (abs(ans.back() - c) == 1 || abs(ans.back() - c) == 25)) {
                ans.pop_back();
            } else {
                ans.push_back(c);
            }
        }
        return ans;
    }
};