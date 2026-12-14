class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        vector<vector<int>> hCount(m, vector<int>(n, 0));
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                hCount[i][j] = grid[i][j];
            }
        }

        for (int i = m-1; i >= 0; i--) {
            for (int j = n-2; j >= 0; j--) {
                if (grid[i][j] != 0)
                    hCount[i][j] += hCount[i][j+1];
            }
        }


        vector<vector<int>> dpD(m, vector<int>(n, 0));
        for (int i = 0; i < m; i++) {
            dpD[i][n-1] = grid[i][n-1];
        }

        for (int j = 0; j < n; j++) {
            dpD[m-1][j] = grid[m-1][j];
        }

        vector<vector<int>> dpU(m, vector<int>(n, 0));
        for (int i = 0; i < m; i++) {
            dpU[i][n-1] = grid[i][n-1];
        }

        for (int j = 0; j < n; j++) {
            dpU[0][j] = grid[0][j];
        }


        // DP Down
        for (int i = m-2; i >= 0; i--) {
            for (int j = n-2; j >= 0; j--) {
                dpD[i][j] = min((hCount[i][j] + 1) / 2, dpD[i+1][j+1] + 1);
            }
        }

        for (int i = 1; i < m; i++) {
            for (int j = n-2; j >= 0; j--) {
                dpU[i][j] = min((hCount[i][j] + 1) / 2, dpU[i-1][j+1] + 1);
            }
        }
        int res = 0;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                res += dpD[i][j] - grid[i][j];
                res += dpU[i][j] - grid[i][j];
            }
        }
        return res;
    }
};
