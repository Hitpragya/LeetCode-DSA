class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        size_t position = 0;
        for (const string& word : words) {
            if (position + word.size() > s.size()) {
                return false;
            }
            if (s.compare(position, word.size(), word) != 0) {
                return false;
            }
            position += word.size();
            if (position == s.size()) {
                return true;
            }
        }
        return false;
    }
};