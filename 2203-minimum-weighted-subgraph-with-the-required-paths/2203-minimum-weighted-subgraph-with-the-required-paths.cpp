class Solution {
public:
    using Graph = vector<vector<pair<int, int>>>;
    static constexpr long long INF = LLONG_MAX / 4;

    vector<long long> dijkstra(const Graph& graph, int source) {
        vector<long long> distance(graph.size(), INF);
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> minHeap;
        distance[source] = 0;
        minHeap.push({0, source});
        while (!minHeap.empty()) {
            auto [currentDistance, node] = minHeap.top();
            minHeap.pop();
            if (currentDistance > distance[node]) continue;
            for (auto [neighbor, weight] : graph[node]) {
                long long candidate = currentDistance + weight;
                if (candidate < distance[neighbor]) {
                    distance[neighbor] = candidate;
                    minHeap.push({candidate, neighbor});
                }
            }
        }
        return distance;
    }

    long long minimumWeight(int n, vector<vector<int>>& edges, int src1, int src2, int dest) {
        Graph forwardGraph(n), reverseGraph(n);
        for (const auto& edge : edges) {
            forwardGraph[edge[0]].push_back({edge[1], edge[2]});
            reverseGraph[edge[1]].push_back({edge[0], edge[2]});
        }
        vector<long long> distFromSrc1 = dijkstra(forwardGraph, src1);
        vector<long long> distFromSrc2 = dijkstra(forwardGraph, src2);
        vector<long long> distToDest = dijkstra(reverseGraph, dest);
        long long best = INF;
        for (int node = 0; node < n; ++node) {
            if (distFromSrc1[node] >= INF || distFromSrc2[node] >= INF || distToDest[node] >= INF) continue;
            best = min(best, distFromSrc1[node] + distFromSrc2[node] + distToDest[node]);
        }
        return best >= INF ? -1 : best;
    }
};