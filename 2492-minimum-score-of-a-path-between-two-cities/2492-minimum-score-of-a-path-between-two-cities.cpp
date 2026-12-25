class DisjointSet {
public:
    explicit DisjointSet(int size) : parent(size + 1), componentSize(size + 1, 1) {
        iota(parent.begin(), parent.end(), 0);
    }

    int findRoot(int city) {
        while (parent[city] != city) {
            parent[city] = parent[parent[city]];
            city = parent[city];
        }
        return city;
    }

    void unite(int firstCity, int secondCity) {
        int firstRoot = findRoot(firstCity);
        int secondRoot = findRoot(secondCity);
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
    int minScore(int n, vector<vector<int>>& roads) {
        DisjointSet disjointSet(n);
        for (const vector<int>& road : roads) {
            disjointSet.unite(road[0], road[1]);
        }

        const int sourceRoot = disjointSet.findRoot(1);
        int minimumScore = INT_MAX;
        for (const vector<int>& road : roads) {
            if (disjointSet.findRoot(road[0]) == sourceRoot) {
                minimumScore = min(minimumScore, road[2]);
            }
        }
        return minimumScore;
    }
};