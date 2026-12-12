class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long largest = 0;
        long long secondLargest = 0;

        for (int value : nums) {
            long long magnitude = llabs(static_cast<long long>(value));

            if (magnitude >= largest) {
                secondLargest = largest;
                largest = magnitude;
            } else if (magnitude > secondLargest) {
                secondLargest = magnitude;
            }
        }

        return largest * secondLargest * 100000LL;
    }
};