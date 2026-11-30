class Solution {
public:
    int minSubarray(vector<int>& nums, int p) {
        long long totalSum = 0;

        for (int value : nums) {
            totalSum += value;
        }

        int targetRemainder = totalSum % p;

        if (targetRemainder == 0) {
            return 0;
        }

        unordered_map<int, int> latestIndexByRemainder;
        latestIndexByRemainder[0] = -1;

        long long currentPrefixSum = 0;
        int shortestRemovalLength = nums.size();

        for (int index = 0; index < nums.size(); index++) {
            currentPrefixSum += nums[index];
            int currentRemainder = currentPrefixSum % p;
            int neededRemainder = (currentRemainder - targetRemainder + p) % p;

            if (latestIndexByRemainder.count(neededRemainder)) {
                int removalLength = index - latestIndexByRemainder[neededRemainder];
                shortestRemovalLength = min(shortestRemovalLength, removalLength);
            }

            latestIndexByRemainder[currentRemainder] = index;
        }

        return shortestRemovalLength == nums.size() ? -1 : shortestRemovalLength;
    }
};