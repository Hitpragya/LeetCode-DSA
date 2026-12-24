class Solution {
public:
    vector<vector<int>> allPathsSourceTarget(vector<vector<int>>& graph) {
        const int targetNode = static_cast<int>(graph.size()) - 1;
        vector<vector<int>> allPaths;
        vector<int> currentPath{0};
        explore(0, targetNode, graph, currentPath, allPaths);
        return allPaths;
    }

private:
    void explore(int node, int targetNode, const vector<vector<int>>& graph,
                 vector<int>& currentPath, vector<vector<int>>& allPaths) {
        if (node == targetNode) {
            allPaths.push_back(currentPath);
            return;
        }
        for (int neighbor : graph[node]) {
            currentPath.push_back(neighbor);
            explore(neighbor, targetNode, graph, currentPath, allPaths);
            currentPath.pop_back();
        }
    }
};