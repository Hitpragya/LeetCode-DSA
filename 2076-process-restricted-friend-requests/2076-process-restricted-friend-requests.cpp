class Solution {
public:
    vector<int> parent;
    vector<int> componentSize;

    int find(int person) {
        while (parent[person] != person) {
            parent[person] = parent[parent[person]];
            person = parent[person];
        }
        return person;
    }

    void unite(int first, int second) {
        int rootFirst = find(first);
        int rootSecond = find(second);

        if (rootFirst == rootSecond) {
            return;
        }

        if (componentSize[rootFirst] < componentSize[rootSecond]) {
            swap(rootFirst, rootSecond);
        }

        parent[rootSecond] = rootFirst;
        componentSize[rootFirst] += componentSize[rootSecond];
    }

    bool canMerge(int firstRoot, int secondRoot, vector<vector<int>>& restrictions) {
        for (const auto& restriction : restrictions) {
            int restrictedFirst = find(restriction[0]);
            int restrictedSecond = find(restriction[1]);

            if ((restrictedFirst == firstRoot && restrictedSecond == secondRoot) ||
                (restrictedFirst == secondRoot && restrictedSecond == firstRoot)) {
                return false;
            }
        }

        return true;
    }

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        parent.resize(n);
        componentSize.assign(n, 1);

        for (int person = 0; person < n; person++) {
            parent[person] = person;
        }

        vector<bool> result;
        result.reserve(requests.size());

        for (const auto& request : requests) {
            int first = request[0];
            int second = request[1];

            int firstRoot = find(first);
            int secondRoot = find(second);

            if (firstRoot == secondRoot || canMerge(firstRoot, secondRoot, restrictions)) {
                unite(first, second);
                result.push_back(true);
            } else {
                result.push_back(false);
            }
        }

        return result;
    }
};