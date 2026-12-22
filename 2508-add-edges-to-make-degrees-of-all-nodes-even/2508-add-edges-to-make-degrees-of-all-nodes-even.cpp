class Solution {
public:
    bool isPossible(int n, vector<vector<int>>& edges) {
        vector<unordered_set<int>> adjacency(n + 1);
        for (const auto& edge : edges) {
            adjacency[edge[0]].insert(edge[1]);
            adjacency[edge[1]].insert(edge[0]);
        }

        vector<int> oddNodes;
        for (int node = 1; node <= n; ++node) {
            if (adjacency[node].size() % 2 == 1) {
                oddNodes.push_back(node);
            }
        }

        auto connected = [&](int first, int second) {
            return adjacency[first].count(second) > 0;
        };

        int oddCount = static_cast<int>(oddNodes.size());

        if (oddCount == 0) {
            return true;
        }

        if (oddCount == 2) {
            int first = oddNodes[0];
            int second = oddNodes[1];
            if (!connected(first, second)) {
                return true;
            }
            for (int helper = 1; helper <= n; ++helper) {
                if (helper != first && helper != second &&
                    !connected(helper, first) && !connected(helper, second)) {
                    return true;
                }
            }
            return false;
        }

        if (oddCount == 4) {
            int a = oddNodes[0];
            int b = oddNodes[1];
            int c = oddNodes[2];
            int d = oddNodes[3];
            return (!connected(a, b) && !connected(c, d)) ||
                   (!connected(a, c) && !connected(b, d)) ||
                   (!connected(a, d) && !connected(b, c));
        }

        return false;
    }
};