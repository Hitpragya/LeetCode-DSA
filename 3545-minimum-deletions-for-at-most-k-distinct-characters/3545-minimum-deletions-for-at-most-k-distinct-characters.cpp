class Solution {
public:
    int minDeletion(string s, int k) {
        array<int, 26> letterFrequency{};
        for (char letter : s) {
            ++letterFrequency[letter - 'a'];
        }

        vector<int> presentFrequencies;
        for (int frequency : letterFrequency) {
            if (frequency > 0) {
                presentFrequencies.push_back(frequency);
            }
        }

        int distinctCount = static_cast<int>(presentFrequencies.size());
        int lettersToRemove = distinctCount - k;
        if (lettersToRemove <= 0) {
            return 0;
        }

        sort(presentFrequencies.begin(), presentFrequencies.end());

        int totalDeletions = 0;
        for (int index = 0; index < lettersToRemove; ++index) {
            totalDeletions += presentFrequencies[index];
        }
        return totalDeletions;
    }
};