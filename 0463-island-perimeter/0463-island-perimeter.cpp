class Solution {
public:
    int islandPerimeter(vector<vector<int>>& grid) {
        const int rowCount = static_cast<int>(grid.size());
        const int columnCount = static_cast<int>(grid[0].size());
        int perimeter = 0;

        for (int row = 0; row < rowCount; ++row) {
            for (int column = 0; column < columnCount; ++column) {
                if (grid[row][column] == 0) {
                    continue;
                }
                perimeter += 4;
                if (row > 0 && grid[row - 1][column] == 1) {
                    perimeter -= 2;
                }
                if (column > 0 && grid[row][column - 1] == 1) {
                    perimeter -= 2;
                }
            }
        }
        return perimeter;
    }
};