class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        vector<int> prefix(n, 1), suffix(n, 1);

        for (int i = 1; i < n; ++i) {
            if (nums[i] >= nums[i - 1]) {
                prefix[i] = prefix[i - 1] + 1;
            }
        }

        for (int i = n - 2; i >= 0; --i) {
            if (nums[i] <= nums[i + 1]) {
                suffix[i] = suffix[i + 1] + 1;
            }
        }

        int best = 1;

        for (int i = 0; i < n; ++i) {
            best = max(best, prefix[i]);
            best = max(best, suffix[i]);
        }

        for (int i = 0; i < n; ++i) {
            int leftLength = (i > 0) ? prefix[i - 1] : 0;
            int rightLength = (i + 1 < n) ? suffix[i + 1] : 0;

            if (i > 0 && i + 1 < n && nums[i - 1] <= nums[i + 1]) {
                best = max(best, leftLength + rightLength + 1);
            } else {
                best = max(best, leftLength + 1);
                best = max(best, rightLength + 1);
            }
        }

        return best;
    }
};