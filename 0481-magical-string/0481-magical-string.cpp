class Solution {
public:
    int magicalString(int n) {
        if (n <= 3) return 1;

        vector<int> magical = {1, 2, 2};
        int ones = 1;
        int groupIndex = 2;
        int nextValue = 1;

        while (magical.size() < n) {
            int count = magical[groupIndex];

            for (int k = 0; k < count && magical.size() < n; ++k) {
                magical.push_back(nextValue);
                if (nextValue == 1) ++ones;
            }

            nextValue = 3 - nextValue;
            ++groupIndex;
        }

        return ones;
    }
};