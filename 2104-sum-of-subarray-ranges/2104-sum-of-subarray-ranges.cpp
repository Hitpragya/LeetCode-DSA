class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        vector<int> negatedNums(nums.size());
        for (size_t i = 0; i < nums.size(); ++i) {
            negatedNums[i] = -nums[i];
        }
        return sumOfMaximums(nums) + sumOfMaximums(negatedNums);
    }

private:
    long long sumOfMaximums(const vector<int>& values) {
        const int size = values.size();
        stack<int> indexStack;
        long long total = 0;

        for (int i = 0; i <= size; ++i) {
            while (!indexStack.empty() && (i == size || values[indexStack.top()] <= values[i])) {
                int middle = indexStack.top();
                indexStack.pop();
                int leftBound = indexStack.empty() ? -1 : indexStack.top();
                long long leftCount = middle - leftBound;
                long long rightCount = i - middle;
                total += static_cast<long long>(values[middle]) * leftCount * rightCount;
            }
            if (i < size) {
                indexStack.push(i);
            }
        }
        return total;
    }
};