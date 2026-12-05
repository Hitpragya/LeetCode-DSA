class Solution {
public:
    string resultingString(string s) {
        string result;

        for (char current : s) {
            if (!result.empty() && isAdjacent(result.back(), current)) {
                result.pop_back();
            } else {
                result.push_back(current);
            }
        }

        return result;
    }

private:
    bool isAdjacent(char left, char right) {
        int difference = (left - right + 26) % 26;
        return difference == 1 || difference == 25;
    }
};