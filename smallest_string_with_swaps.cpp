class DSU {
public:
    vector<int> rank;
    vector<int> par;
    int n;


    DSU(int n) {
        this->n = n;
        rank.resize(n, 1);
        par.resize(n);
        iota(par.begin(), par.end(), 0);
    }

    int find(int node) {
        int res = node;
        while (res != par[res]) {
            par[res] = par[par[res]];
            res = par[res];
        }
        return res;
    }

    void join(int node1, int node2) {
        int par1 = find(node1);
        int par2 = find(node2);

        if (par1 == par2) return;

        if (rank[par2] > rank[par1]) {
            swap(par1, par2);
        }

        rank[par1] += rank[par2];
        par[par2] = par1;
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        vector<int> groups(s.size());
        DSU dsu(s.size());
        vector<vector<int>> groupsSorted(s.size());

        for (vector<int>& p : pairs) {
            dsu.join(p[0], p[1]);
        }

        for (int i = 0; i < s.size(); i++) {
            groups[i] = dsu.find(i);
            groupsSorted[groups[i]].push_back(i);
        }

        for (int i = 0; i < s.size(); i++) {
            if (groupsSorted[i].size() == 0) continue;
            for (int num : groupsSorted[i]) cout<<num<<endl;
            sort(groupsSorted[i].begin(), groupsSorted[i].end(), [&](const int& a, const int& b) {
                return s[a] > s[b];
            });
        }

        string res = "";

        for (int i = 0; i < s.size(); i++) {
            res += s[groupsSorted[groups[i]].back()];
            groupsSorted[groups[i]].pop_back();
        }

        return res;


    }
};
