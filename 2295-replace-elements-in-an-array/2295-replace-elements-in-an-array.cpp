class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> positionOf;
        for (int i = 0; i < nums.size(); i++) {
            positionOf[nums[i]] = i;
        }

        for (auto& operation : operations) {
            int oldValue = operation[0];
            int newValue = operation[1];
            int index = positionOf[oldValue];

            nums[index] = newValue;

            positionOf.erase(oldValue);
            positionOf[newValue] = index;
        }

        return nums;
    }
};