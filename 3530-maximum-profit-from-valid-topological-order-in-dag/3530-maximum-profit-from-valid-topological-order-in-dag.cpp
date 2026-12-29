class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> prerequisiteMask(n, 0);
        for (const auto& edge : edges) {
            prerequisiteMask[edge[1]] |= (1 << edge[0]);
        }

        const int totalStates = 1 << n;
        vector<int> bestProfit(totalStates, -1);
        bestProfit[0] = 0;

        for (int placedMask = 0; placedMask < totalStates; ++placedMask) {
            if (bestProfit[placedMask] < 0) continue;
            const int position = __builtin_popcount(placedMask) + 1;

            for (int node = 0; node < n; ++node) {
                if (placedMask & (1 << node)) continue;
                if ((prerequisiteMask[node] & placedMask) != prerequisiteMask[node]) continue;

                const int nextMask = placedMask | (1 << node);
                const int candidate = bestProfit[placedMask] + score[node] * position;
                bestProfit[nextMask] = max(bestProfit[nextMask], candidate);
            }
        }

        return bestProfit[totalStates - 1];
    }
};