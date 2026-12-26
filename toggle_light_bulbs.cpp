class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        vector<int> res(100, 0);

        for (int bulb : bulbs) {
            res[bulb-1] = (1 - res[bulb-1]);
        }
        vector<int> ret;
        for (int i = 1; i <= 100; i++) {
            if (res[i-1] == 1) ret.push_back(i);
        }
        return ret;
    }
};
