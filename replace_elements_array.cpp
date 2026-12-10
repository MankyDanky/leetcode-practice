class DSU {
public:
    vector<int> rank;
    vector<int> par;
    vector<int> val;


    DSU(vector<int> nums) {
        val = nums;
        rank.resize(nums.size(), 1);
        par.resize(nums.size());
        iota(par.begin(), par.end(), 0);
    }

    int find(int node) {
        int res = node;
        while (par[res] != res) {
            par[res] = par[par[res]];
            res = par[res];
        }
        return res;
    }

    void set(int node, int v) {
        int p = find(node);
        val[p] = v;
    }

    void join(int node1, int node2) {
        int par1 = find(node1);
        int par2 = find(node2);

        if (rank[par1] < rank[par2]) swap(par1, par2);

        rank[par1] += rank[par2];
        par[par2] = par1;
    }
};

class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        int n = nums.size();
        DSU dsu(nums);

        unordered_map<int,int> valToIndex;

        for (int i = 0; i < n; i++) {
            valToIndex[nums[i]] = i;
        }

        for (vector<int>& op : operations) {
            int from = op[0];
            int to = op[1];

            if (!valToIndex.contains(from)) continue;

            if (!valToIndex.contains(to)) {
                dsu.set(valToIndex[from], to);
                int index = valToIndex[from];
                valToIndex.erase(from);
                valToIndex[to] = index;
            } else {
                dsu.join(valToIndex[from], valToIndex[to]);
                dsu.set(valToIndex[to], to);
                valToIndex.erase(from);
            }
        }

        vector<int> res(n);

        for (int i = 0; i < n; i++) {
            int p = dsu.find(i);
            res[i] = dsu.val[p];
        }
        return res;
    }
};
