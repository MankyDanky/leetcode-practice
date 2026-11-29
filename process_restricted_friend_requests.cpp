class DSU {
    int n;
    vector<int> par;
    vector<int> rank;

public:
    DSU(int n) {
        par.resize(n);
        iota(par.begin(), par.end(), 0);

        rank.resize(n, 1);
    }

    int find(int i) {
        int p = i;
        while (par[p] != p) {
            par[p] = par[par[p]];
            p = par[p];
        }
        return p;
    }

    void join(int i, int j) {
        int par1 = find(i);
        int par2 = find(j);

        if (rank[par1] < rank[par2]) {
            swap(par1, par2);
        }

        rank[par1] += rank[par2];
        par[par2] = par1;

    }
};

class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        DSU dsu(n);

        vector<vector<int>> restricts(n);

        for (vector<int> restriction : restrictions) {
            restricts[restriction[0]].push_back(restriction[1]);
            restricts[restriction[1]].push_back(restriction[0]);
        }

        vector<bool> res;

        for (vector<int>& request : requests) {
            int i = request[0];
            int j = request[1];
            int x = dsu.find(i);
            int y = dsu.find(j);

            bool can = true;
            if (x == y) {
                res.push_back(true);
                continue;
            }

            for (vector<int> restriction : restrictions) {
                int u = dsu.find(restriction[0]);
                int v = dsu.find(restriction[1]);
                if (x == u && y == v || x == v && y == u) {
                    can = false;
                    break;
                }
            }
            if (!can) {
                res.push_back(false);
                continue;
            }

            res.push_back(true);
            dsu.join(i,j);
        }
        return res;
    }
};
