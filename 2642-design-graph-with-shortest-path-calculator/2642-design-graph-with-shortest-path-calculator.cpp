class Graph {
public:
    Graph(int n, vector<vector<int>>& edges)
        : nodeCount(n), distance(n, vector<long long>(n, INF)) {
        for (int node = 0; node < n; ++node) {
            distance[node][node] = 0;
        }
        for (const auto& edge : edges) {
            distance[edge[0]][edge[1]] = edge[2];
        }
        for (int middle = 0; middle < n; ++middle) {
            for (int from = 0; from < n; ++from) {
                if (distance[from][middle] >= INF) continue;
                for (int to = 0; to < n; ++to) {
                    if (distance[middle][to] >= INF) continue;
                    distance[from][to] = min(distance[from][to],
                                             distance[from][middle] + distance[middle][to]);
                }
            }
        }
    }

    void addEdge(vector<int> edge) {
        int source = edge[0], target = edge[1];
        long long cost = edge[2];
        for (int from = 0; from < nodeCount; ++from) {
            if (distance[from][source] >= INF) continue;
            for (int to = 0; to < nodeCount; ++to) {
                if (distance[target][to] >= INF) continue;
                distance[from][to] = min(distance[from][to],
                                         distance[from][source] + cost + distance[target][to]);
            }
        }
    }

    int shortestPath(int node1, int node2) {
        return distance[node1][node2] >= INF ? -1 : static_cast<int>(distance[node1][node2]);
    }

private:
    static constexpr long long INF = 1e12;
    int nodeCount;
    vector<vector<long long>> distance;
};