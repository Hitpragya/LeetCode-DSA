class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        first = s1;
        second = s2;
        firstLength = s1.size();
        secondLength = s2.size();
        memo.clear();
        return solve(0, 0, 0);
    }

private:
    static constexpr int DIFF_OFFSET = 15000;
    static constexpr int DIFF_RANGE = 30000;

    string first, second;
    int firstLength, secondLength;
    unordered_map<int, bool> memo;

    bool solve(int firstIndex, int secondIndex, int diff) {
        if (firstIndex == firstLength && secondIndex == secondLength) {
            return diff == 0;
        }

        int key = (firstIndex * 41 + secondIndex) * DIFF_RANGE + diff + DIFF_OFFSET;
        auto cached = memo.find(key);
        if (cached != memo.end()) {
            return cached->second;
        }

        bool result = false;

        if (firstIndex < firstLength && isdigit(first[firstIndex])) {
            int number = 0;
            for (int next = firstIndex; next < firstLength && next < firstIndex + 3 && isdigit(first[next]); ++next) {
                number = number * 10 + (first[next] - '0');
                if (solve(next + 1, secondIndex, diff + number)) {
                    result = true;
                    break;
                }
            }
        } else if (secondIndex < secondLength && isdigit(second[secondIndex])) {
            int number = 0;
            for (int next = secondIndex; next < secondLength && next < secondIndex + 3 && isdigit(second[next]); ++next) {
                number = number * 10 + (second[next] - '0');
                if (solve(firstIndex, next + 1, diff - number)) {
                    result = true;
                    break;
                }
            }
        } else if (diff > 0) {
            if (secondIndex < secondLength) {
                result = solve(firstIndex, secondIndex + 1, diff - 1);
            }
        } else if (diff < 0) {
            if (firstIndex < firstLength) {
                result = solve(firstIndex + 1, secondIndex, diff + 1);
            }
        } else if (firstIndex < firstLength && secondIndex < secondLength &&
                   first[firstIndex] == second[secondIndex]) {
            result = solve(firstIndex + 1, secondIndex + 1, 0);
        }

        memo[key] = result;
        return result;
    }
};