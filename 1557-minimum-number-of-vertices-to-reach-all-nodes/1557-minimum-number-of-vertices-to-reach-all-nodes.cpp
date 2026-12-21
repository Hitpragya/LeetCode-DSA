class Solution {
public:
    vector<int> findSmallestSetOfVertices(int n, vector<vector<int>>& edges) {
        vector<bool> hasIncomingEdge(n, false);
        for (const auto& edge : edges) {
            hasIncomingEdge[edge[1]] = true;
        }
        vector<int> result;
        for (int vertex = 0; vertex < n; ++vertex) {
            if (!hasIncomingEdge[vertex]) {
                result.push_back(vertex);
            }
        }
        return result;
    }
};