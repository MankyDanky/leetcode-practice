class Solution {
public:
    long long appealSum(string s) {
        vector<int> last(26, -1);
        long long dp = 0, res = 0;

        for (int i = 0; i < s.size(); i++) {
            int c = s[i] - 'a';
            dp += i - last[c];
            last[c] = i;
            res += dp;
        }

        return res;
    }
};
