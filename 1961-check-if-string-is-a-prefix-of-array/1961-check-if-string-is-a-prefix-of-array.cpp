class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int i = 0;
        int n = s.length();
        
        for (const string& word : words) {
            for (char c : word) {
                if (i == n || s[i] != c) {
                    return false;
                }
                i++;
            }
            if (i == n) {
                return true;
            }
        }
        
        return false;
    }
};