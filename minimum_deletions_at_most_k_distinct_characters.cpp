class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int> counts(26, 0);
        int distinct = 0;
        for (char c : s ) {
            counts[c-'a']++;
            if (counts[c-'a'] == 1) distinct++;
        }

        sort(s.begin(), s.end(), [&](const char& a, const char& b) {
            return counts[a-'a'] < counts[b-'a'];
        });

        int res = 0;
        int i = 0;
        while (distinct > k) {
            if (counts[s[i] - 'a'] == 0) {
                i+=1;
                continue;
            }
            distinct -= 1;
            res += counts[s[i] - 'a'];
            counts[s[i]-'a'] = 0;
            i += 1;

        }
        return res;
    }
};
