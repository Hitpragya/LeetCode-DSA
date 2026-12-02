class Solution {
public:
    int find(vector<int>& parent, int node) {
        if (parent[node] != node) {
            parent[node] = find(parent, parent[node]);
        }
        return parent[node];
    }

    void unite(vector<int>& parent, int first, int second) {
        int rootFirst = find(parent, first);
        int rootSecond = find(parent, second);

        if (rootFirst != rootSecond) {
            parent[rootSecond] = rootFirst;
        }
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int length = s.size();
        vector<int> parent(length);

        iota(parent.begin(), parent.end(), 0);

        for (const vector<int>& pair : pairs) {
            unite(parent, pair[0], pair[1]);
        }

        unordered_map<int, vector<int>> componentIndices;
        unordered_map<int, vector<char>> componentCharacters;

        for (int index = 0; index < length; index++) {
            int root = find(parent, index);
            componentIndices[root].push_back(index);
            componentCharacters[root].push_back(s[index]);
        }

        for (auto& [root, indices] : componentIndices) {
            vector<char>& characters = componentCharacters[root];

            sort(indices.begin(), indices.end());
            sort(characters.begin(), characters.end());

            for (int position = 0; position < indices.size(); position++) {
                s[indices[position]] = characters[position];
            }
        }

        return s ;
    }
};