class Solution {
public:
    int secondHighest(string s) {
        int largest = -1;
        int secondLargest = -1;

        for (char c : s) {
            if ('0' <= c && c <= '9') {
                int d = c - '0';
                if (largest == -1) {
                    largest = d;
                } else {
                    if (d == largest) continue;
                    int l = largest;
                    largest = max(largest, d);
                    secondLargest = max(min(l, d), secondLargest);
                }
            }
        }
        return secondLargest;
    }
};
