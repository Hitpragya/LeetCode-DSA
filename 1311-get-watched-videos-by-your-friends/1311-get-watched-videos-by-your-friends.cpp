class Solution {
public:
    vector<string> watchedVideosByFriends(vector<vector<string>>& watchedVideos,
                                          vector<vector<int>>& friends,
                                          int id, int level) {
        const int peopleCount = friends.size();
        vector<bool> visited(peopleCount, false);
        queue<int> bfsQueue;

        visited[id] = true;
        bfsQueue.push(id);

        for (int currentLevel = 0; currentLevel < level; ++currentLevel) {
            int layerSize = bfsQueue.size();
            while (layerSize--) {
                int person = bfsQueue.front();
                bfsQueue.pop();
                for (int neighbor : friends[person]) {
                    if (!visited[neighbor]) {
                        visited[neighbor] = true;
                        bfsQueue.push(neighbor);
                    }
                }
            }
        }

        unordered_map<string, int> videoFrequency;
        while (!bfsQueue.empty()) {
            int person = bfsQueue.front();
            bfsQueue.pop();
            for (const string& video : watchedVideos[person]) {
                ++videoFrequency[video];
            }
        }

        vector<pair<int, string>> rankedVideos;
        rankedVideos.reserve(videoFrequency.size());
        for (const auto& [video, frequency] : videoFrequency) {
            rankedVideos.emplace_back(frequency, video);
        }
        sort(rankedVideos.begin(), rankedVideos.end());

        vector<string> result;
        result.reserve(rankedVideos.size());
        for (const auto& [frequency, video] : rankedVideos) {
            result.push_back(video);
        }
        return result;
    }
};