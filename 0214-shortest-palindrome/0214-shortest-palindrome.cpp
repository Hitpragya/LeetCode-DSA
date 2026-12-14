class Solution {
public:
    string shortestPalindrome(string s) {
        string reversed = s;
        reverse(reversed.begin(), reversed.end());

        string combined = s + "#" + reversed;
        int n = combined.size();
        vector<int> prefix(n, 0);

        for (int i = 1; i < n; ++i) {
            int j = prefix[i - 1];
            while (j > 0 && combined[i] != combined[j]) {
                j = prefix[j - 1];
            }
            if (combined[i] == combined[j]) {
                ++j;
            }
            prefix[i] = j;
        }

        int palindromePrefixLength = prefix[n - 1];
        string suffixToMirror = s.substr(palindromePrefixLength);
        reverse(suffixToMirror.begin(), suffixToMirror.end());

        return suffixToMirror + s;
    }
};