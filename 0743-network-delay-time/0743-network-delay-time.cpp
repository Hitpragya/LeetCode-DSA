class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int, int>>> graph(n + 1);
        for (const auto& edge : times) {
            graph[edge[0]].push_back({edge[1], edge[2]});
        }

        vector<int> shortestTime(n + 1, INT_MAX);
        shortestTime[k] = 0;

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap;
        minHeap.push({0, k});

        while (!minHeap.empty()) {
            auto [currentTime, currentNode] = minHeap.top();
            minHeap.pop();

            if (currentTime > shortestTime[currentNode]) {
                continue;
            }

            for (const auto& [nextNode, travelTime] : graph[currentNode]) {
                int candidateTime = currentTime + travelTime;
                if (candidateTime < shortestTime[nextNode]) {
                    shortestTime[nextNode] = candidateTime;
                    minHeap.push({candidateTime, nextNode});
                }
            }
        }

        int totalDelay = *max_element(shortestTime.begin() + 1, shortestTime.end());
        return totalDelay == INT_MAX ? -1 : totalDelay;
    }
};