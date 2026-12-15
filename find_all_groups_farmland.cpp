class Solution {
public:
    int m, n;
    vector<int> br(vector<vector<int>>& land, int i, int j) {
        land[i][j] = 0;
        vector<int> res = {i,j};
        if (i+1 < m && land[i+1][j]) {
            vector<int> subres = br(land, i+1, j);
            res[0] = max(subres[0], res[0]);
            res[1] = max(subres[1], res[1]);
        }
        if (j+1 < n && land[i][j+1]) {
            vector<int> subres = br(land, i, j+1);
            res[0] = max(subres[0], res[0]);
            res[1] = max(subres[1], res[1]);
        }
        return res;
    }

    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        vector<vector<int>> res;

        m = land.size();
        n = land[0].size();

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (land[i][j]) {
                    vector<int> end = br(land, i, j);
                    res.push_back({i, j, end[0], end[1]});
                }
            }
        }
        return res;
    }
};
