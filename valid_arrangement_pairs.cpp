class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int,vector<int>> to;

        unordered_map<int,vector<int>> from;

        for (vector<int>& p : pairs) {
            int a = p[0];
            int b = p[1];

            if (!to.contains(a)) to[a] = {};

            if (!from.contains(b)) from[b] = {};

            to[a].push_back(b);
            from[b].push_back(a);
        }

        int start = -1;

        for (pair<const int, vector<int>>& p : to) {
            if (!from.contains(p.first) || to[p.first].size() > from[p.first].size()) {
                start = p.first;
                break;
            }
        }

        if (start == -1) start = (*to.begin()).first;
        

        stack<int> s;
        s.push(start);
        vector<int> res;

        while (!s.empty()) {
            if (to[s.top()].size() > 0) {
                int dest = to[s.top()].back();

                to[s.top()].pop_back();

                s.push(dest);
            } else {
                res.push_back(s.top());
                s.pop();
            }
        }

        vector<vector<int>> trueRes;

        for (int i = 0; i < res.size() - 1; i++) {
            trueRes.push_back({res[i+1], res[i]});
        }
        reverse(trueRes.begin(), trueRes.end());
        return trueRes;
    }
};
