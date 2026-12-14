class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int rows = grid.size();
        int cols = grid[0].size();
        int answer = 0;

        vector<int> previous(cols + 2, 0);
        vector<int> current(cols + 2, 0);

        for (int row = rows - 1; row >= 0; row--) {
            for (int col = 0; col < cols; col++) {
                current[col + 1] = grid[row][col] ?
                    1 + min({previous[col],
                             previous[col + 1],
                             previous[col + 2]}) : 0;

                answer += max(0, current[col + 1] - 1);
            }
            swap(previous, current);
        }

        fill(previous.begin(), previous.end(), 0);

        for (int row = 0; row < rows; row++) {
            for (int col = 0; col < cols; col++) {
                current[col + 1] = grid[row][col] ?
                    1 + min({previous[col],
                             previous[col + 1],
                             previous[col + 2]}) : 0;

                answer += max(0, current[col + 1] - 1);
            }
            swap(previous, current);
        }

        return answer;
    }
};