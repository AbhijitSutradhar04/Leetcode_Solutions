class Solution {
public:
    string lexPalindromicPermutation(string s, string target) {
        int n = s.size();
        vector<int> freq(26, 0);
        for (char c : s) {
            freq[c - 'a']++;
        }

        // Check if a palindrome can be formed (at most 1 odd frequency)
        int oddCount = 0;
        string mid = "";
        for (int i = 0; i < 26; ++i) {
            if (freq[i] % 2 == 1) {
                oddCount++;
                mid = string(1, 'a' + i);
            }
        }
        if (oddCount > 1) return "";

        // Store available character counts for the left half
        vector<int> half(26, 0);
        for (int i = 0; i < 26; ++i) {
            half[i] = freq[i] / 2;
        }

        int halfLen = n / 2;
        vector<int> rem = half;
        string prefix = "";
        int matched = 0;

        // Match target's prefix as far as available frequencies allow
        for (int i = 0; i < halfLen; ++i) {
            int x = target[i] - 'a';
            if (rem[x] == 0) break;
            prefix += target[i];
            rem[x]--;
            matched++;
        }

        auto buildPalindrome = [&](const string& left) {
            string right = left;
            reverse(right.begin(), right.end());
            return left + mid + right;
        };

        // Case 1: Entire left half matched target's left half
        if (matched == halfLen) {
            string cand = buildPalindrome(prefix);
            if (cand > target) return cand;
        }

        // Case 2: Backtrack from the furthest matched index to find a strictly larger letter
        int startIdx = (matched == halfLen) ? halfLen - 1 : matched;
        for (int i = startIdx; i >= 0; --i) {
            // If we are stepping back from a previously matched character, restore it
            if (i < matched) {
                rem[prefix.back() - 'a']++;
                prefix.pop_back();
            }

            int targetChar = target[i] - 'a';
            // Find the smallest available character strictly greater than target[i]
            for (int c = targetChar + 1; c < 26; ++c) {
                if (rem[c] > 0) {
                    prefix += char('a' + c);
                    rem[c]--;

                    // Append all remaining characters in ascending order
                    for (int k = 0; k < 26; ++k) {
                        prefix.append(rem[k], char('a' + k));
                    }
                    return buildPalindrome(prefix);
                }
            }
        }

        return "";
    }
};