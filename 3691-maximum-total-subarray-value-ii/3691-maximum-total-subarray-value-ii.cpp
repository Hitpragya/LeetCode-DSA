class Solution {
public:
    long long maxTotalValue(vector<int>& nums, int k) {
        int n = nums.size();
        int maxLevel = __lg(n) + 1;

        vector<vector<int>> maxTable(maxLevel, vector<int>(n));
        vector<vector<int>> minTable(maxLevel, vector<int>(n));

        for (int index = 0; index < n; ++index) {
            maxTable[0][index] = nums[index];
            minTable[0][index] = nums[index];
        }

        for (int level = 1; level < maxLevel; ++level) {
            int blockLength = 1 << level;
            for (int index = 0; index + blockLength <= n; ++index) {
                int halfLength = 1 << (level - 1);
                maxTable[level][index] = max(
                    maxTable[level - 1][index],
                    maxTable[level - 1][index + halfLength]
                );
                minTable[level][index] = min(
                    minTable[level - 1][index],
                    minTable[level - 1][index + halfLength]
                );
            }
        }

        auto queryMax = [&](int left, int right) {
            int level = __lg(right - left + 1);
            return max(
                maxTable[level][left],
                maxTable[level][right - (1 << level) + 1]
            );
        };

        auto queryMin = [&](int left, int right) {
            int level = __lg(right - left + 1);
            return min(
                minTable[level][left],
                minTable[level][right - (1 << level) + 1]
            );
        };

        priority_queue<tuple<long long, int, int>> candidates;

        for (int left = 0; left < n; ++left) {
            long long value = queryMax(left, n - 1) - queryMin(left, n - 1);
            candidates.push({value, left, n - 1});
        }

        long long totalValue = 0;

        for (int selected = 0; selected < k; ++selected) {
            auto [value, left, right] = candidates.top();
            candidates.pop();

            totalValue += value;

            if (left < right) {
                int nextRight = right - 1;
                long long nextValue = queryMax(left, nextRight) - queryMin(left, nextRight);
                candidates.push({nextValue, left, nextRight});
            }
        }

        return totalValue;
    }
};