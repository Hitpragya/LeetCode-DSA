class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        vector<int> left(n, 1), right(n, 1);

        for (int i = 1; i < n; i++) {
            if (i >= 2 && nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2])
                left[i] = left[i - 1] + 1;
            else
                left[i] = 2;
        }

        for (int i = n - 2; i >= 0; i--) {
            if (i + 2 < n && nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1])
                right[i] = right[i + 1] + 1;
            else
                right[i] = 2;
        }

        int answer = 1;
        for (int i = 1; i < n; i++)
            answer = max(answer, left[i]);

        for (int i = 0; i < n; i++) {
            int leftLength = (i > 0) ? left[i - 1] : 0;
            int rightLength = (i + 1 < n) ? right[i + 1] : 0;

            answer = max(answer, leftLength + 1);
            answer = max(answer, rightLength + 1);

            if (i > 0 && i + 1 < n) {
                int gap = nums[i + 1] - nums[i - 1];

                if (gap % 2 == 0) {
                    int difference = gap / 2;

                    int leftPart = 1;
                    if (leftLength >= 2 && nums[i - 1] - nums[i - 2] == difference)
                        leftPart = leftLength;

                    int rightPart = 1;
                    if (rightLength >= 2 && nums[i + 2] - nums[i + 1] == difference)
                        rightPart = rightLength;

                    answer = max(answer, leftPart + rightPart + 1);
                }
            }
        }

        return answer;
    }
};