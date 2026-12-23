class Solution {
public:
    long long appealSum(string s) {
        const int alphabetSize = 26;
        array<int, alphabetSize> lastSeen;
        lastSeen.fill(-1);

        long long appealEndingHere = 0;
        long long totalAppeal = 0;

        for (int index = 0; index < static_cast<int>(s.size()); ++index) {
            const int letter = s[index] - 'a';
            appealEndingHere += index - lastSeen[letter];
            lastSeen[letter] = index;
            totalAppeal += appealEndingHere;
        }

        return totalAppeal;
    }
};