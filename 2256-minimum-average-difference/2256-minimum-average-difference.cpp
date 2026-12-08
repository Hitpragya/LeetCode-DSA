class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        long long totalSum = 0;
        for (int value : nums) {
            totalSum += value;
        }

        long long leftSum = 0;
        long long bestDifference = LLONG_MAX;
        int bestIndex = 0;
        int length = nums.size();

        for (int index = 0; index < length; index++) {
            leftSum += nums[index];
            long long rightSum = totalSum - leftSum;

            long long leftAverage = leftSum / (index + 1);
            long long rightAverage = 0;

            if (index < length - 1) {
                rightAverage = rightSum / (length - index - 1);
            }

            long long difference = abs(leftAverage - rightAverage);

            if (difference < bestDifference) {
                bestDifference = difference;
                bestIndex = index;
            }
        }

        return bestIndex;
    }
};