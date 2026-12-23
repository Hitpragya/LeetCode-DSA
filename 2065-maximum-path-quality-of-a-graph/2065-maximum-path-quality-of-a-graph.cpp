class Solution {
public:
    int maximalPathQuality(vector<int>& values, vector<vector<int>>& edges, int maxTime) {
        const int nodeCount = values.size();
        vector<vector<pair<int, int>>> adjacency(nodeCount);
        for (const auto& edge : edges) {
            adjacency[edge[0]].emplace_back(edge[1], edge[2]);
            adjacency[edge[1]].emplace_back(edge[0], edge[2]);
        }

        vector<int> visitCount(nodeCount, 0);
        visitCount[0] = 1;
        int bestQuality = values[0];

        function<void(int, int, int)> explore = [&](int node, int timeUsed, int currentQuality) {
            if (node == 0) {
                bestQuality = max(bestQuality, currentQuality);
            }
            for (const auto& [neighbor, travelTime] : adjacency[node]) {
                const int newTime = timeUsed + travelTime;
                if (newTime > maxTime) continue;

                int newQuality = currentQuality;
                if (visitCount[neighbor] == 0) {
                    newQuality += values[neighbor];
                }
                ++visitCount[neighbor];
                explore(neighbor, newTime, newQuality);
                --visitCount[neighbor];
            }
        };

        explore(0, 0, values[0]);
        return bestQuality;
    }
};