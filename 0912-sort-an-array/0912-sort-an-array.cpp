class Solution {
public:
    vector<int> sortArray(vector<int>& nums) {
        int arraySize = nums.size();

        for (int currentWidth = 1; currentWidth < arraySize; currentWidth *= 2) {
            for (int left = 0; left < arraySize; left += 2 * currentWidth) {
                int mid = min(left + currentWidth - 1, arraySize - 1);
                int right = min(left + 2 * currentWidth - 1, arraySize - 1);
                mergeSortedRanges(nums, left, mid, right);
            }
        }

        return nums;
    }

private:
    void mergeSortedRanges(vector<int>& nums, int left, int mid, int right) {
        vector<int> mergedValues(right - left + 1);

        int leftIndex = left;
        int rightIndex = mid + 1;
        int mergedIndex = 0;

        while (leftIndex <= mid && rightIndex <= right) {
            if (nums[leftIndex] <= nums[rightIndex]) {
                mergedValues[mergedIndex++] = nums[leftIndex++];
            } else {
                mergedValues[mergedIndex++] = nums[rightIndex++];
            }
        }

        while (leftIndex <= mid) {
            mergedValues[mergedIndex++] = nums[leftIndex++];
        }

        while (rightIndex <= right) {
            mergedValues[mergedIndex++] = nums[rightIndex++];
        }

        for (int index = 0; index < (int)mergedValues.size(); ++index) {
            nums[left + index] = mergedValues[index];
        }
    }
};