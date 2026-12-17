class Solution {
public:
    string decodeString(string s) {
        int index = 0;
        return decode(s, index);
    }

private:
    string decode(const string& s, int& index) {
        string result;
        int repeatCount = 0;

        while (index < s.size()) {
            char current = s[index];

            if (isdigit(current)) {
                repeatCount = repeatCount * 10 + (current - '0');
                index++;
            } else if (current == '[') {
                index++;
                string inner = decode(s, index);
                for (int i = 0; i < repeatCount; i++) {
                    result += inner;
                }
                repeatCount = 0;
                index++;
            } else if (current == ']') {
                break;
            } else {
                result += current;
                index++;
            }
        }
        return result;
    }
};