class Solution {
public:
    vector<int> beautifulArray(int n) {
        vector<vector<int>> beautifulArrays(n + 1);
        return buildBeautifulArray(n, beautifulArrays);
    }

private:
    vector<int> buildBeautifulArray(
        int size,
        vector<vector<int>>& beautifulArrays
    ) {
        if (!beautifulArrays[size].empty()) {
            return beautifulArrays[size];
        }

        if (size == 1) {
            return beautifulArrays[size] = {1};
        }

        int oddCount = (size + 1) / 2;
        int evenCount = size / 2;

        vector<int> oddValues = buildBeautifulArray(oddCount, beautifulArrays);
        vector<int> evenValues = buildBeautifulArray(evenCount, beautifulArrays);

        vector<int> result;
        result.reserve(size);

        for (int value : oddValues) {
            result.push_back(2 * value - 1);
        }

        for (int value : evenValues) {
            result.push_back(2 * value);
        }

        return beautifulArrays[size] = result;
    }
};