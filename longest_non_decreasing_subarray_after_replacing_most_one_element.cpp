class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        vector<int> seg(n, 1);
        for (int i = 1; i < n; i++) {
            if (nums[i] >= nums[i-1]) seg[i] = seg[i-1] + 1;
        }

        int res = 1;

        for (int i = 0; i < n; i++) {
            int j = i - seg[i];
            if (j >= 0) {
                j -= 1;
                if (j >= 0 && nums[j] <= nums[j + 2]) {
                    j -= seg[j];
                }
            }
            res = max(res, i - j);
        }

        for (int i = 0; i < n; i++) {
            int j = i - seg[i];
            if (j >= 0) {
                if (seg[i] == 1 || nums[j] <= nums[j+2]) {
                    j -= seg[j];
                }
            }
            res = max(res, i - j);
        }

        return res;
        
    }
};
