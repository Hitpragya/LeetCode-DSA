class Solution {
public:
    int characterReplacement(string s, int k) {
        vector<int> frequency(26, 0);
        int left = 0;
        int maxFrequency = 0;
        int longest = 0;

        for (int right = 0; right < static_cast<int>(s.size()); ++right) {
            maxFrequency = max(maxFrequency, ++frequency[s[right] - 'A']);

            if ((right - left + 1) - maxFrequency > k) {
                --frequency[s[left] - 'A'];
                ++left;
            }

            longest = max(longest, right - left + 1);
        }

        return longest;
    }
};