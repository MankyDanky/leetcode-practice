class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        unordered_map<char,unordered_set<char>> mappingsSet;

        for (vector<char>& v : mappings) {
            if (!mappingsSet.contains(v[0])) mappingsSet[v[0]] = unordered_set<char>();

            mappingsSet[v[0]].insert(v[1]);
        }

        for (int i = 0; i < s.size() - sub.size() + 1; i++) {
            bool canMake = true;
            for (int j = 0; j < sub.size(); j++) {
                if (sub[j] == s[i+j] || (mappingsSet.contains(sub[j]) && mappingsSet[sub[j]].contains(s[i+j]))) continue;
                canMake = false;
            }
            if (canMake) return true;
        }
        return false;
    }
};
