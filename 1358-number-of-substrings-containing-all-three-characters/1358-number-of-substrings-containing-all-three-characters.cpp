class Solution {
public:
    int numberOfSubstrings(string s) {
        vector<int> lastSeen(3, -1);
        int total = 0;

        for (int right = 0; right < static_cast<int>(s.size()); ++right) {
            lastSeen[s[right] - 'a'] = right;

            if (lastSeen[0] != -1 && lastSeen[1] != -1 && lastSeen[2] != -1) {
                int leftmost = min({lastSeen[0], lastSeen[1], lastSeen[2]});
                total += leftmost + 1;
            }
        }

        return total;
    }
};