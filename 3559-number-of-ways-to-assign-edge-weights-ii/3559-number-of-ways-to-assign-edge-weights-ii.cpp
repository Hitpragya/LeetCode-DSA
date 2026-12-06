class Solution {
public:
    vector<vector<int>> ancestor;
    vector<int> depth;
    vector<vector<int>> adjacency;
    int levels;
    const int MOD = 1'000'000'007;

    vector<int> assignEdgeWeights(vector<vector<int>>& edges, vector<vector<int>>& queries) {
        int nodeCount = edges.size() + 1;
        adjacency.assign(nodeCount + 1, {});

        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];
            adjacency[u].push_back(v);
            adjacency[v].push_back(u);
        }

        levels = 1;
        while ((1 << levels) < nodeCount) {
            ++levels;
        }

        ancestor.assign(levels, vector<int>(nodeCount + 1, 0));
        depth.assign(nodeCount + 1, 0);

        buildTree(nodeCount);

        vector<int> answers;
        answers.reserve(queries.size());

        for (const auto& query : queries) {
            int u = query[0];
            int v = query[1];
            int pathLength = distance(u, v);

            if (pathLength == 0) {
                answers.push_back(0);
            } else {
                answers.push_back(modularPower(2, pathLength - 1));
            }
        }

        return answers;
    }

private:
    void buildTree(int nodeCount) {
        vector<int> order;
        order.reserve(nodeCount);
        vector<bool> visited(nodeCount + 1, false);

        deque<int> pending;
        pending.push_back(1);
        visited[1] = true;
        ancestor[0][1] = 1;

        while (!pending.empty()) {
            int node = pending.front();
            pending.pop_front();
            order.push_back(node);

            for (int neighbor : adjacency[node]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    depth[neighbor] = depth[node] + 1;
                    ancestor[0][neighbor] = node;
                    pending.push_back(neighbor);
                }
            }
        }

        for (int level = 1; level < levels; ++level) {
            for (int node = 1; node <= nodeCount; ++node) {
                ancestor[level][node] = ancestor[level - 1][ancestor[level - 1][node]];
            }
        }
    }

    int distance(int u, int v) {
        int lcaNode = lowestCommonAncestor(u, v);
        return depth[u] + depth[v] - 2 * depth[lcaNode];
    }

    int lowestCommonAncestor(int u, int v) {
        if (depth[u] < depth[v]) {
            swap(u, v);
        }

        int heightDifference = depth[u] - depth[v];

        for (int level = 0; level < levels; ++level) {
            if (heightDifference & (1 << level)) {
                u = ancestor[level][u];
            }
        }

        if (u == v) {
            return u;
        }

        for (int level = levels - 1; level >= 0; --level) {
            if (ancestor[level][u] != ancestor[level][v]) {
                u = ancestor[level][u];
                v = ancestor[level][v];
            }
        }

        return ancestor[0][u];
    }

    long long modularPower(long long base, long long exponent) {
        long long result = 1;
        base %= MOD;

        while (exponent > 0) {
            if (exponent & 1) {
                result = result * base % MOD;
            }
            base = base * base % MOD;
            exponent >>= 1;
        }

        return result;
    }
};