class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        unordered_map<string,int> counts;
        for (string s : arr) {
            if (!counts.contains(s)) counts[s] = 0;
            counts[s]++;
        }

        for (string s : arr) {
            if (counts[s] == 1) {
                k--;
                if (k == 0) return s;
            }
        }
        return "";
    }
};
