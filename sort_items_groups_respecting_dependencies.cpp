class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int g = m;

        for (int i = 0; i < n; i++) {
            if (group[i] == -1) group[i] = g++;
        }

        vector<vector<int>> sortedGroups(g);

        vector<vector<int>> afterItems(n);
        vector<int> itemInDegree(n, 0);
        vector<vector<int>> afterGroups(g);
        vector<int> groupInDegree(g, 0);

        for (int i = 0; i < n; i++) {
            sortedGroups[group[i]].push_back(i);
            for (int j : beforeItems[i]) {
                if (group[j] == group[i]) {
                    afterItems[j].push_back(i);
                    itemInDegree[i]++;
                } else {
                    afterGroups[group[j]].push_back(group[i]);
                    groupInDegree[group[i]]++;
                }
            }
        }

        for (int i = 0; i < g; i++) {
            vector<int> res;

            deque<int> q;

            for (int item : sortedGroups[i]) {
                if (itemInDegree[item] == 0) {
                    q.push_back(item);
                }
            }

            while (!q.empty()) {
                int node = q.front();
                q.pop_front();

                res.push_back(node);

                for (int dest : afterItems[node]) {
                    itemInDegree[dest]--;
                    if (itemInDegree[dest] == 0) q.push_back(dest);
                }
            }

            if (res.size() != sortedGroups[i].size()) return {};
            sortedGroups[i] = res;
        }

        deque<int> q;
        vector<int> res;

        for (int i = 0; i < g; i++) {
            if (groupInDegree[i] == 0) {
                q.push_back(i);
            }
        }

        while (!q.empty()) {
            int node = q.front();
            q.pop_front();

            for (int item : sortedGroups[node]) {
                res.push_back(item);
            }

            for (int dest : afterGroups[node]) {
                groupInDegree[dest]--;
                if (groupInDegree[dest] == 0) q.push_back(dest);
            }
        }
        if (res.size() != n) return {};
        return res;
    }
};
