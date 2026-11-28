class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        vector<int> freq(items.size() + 1);

        for (vector<int>& item : items) {
            freq[item[0]]++;
        }

        vector<int> divides(items.size() + 1);
        for (int i = 1; i <= items.size(); i++) {
            for (int j = i; j <= items.size(); j+=i) {
                divides[i] += freq[j];
            }
        }

        sort(items.begin(), items.end(), [](vector<int>& a, vector<int>& b) {
            return a[1] < b[1];
        });
        int res = 0;
        int c = items[0][1];
        for (vector<int>& item : items) {
            if (item[1]/2 >= c) break;
            int f = min(budget/item[1], divides[item[0]] - 1);
            budget -= f * item[1];
            res += 2*f;
        }

        res += budget/c;
        return res;
    }
};
