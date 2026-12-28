class Solution {
public:
    int numBusesToDestination(vector<vector<int>>& routes, int source, int target) {
        if (source == target) {
            return 0;
        }

        unordered_map<int, vector<int>> busesAtStop;
        for (int busIndex = 0; busIndex < routes.size(); ++busIndex) {
            for (int stop : routes[busIndex]) {
                busesAtStop[stop].push_back(busIndex);
            }
        }

        if (!busesAtStop.count(source) || !busesAtStop.count(target)) {
            return -1;
        }

        vector<bool> busVisited(routes.size(), false);
        queue<int> busQueue;
        for (int busIndex : busesAtStop[source]) {
            busVisited[busIndex] = true;
            busQueue.push(busIndex);
        }

        int busesTaken = 1;
        while (!busQueue.empty()) {
            int levelSize = busQueue.size();
            while (levelSize--) {
                int currentBus = busQueue.front();
                busQueue.pop();

                for (int stop : routes[currentBus]) {
                    if (stop == target) {
                        return busesTaken;
                    }
                    auto stopIterator = busesAtStop.find(stop);
                    if (stopIterator == busesAtStop.end()) {
                        continue;
                    }
                    for (int nextBus : stopIterator->second) {
                        if (!busVisited[nextBus]) {
                            busVisited[nextBus] = true;
                            busQueue.push(nextBus);
                        }
                    }
                    busesAtStop.erase(stopIterator);
                }
            }
            ++busesTaken;
        }

        return -1;
    }
};