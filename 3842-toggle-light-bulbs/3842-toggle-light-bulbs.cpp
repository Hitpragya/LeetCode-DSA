class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        bitset<101> isOn;
        for (int bulbNumber : bulbs) {
            isOn.flip(bulbNumber);
        }
        vector<int> litBulbs;
        for (int bulbNumber = 1; bulbNumber <= 100; ++bulbNumber) {
            if (isOn[bulbNumber]) {
                litBulbs.push_back(bulbNumber);
            }
        }
        return litBulbs;
    }
};