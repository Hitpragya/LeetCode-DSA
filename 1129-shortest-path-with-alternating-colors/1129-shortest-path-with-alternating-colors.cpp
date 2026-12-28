class Solution {
public:
    vector<int> shortestAlternatingPaths(int n, vector<vector<int>>& redEdges, vector<vector<int>>& blueEdges) {
        vector<vector<vector<int>>> graph(2, vector<vector<int>>(n));
        for (const auto& edge : redEdges) graph[0][edge[0]].push_back(edge[1]);
        for (const auto& edge : blueEdges) graph[1][edge[0]].push_back(edge[1]);

        vector<array<int, 2>> distance(n, {-1, -1});
        queue<pair<int, int>> bfsQueue;
        distance[0] = {0, 0};
        bfsQueue.push({0, 0});
        bfsQueue.push({0, 1});

        while (!bfsQueue.empty()) {
            auto [node, lastColor] = bfsQueue.front();
            bfsQueue.pop();
            int nextColor = 1 - lastColor;
            for (int neighbor : graph[nextColor][node]) {
                if (distance[neighbor][nextColor] == -1) {
                    distance[neighbor][nextColor] = distance[node][lastColor] + 1;
                    bfsQueue.push({neighbor, nextColor});
                }
            }
        }

        vector<int> result(n);
        for (int node = 0; node < n; ++node) {
            int red = distance[node][0], blue = distance[node][1];
            if (red == -1) result[node] = blue;
            else if (blue == -1) result[node] = red;
            else result[node] = min(red, blue);
        }
        return result;
    }
};