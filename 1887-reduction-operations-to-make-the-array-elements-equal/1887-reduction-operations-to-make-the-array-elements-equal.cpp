class Solution {
public:
    int reductionOperations(vector<int>& nums) {
        sort(nums.begin(), nums.end());

        int totalOperations = 0;
        int currentLevel = 0;

        for (int index = 1; index < nums.size(); index++) {
            if (nums[index] != nums[index - 1]) {
                currentLevel++;
            }
            totalOperations += currentLevel;
        }

        return totalOperations;
    }
};