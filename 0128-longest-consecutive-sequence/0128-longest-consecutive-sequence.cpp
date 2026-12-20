class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        unordered_set<int> uniqueValues(nums.begin(), nums.end());
        int longestStreak = 0;

        for (int value : uniqueValues) {
            if (uniqueValues.count(value - 1)) {
                continue;
            }
            int current = value;
            int length = 1;
            while (uniqueValues.count(current + 1)) {
                ++current;
                ++length;
            }
            longestStreak = max(longestStreak, length);
        }

        return longestStreak;
    }
};