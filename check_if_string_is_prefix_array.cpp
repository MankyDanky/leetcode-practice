class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string curr = "";

        for (string w : words) {
            curr += w;
            if (s == curr) return true;
        }
        return false;
    }
};
