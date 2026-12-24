class Solution {
public:
    int bulbSwitch(int n) {
        long long root = static_cast<long long>(sqrt(static_cast<double>(n)));
        while (root * root > n) {
            --root;
        }
        while ((root + 1) * (root + 1) <= n) {
            ++root;
        }
        return static_cast<int>(root);
    }
};