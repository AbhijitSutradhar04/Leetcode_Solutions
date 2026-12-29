class Solution {
public:
    int minDeletion(string s, int k) {
        // Fixed-size frequency array for lowercase English letters
        vector<int> freq(26, 0);
        for (char c : s) {
            freq[c - 'a']++;
        }
        
        // Sort frequencies in ascending order
        sort(freq.begin(), freq.end());
        
        // Sum the frequencies of the (26 - k) least frequent characters
        return accumulate(freq.begin(), freq.begin() + (26 - k), 0);
    }
};