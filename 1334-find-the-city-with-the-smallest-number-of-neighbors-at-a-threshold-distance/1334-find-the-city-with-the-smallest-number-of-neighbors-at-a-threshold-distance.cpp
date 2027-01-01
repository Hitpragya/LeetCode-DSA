class Solution {
public:
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
        const int INF = 1e9;
        vector<vector<int>> distance(n, vector<int>(n, INF));
        for (int city = 0; city < n; ++city) {
            distance[city][city] = 0;
        }
        for (const auto& edge : edges) {
            distance[edge[0]][edge[1]] = edge[2];
            distance[edge[1]][edge[0]] = edge[2];
        }
        for (int middle = 0; middle < n; ++middle) {
            for (int from = 0; from < n; ++from) {
                if (distance[from][middle] == INF) continue;
                for (int to = 0; to < n; ++to) {
                    if (distance[middle][to] == INF) continue;
                    distance[from][to] = min(distance[from][to],
                                             distance[from][middle] + distance[middle][to]);
                }
            }
        }
        int answerCity = -1;
        int fewestNeighbors = INT_MAX;
        for (int city = 0; city < n; ++city) {
            int neighborCount = 0;
            for (int other = 0; other < n; ++other) {
                if (other != city && distance[city][other] <= distanceThreshold) {
                    ++neighborCount;
                }
            }
            if (neighborCount <= fewestNeighbors) {
                fewestNeighbors = neighborCount;
                answerCity = city;
            }
        }
        return answerCity;
    }
};