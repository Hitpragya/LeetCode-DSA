class Solution {
public:
    int minLights(vector<int>& lights) {
        const int roadLength = lights.size();
        vector<int> coverageDelta(roadLength + 1, 0);

        for (int index = 0; index < roadLength; ++index) {
            const int reach = lights[index];
            if (reach == 0) continue;
            const int left = max(0, index - reach);
            const int right = min(roadLength - 1, index + reach);
            ++coverageDelta[left];
            --coverageDelta[right + 1];
        }

        vector<bool> isLit(roadLength, false);
        int runningCoverage = 0;
        for (int index = 0; index < roadLength; ++index) {
            runningCoverage += coverageDelta[index];
            isLit[index] = runningCoverage > 0;
        }

        int additionalBulbs = 0;
        int position = 0;
        while (position < roadLength) {
            if (isLit[position]) {
                ++position;
            } else {
                ++additionalBulbs;
                position += 3;
            }
        }
        return additionalBulbs;
    }
};