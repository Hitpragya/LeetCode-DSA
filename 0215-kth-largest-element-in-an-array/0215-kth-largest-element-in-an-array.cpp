class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        int n = nums.size();
        int targetIndex = n - k;
        int left = 0;
        int right = n - 1;

        while (left < right) {
            int pivotIndex = left + rand() % (right - left + 1);
            int pivotValue = nums[pivotIndex];

            int lessThanPivot = left;
            int current = left;
            int greaterThanPivot = right;

            while (current <= greaterThanPivot) {
                if (nums[current] < pivotValue) {
                    swap(nums[lessThanPivot], nums[current]);
                    ++lessThanPivot;
                    ++current;
                } else if (nums[current] > pivotValue) {
                    swap(nums[current], nums[greaterThanPivot]);
                    --greaterThanPivot;
                } else {
                    ++current;
                }
            }

            if (targetIndex < lessThanPivot) {
                right = lessThanPivot - 1;
            } else if (targetIndex > greaterThanPivot) {
                left = greaterThanPivot + 1;
            } else {
                return pivotValue;
            }
        }

        return nums[left];
    }
};