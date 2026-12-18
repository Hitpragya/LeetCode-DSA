class Solution {
public:
    vector<string> restoreIpAddresses(string s) {
        vector<string> result;
        vector<string> parts;
        backtrack(s, 0, parts, result);
        return result;
    }

private:
    void backtrack(const string& s, int index, vector<string>& parts, vector<string>& result) {
        if (parts.size() == 4) {
            if (index == s.size()) {
                result.push_back(parts[0] + "." + parts[1] + "." + parts[2] + "." + parts[3]);
            }
            return;
        }

        int remainingDigits = s.size() - index;
        int remainingParts = 4 - parts.size();

        if (remainingDigits < remainingParts || remainingDigits > 3 * remainingParts) {
            return;
        }

        int value = 0;

        for (int length = 1; length <= 3 && index + length <= s.size(); ++length) {
            if (length > 1 && s[index] == '0') {
                break;
            }

            value = value * 10 + (s[index + length - 1] - '0');

            if (value > 255) {
                break;
            }

            parts.push_back(s.substr(index, length));
            backtrack(s, index + length, parts, result);
            parts.pop_back();
        }
    }
};