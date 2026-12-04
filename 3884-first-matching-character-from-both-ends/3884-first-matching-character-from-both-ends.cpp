class Solution {
public:
    int firstMatchingIndex(string s) {
        int length = s.size();

        for (int index = 0; index < length; ++index) {
            int mirrorIndex = length - index - 1;

            if (s[index] == s[mirrorIndex]) {
                return index;
            }
        }

        return -1;
    }
};