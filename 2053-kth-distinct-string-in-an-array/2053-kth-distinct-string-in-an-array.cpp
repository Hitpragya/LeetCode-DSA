class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        unordered_map<string, int> frequency;
        frequency.reserve(arr.size());

        for (const string& word : arr) {
            ++frequency[word];
        }

        for (const string& word : arr) {
            if (frequency[word] == 1 && --k == 0) {
                return word;
            }
        }

        return "";
    }
};