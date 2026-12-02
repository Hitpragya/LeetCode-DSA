class Solution {
public:
    vector<vector<int>> minimumAbsDifference(vector<int>& arr) {
        sort(arr.begin(), arr.end());

        int minimumGap = INT_MAX;
        vector<vector<int>> pairsWithMinimumGap;

        for (int index = 0; index + 1 < arr.size(); ++index) {
            int currentGap = arr[index + 1] - arr[index];

            if (currentGap < minimumGap) {
                minimumGap = currentGap;
                pairsWithMinimumGap.clear();
                pairsWithMinimumGap.push_back({arr[index], arr[index + 1]});
            } else if (currentGap == minimumGap) {
                pairsWithMinimumGap.push_back({arr[index], arr[index + 1]});
            }
        }

        return pairsWithMinimumGap;
    }
};