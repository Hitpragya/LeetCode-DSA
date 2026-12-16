class Solution {
public:
    char findKthBit(int n, int k) {
        if (n == 1) {
            return '0';
        }

        int middlePosition = 1 << (n - 1);

        if (k == middlePosition) {
            return '1';
        }

        if (k < middlePosition) {
            return findKthBit(n - 1, k);
        }

        char mirroredBit = findKthBit(n - 1, (1 << n) - k);
        return mirroredBit == '0' ? '1' : '0';
    }
};