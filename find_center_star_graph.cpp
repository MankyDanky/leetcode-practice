class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        unordered_set<int> seen;

        for (vector<int>& edge : edges) {
            if (seen.contains(edge[0])) return edge[0];
            if (seen.contains(edge[1])) return edge[1];

            seen.insert(edge[0]);
            seen.insert(edge[1]);
        }

        return 0;

    }
};