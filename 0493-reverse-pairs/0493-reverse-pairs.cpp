class Solution {
public:
    int reversePairs(vector<int>& nums) {
        return countReversePairs(nums, 0, nums.size() - 1);
    }

private:
    int countReversePairs(vector<int>& nums, int left, int right) {
        if (left >= right) {
            return 0;
        }

        int mid = left + (right - left) / 2;
        int pairCount = countReversePairs(nums, left, mid) +
                        countReversePairs(nums, mid + 1, right);

        int rightIndex = mid + 1;
        for (int leftIndex = left; leftIndex <= mid; ++leftIndex) {
            while (rightIndex <= right &&
                   (long long)nums[leftIndex] > 2LL * nums[rightIndex]) {
                ++rightIndex;
            }
            pairCount += rightIndex - (mid + 1);
        }

        mergeSortedHalves(nums, left, mid, right);
        return pairCount;
    }

    void mergeSortedHalves(vector<int>& nums, int left, int mid, int right) {
        vector<int> merged;
        merged.reserve(right - left + 1);

        int leftIndex = left;
        int rightIndex = mid + 1;

        while (leftIndex <= mid && rightIndex <= right) {
            if (nums[leftIndex] <= nums[rightIndex]) {
                merged.push_back(nums[leftIndex++]);
            } else {
                merged.push_back(nums[rightIndex++]);
            }
        }

        while (leftIndex <= mid) {
            merged.push_back(nums[leftIndex++]);
        }

        while (rightIndex <= right) {
            merged.push_back(nums[rightIndex++]);
        }

        for (int index = left; index <= right; ++index) {
            nums[index] = merged[index - left];
        }
    }
};