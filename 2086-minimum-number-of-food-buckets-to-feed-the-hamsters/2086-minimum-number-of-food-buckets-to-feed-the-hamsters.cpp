class Solution {
public:
    int minimumBuckets(string hamsters) {
        int totalBuckets = 0;
        int length = hamsters.size();

        for (int index = 0; index < length; ++index) {
            if (hamsters[index] != 'H') {
                continue;
            }

            if (index > 0 && hamsters[index - 1] == 'B') {
                continue;
            }

            if (index + 1 < length && hamsters[index + 1] == '.') {
                hamsters[index + 1] = 'B';
                ++totalBuckets;
            } else if (index > 0 && hamsters[index - 1] == '.') {
                hamsters[index - 1] = 'B';
                ++totalBuckets;
            } else {
                return -1;
            }
        }

        return totalBuckets;
    }
};