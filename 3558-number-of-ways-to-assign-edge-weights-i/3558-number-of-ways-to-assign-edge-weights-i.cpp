class Solution {
public:
    int assignEdgeWeights(vector<vector<int>>& edges) {
        const int MOD = 1'000'000'007;
        int totalNodes = edges.size() + 1;

        vector<vector<int>> adjacency(totalNodes + 1);
        for (const auto& edge : edges) {
            int from = edge[0];
            int to = edge[1];
            adjacency[from].push_back(to);
            adjacency[to].push_back(from);
        }

        vector<int> depth(totalNodes + 1, -1);
        queue<int> nodes;
        nodes.push(1);
        depth[1] = 0;

        int maximumDepth = 0;

        while (!nodes.empty()) {
            int currentNode = nodes.front();
            nodes.pop();

            maximumDepth = max(maximumDepth, depth[currentNode]);

            for (int neighbor : adjacency[currentNode]) {
                if (depth[neighbor] == -1) {
                    depth[neighbor] = depth[currentNode] + 1;
                    nodes.push(neighbor);
                }
            }
        }

        return modularPower(2, maximumDepth - 1, MOD);
    }

private:
    int modularPower(int base, int exponent, int modulus) {
        long long result = 1;
        long long currentBase = base;

        while (exponent > 0) {
            if (exponent & 1) {
                result = (result * currentBase) % modulus;
            }

            currentBase = (currentBase * currentBase) % modulus;
            exponent >>= 1;
        }

        return static_cast<int>(result);
    }
};