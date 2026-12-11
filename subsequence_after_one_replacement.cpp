class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        const auto n = s.size();
        std::string::size_type exact = 0;
        std::string::size_type one = 0;

        for (char c : t) {
            if (one == n) {
                return true;
            }

            if (s[one] == c) {
                ++one;
            }

            // Use the previous exact match length to spend the replacement.
            one = std::max(one, exact + 1);

            if (s[exact] == c) {
                ++exact;
            }
        }

        return one == n;
    }
};
