class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adjacency;
        unordered_map<int, int> outDegree;
        unordered_map<int, int> inDegree;

        for (const auto& edge : pairs) {
            int from = edge[0];
            int to = edge[1];

            adjacency[from].push_back(to);
            outDegree[from]++;
            inDegree[to]++;
        }

        int startNode = pairs[0][0];

        for (const auto& [node, degree] : outDegree) {
            if (degree == inDegree[node] + 1) {
                startNode = node;
                break;
            }
        }

        vector<int> eulerianPath;
        stack<int> traversalStack;
        traversalStack.push(startNode);

        while (!traversalStack.empty()) {
            int currentNode = traversalStack.top();

            if (!adjacency[currentNode].empty()) {
                int nextNode = adjacency[currentNode].back();
                adjacency[currentNode].pop_back();
                traversalStack.push(nextNode);
            } else {
                eulerianPath.push_back(currentNode);
                traversalStack.pop();
            }
        }

        reverse(eulerianPath.begin(), eulerianPath.end());

        vector<vector<int>> arrangement;
        arrangement.reserve(pairs.size());

        for (int index = 0; index + 1 < eulerianPath.size(); index++) {
            arrangement.push_back({eulerianPath[index], eulerianPath[index + 1]});
        }

        return arrangement;
    }
};