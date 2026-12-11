class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();

        if (n > m) return false;

        vector<int> prefixConsumed(n + 1, m + 1);
        prefixConsumed[0] = 0;

        int tIndex = 0;

        for (int i = 0; i < n; ++i) {
            while (tIndex < m && t[tIndex] != s[i]) {
                ++tIndex;
            }

            if (tIndex == m) {
                break;
            }

            prefixConsumed[i + 1] = tIndex + 1;
            ++tIndex;
        }

        vector<int> suffixStart(n + 1, -1);
        suffixStart[n] = m;

        tIndex = m - 1;

        for (int i = n - 1; i >= 0; --i) {
            while (tIndex >= 0 && t[tIndex] != s[i]) {
                --tIndex;
            }

            if (tIndex < 0) {
                break;
            }

            suffixStart[i] = tIndex;
            --tIndex;
        }

        for (int i = 0; i < n; ++i) {
            if (prefixConsumed[i] < suffixStart[i + 1]) {
                return true;
            }
        }

        return false;
    }
};