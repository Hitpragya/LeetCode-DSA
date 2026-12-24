class Solution {
public:
    bool validPath(int n, vector<vector<int>>& edges, int source, int destination) {
        vector<int> parent(n);
        vector<int> setSize(n, 1);
        iota(parent.begin(), parent.end(), 0);

        function<int(int)> findRoot = [&](int node) {
            while (parent[node] != node) {
                parent[node] = parent[parent[node]];
                node = parent[node];
            }
            return node;
        };

        for (const auto& edge : edges) {
            int rootU = findRoot(edge[0]);
            int rootV = findRoot(edge[1]);
            if (rootU == rootV) continue;
            if (setSize[rootU] < setSize[rootV]) swap(rootU, rootV);
            parent[rootV] = rootU;
            setSize[rootU] += setSize[rootV];
        }

        return findRoot(source) == findRoot(destination);
    }
}; 