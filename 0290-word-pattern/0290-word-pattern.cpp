class Solution {
public:
    bool wordPattern(string pattern, string s) {
        istringstream iss(s);
        vector<int> charToIndex(26, 0);
        unordered_map<string, int> wordToIndex;
        
        int i = 0;
        int n = pattern.size();
        string word;

        // Stream words one by one from s
        while (iss >> word) {
            // More words in s than characters in pattern
            if (i == n) return false;

            int charIdx = pattern[i] - 'a';
            
            // Compare the 1-based last-seen positions of the character and the word
            if (charToIndex[charIdx] != wordToIndex[word]) {
                return false;
            }

            // Record the current 1-based index for both
            charToIndex[charIdx] = i + 1;
            wordToIndex[word] = i + 1;
            ++i;
        }

        // Ensure all characters in pattern were matched
        return i == n;
    }
};