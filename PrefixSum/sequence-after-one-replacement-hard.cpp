
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {

        int n = s.size();
        int m = t.size();

        vector<int> prefixEnd(n + 1, -1);
        vector<int> suffixStart(n + 1, m);

        // Base case: No characters of s are considered,
        // so no character of t has been matched.
        prefixEnd[0] = -1;

        int j = 0;

        // PREFIX: Match characters of t from left to right.
        for (int i = 0; i < n; i++) {

            // Skip characters of t until we find a match.
            while (j < m && s[i] != t[j]) {
                j++;
            }

            if (j < m) {
                // Store the index of the matched character in t.
                prefixEnd[i + 1] = j;
                j++;
            } else {
                // No character of t could be matched here.
                prefixEnd[i + 1] = -1;
            }
        }

        // Base case: No characters available in the suffix of s.
        suffixStart[n] = m;
        j = m - 1;

        // SUFFIX: Match characters of t from right to left.
        for (int i = n - 1; i >= 0; i--) {

            // Skip characters of t until we find a match.
            while (j >= 0 && s[i] != t[j]) {
                j--;
            }

            if (j >= 0) {
                // Store the matched index of t.
                suffixStart[i] = j;
                j--;
            } else {
                // No character of t could be matched.
                suffixStart[i] = -1;
            }
        }

        // Try every position as the character to be modified.
        for (int i = 0; i < n; i++) {

            // Last matched index from the left.
            int previousIndex = prefixEnd[i];

            // First matched index from the right.
            int nextIndex = suffixStart[i + 1];

            // If the left side cannot match anything,
            // skip this position.
            if (i > 0 && previousIndex == -1) {
                continue;
            }

            // If the right side cannot match anything,
            // skip this position.
            if (nextIndex == -1) {
                continue;
            }

            // Check whether there is enough separation
            // between the prefix and suffix matches.
            if (nextIndex - previousIndex >= 2) {
                return true;
            }
        }

        return false;
    }
};
