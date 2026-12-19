class Solution {
public:
    string getHappyString(int n, int k) {
        const int totalHappyStrings = 3 << (n - 1);
        if (k > totalHappyStrings) {
            return "";
        }

        string result;
        result.reserve(n);
        int remainingRank = k - 1;

        for (int position = 0; position < n; ++position) {
            const int blockSize = 1 << (n - 1 - position);
            for (char letter : {'a', 'b', 'c'}) {
                if (!result.empty() && result.back() == letter) {
                    continue;
                }
                if (remainingRank < blockSize) {
                    result.push_back(letter);
                    break;
                }
                remainingRank -= blockSize;
            }
        }
        return result;
    }
};