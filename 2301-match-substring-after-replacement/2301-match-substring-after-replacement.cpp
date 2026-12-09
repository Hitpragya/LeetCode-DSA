class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        vector<vector<bool>> canReplace(128, vector<bool>(128, false));

        for (int character = 0; character < 128; character++) {
            canReplace[character][character] = true;
        }

        for (const vector<char>& mapping : mappings) {
            canReplace[mapping[0]][mapping[1]] = true;
        }

        int textLength = s.size();
        int patternLength = sub.size();

        for (int start = 0; start + patternLength <= textLength; start++) {
            bool isMatch = true;

            for (int index = 0; index < patternLength; index++) {
                if (!canReplace[sub[index]][s[start + index]]) {
                    isMatch = false;
                    break;
                }
            }

            if (isMatch) {
                return true;
            }
        }

        return false;
    }
};