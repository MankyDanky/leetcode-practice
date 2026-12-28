class Solution {
public:
    int minBlock(int b) {
        if (b % 3 == 0) return b / 3;
        return b / 3 + 1;
    }

    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diffs(n+1, 0);

        for (int i = 0; i < n; i++) {
            int v = lights[i];
            if (v == 0) continue;
            int l = max(0, i - v);
            int r = min(n-1, i + v);

            diffs[l] += 1;
            diffs[r+1] -= 1;
        }
        for (int i = 1; i < n; i++) {
            diffs[i] += diffs[i-1];
        }
        vector<int> blocks;

        int i = 0;
        while (i < n) {
            if (diffs[i] != 0) {
                i += 1;
                continue;
            }
            int j = i;
            while (j < n && diffs[j] == 0) {
                j += 1;
            }
            blocks.push_back(j - i);
            i = j;
        }
        int res = 0;
        for (int b : blocks) {
            res += minBlock(b);
        }
        return res;
    }
};
