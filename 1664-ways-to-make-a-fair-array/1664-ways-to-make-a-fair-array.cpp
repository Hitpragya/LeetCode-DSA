class Solution {
public:
    int waysToMakeFair(vector<int>& nums) {
        int totalEvenSum = 0;
        int totalOddSum = 0;

        for (int index = 0; index < nums.size(); index++) {
            if (index % 2 == 0) {
                totalEvenSum += nums[index];
            } else {
                totalOddSum += nums[index];
            }
        }

        int leftEvenSum = 0;
        int leftOddSum = 0;
        int validRemovals = 0;

        for (int index = 0; index < nums.size(); index++) {
            int remainingEvenSum = totalEvenSum - leftEvenSum;
            int remainingOddSum = totalOddSum - leftOddSum;

            int newEvenSum;
            int newOddSum;

            if (index % 2 == 0) {
                newEvenSum = leftEvenSum + remainingOddSum;
                newOddSum = leftOddSum + remainingEvenSum - nums[index];
            } else {
                newEvenSum = leftEvenSum + remainingOddSum - nums[index];
                newOddSum = leftOddSum + remainingEvenSum;
            }

            if (newEvenSum == newOddSum) {
                validRemovals++;
            }

            if (index % 2 == 0) {
                leftEvenSum += nums[index];
            } else {
                leftOddSum += nums[index];
            }
        }

        return validRemovals;
    }
};