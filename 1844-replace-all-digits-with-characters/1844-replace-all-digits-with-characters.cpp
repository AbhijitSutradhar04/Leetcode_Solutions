class Solution {
public:
    string replaceDigits(string s) {
        // Iterate only through odd indices containing digits
        for (int i = 1; i < s.length(); i += 2) {
            // Shift the previous letter by the numeric value of the current digit
            s[i] = s[i - 1] + (s[i] - '0');
        }
        return s;
    }
};