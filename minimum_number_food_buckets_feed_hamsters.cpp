class Solution {
public:
    vector<vector<int>> cache;
    int place(string& hamsters, int index, bool satisfied) {
        if (index == hamsters.size()) return 0;
        if (cache[index][satisfied] != -1) return cache[index][satisfied];
        int res = INT_MAX / 2;
        if (hamsters[index] == 'H') {
            if (satisfied) {
                res = place(hamsters, index + 1, false);
            }
            if (index + 1 < hamsters.size() && hamsters[index + 1] == '.') {
                res = min(res, 1 + place(hamsters, index + 2, true));
            }
        } else {
            res = min(place(hamsters, index + 1, false), 1 + place(hamsters, index + 1, true)); 
        }
        cache[index][satisfied] = res;
        return res;
    }

    int minimumBuckets(string hamsters) {
        cache.resize(hamsters.size(), vector<int>(2, -1));
        int res = place(hamsters, 0, false);
        if (res == INT_MAX / 2) return -1;
        return res;
    }
};
