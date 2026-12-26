class DisjointSet {
public:
    explicit DisjointSet(int size) : parent(size), componentSize(size, 1) {
        iota(parent.begin(), parent.end(), 0);
    }

    int findRoot(int vertex) {
        while (parent[vertex] != vertex) {
            parent[vertex] = parent[parent[vertex]];
            vertex = parent[vertex];
        }
        return vertex;
    }

    void unite(int firstVertex, int secondVertex) {
        int firstRoot = findRoot(firstVertex);
        int secondRoot = findRoot(secondVertex);
        if (firstRoot == secondRoot) {
            return;
        }
        if (componentSize[firstRoot] < componentSize[secondRoot]) {
            swap(firstRoot, secondRoot);
        }
        parent[secondRoot] = firstRoot;
        componentSize[firstRoot] += componentSize[secondRoot];
    }

private:
    vector<int> parent;
    vector<int> componentSize;
};

class Solution {
public:
    int countCompleteComponents(int n, vector<vector<int>>& edges) {
        DisjointSet disjointSet(n);
        for (const vector<int>& edge : edges) {
            disjointSet.unite(edge[0], edge[1]);
        }

        vector<int> verticesPerRoot(n, 0);
        vector<int> edgesPerRoot(n, 0);
        for (int vertex = 0; vertex < n; ++vertex) {
            ++verticesPerRoot[disjointSet.findRoot(vertex)];
        }
        for (const vector<int>& edge : edges) {
            ++edgesPerRoot[disjointSet.findRoot(edge[0])];
        }

        int completeComponents = 0;
        for (int vertex = 0; vertex < n; ++vertex) {
            if (disjointSet.findRoot(vertex) != vertex) {
                continue;
            }
            const int vertices = verticesPerRoot[vertex];
            if (edgesPerRoot[vertex] == vertices * (vertices - 1) / 2) {
                ++completeComponents;
            }
        }
        return completeComponents;
    }
};