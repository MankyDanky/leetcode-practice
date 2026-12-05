class Solution {
public:
    string resultingString(string s) {
        vector<int> letters;

        for (char c : s) {
            int prev = letters.size() > 0 ? (letters.back() - 'a') : -1;
            int curr = (c - 'a');
            if (prev == (curr + 1) % 26 || prev == (curr + 25) % 26) {
                letters.pop_back();
            } else {
                letters.push_back(c);
            }
        }

        string res = "";
        for (char c : letters) {
            res += c;
        }
        return res;
    }
};
