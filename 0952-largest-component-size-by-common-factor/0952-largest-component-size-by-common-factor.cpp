class DisjointSet {
public:
    explicit DisjointSet(int nodeCount) : parent(nodeCount), componentSize(nodeCount, 1) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int node) {
        while (parent[node] != node) {
            parent[node] = parent[parent[node]];
            node = parent[node];
        }
        return node;
    }

    void unite(int first, int second) {
        int firstRoot = find(first);
        int secondRoot = find(second);
        if (firstRoot == secondRoot) return;
        if (componentSize[firstRoot] < componentSize[secondRoot]) swap(firstRoot, secondRoot);
        parent[secondRoot] = firstRoot;
        componentSize[firstRoot] += componentSize[secondRoot];
    }

private:
    vector<int> parent;
    vector<int> componentSize;
};

class Solution {
public:
    int largestComponentSize(vector<int>& nums) {
        int maxValue = *max_element(nums.begin(), nums.end());
        DisjointSet disjointSet(maxValue + 1);

        for (int value : nums) {
            for (int factor = 2; factor * factor <= value; ++factor) {
                if (value % factor == 0) {
                    disjointSet.unite(value, factor);
                    disjointSet.unite(value, value / factor);
                }
            }
        }

        vector<int> rootFrequency(maxValue + 1, 0);
        int largestComponent = 0;
        for (int value : nums) {
            int root = disjointSet.find(value);
            largestComponent = max(largestComponent, ++rootFrequency[root]);
        }
        return largestComponent;
    }
};