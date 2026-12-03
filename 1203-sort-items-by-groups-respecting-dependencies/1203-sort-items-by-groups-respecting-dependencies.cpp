class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int totalGroups = m;

        for (int item = 0; item < n; item++) {
            if (group[item] == -1) {
                group[item] = totalGroups++;
            }
        }

        vector<vector<int>> groupGraph(totalGroups);
        vector<int> groupIndegree(totalGroups, 0);

        vector<vector<int>> itemGraph(n);
        vector<int> itemIndegree(n, 0);

        for (int item = 0; item < n; item++) {
            for (int prerequisite : beforeItems[item]) {
                itemGraph[prerequisite].push_back(item);
                itemIndegree[item]++;

                if (group[prerequisite] != group[item]) {
                    groupGraph[group[prerequisite]].push_back(group[item]);
                    groupIndegree[group[item]]++;
                }
            }
        }

        vector<int> groupOrder = topologicalSort(totalGroups, groupGraph, groupIndegree);
        if ((int)groupOrder.size() != totalGroups) {
            return {};
        }

        vector<vector<int>> itemsInGroup(totalGroups);
        for (int item = 0; item < n; item++) {
            itemsInGroup[group[item]].push_back(item);
        }

        vector<int> result;
        result.reserve(n);

        for (int currentGroup : groupOrder) {
            vector<int>& groupItems = itemsInGroup[currentGroup];
            int groupSize = groupItems.size();

            vector<int> localIndex(n, -1);
            for (int position = 0; position < groupSize; position++) {
                localIndex[groupItems[position]] = position;
            }

            vector<vector<int>> localGraph(groupSize);
            vector<int> localIndegree(groupSize, 0);

            for (int item : groupItems) {
                for (int prerequisite : beforeItems[item]) {
                    if (group[prerequisite] == currentGroup) {
                        localGraph[localIndex[prerequisite]].push_back(localIndex[item]);
                        localIndegree[localIndex[item]]++;
                    }
                }
            }

            vector<int> localOrder = topologicalSort(groupSize, localGraph, localIndegree);
            if ((int)localOrder.size() != groupSize) {
                return {};
            }

            for (int localPosition : localOrder) {
                result.push_back(groupItems[localPosition]);
            }
        }

        return result;
    }

private:
    vector<int> topologicalSort(int nodeCount, const vector<vector<int>>& graph, vector<int> indegree) {
        queue<int> readyNodes;
        vector<int> order;
        order.reserve(nodeCount);

        for (int node = 0; node < nodeCount; node++) {
            if (indegree[node] == 0) {
                readyNodes.push(node);
            }
        }

        while (!readyNodes.empty()) {
            int currentNode = readyNodes.front();
            readyNodes.pop();

            order.push_back(currentNode);

            for (int nextNode : graph[currentNode]) {
                if (--indegree[nextNode] == 0) {
                    readyNodes.push(nextNode);
                }
            }
        }

        return order;
    }
};