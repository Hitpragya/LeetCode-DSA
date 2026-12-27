class Solution {
public:
    vector<vector<int>> highestPeak(vector<vector<int>>& isWater) {
        const int rows = isWater.size();
        const int cols = isWater[0].size();
        const int directions[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

        vector<vector<int>> height(rows, vector<int>(cols, -1));
        queue<pair<int, int>> bfsQueue;

        for (int row = 0; row < rows; ++row) {
            for (int col = 0; col < cols; ++col) {
                if (isWater[row][col] == 1) {
                    height[row][col] = 0;
                    bfsQueue.push({row, col});
                }
            }
        }

        while (!bfsQueue.empty()) {
            auto [currentRow, currentCol] = bfsQueue.front();
            bfsQueue.pop();

            for (const auto& direction : directions) {
                int nextRow = currentRow + direction[0];
                int nextCol = currentCol + direction[1];

                if (nextRow < 0 || nextRow >= rows || nextCol < 0 || nextCol >= cols) {
                    continue;
                }
                if (height[nextRow][nextCol] != -1) {
                    continue;
                }

                height[nextRow][nextCol] = height[currentRow][currentCol] + 1;
                bfsQueue.push({nextRow, nextCol});
            }
        }

        return height;
    }
};