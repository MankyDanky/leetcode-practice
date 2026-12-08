class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        vector<long long> prefixSum(n + 1);
        prefixSum[0] = 0;
        for (int i = 0; i < n; i++) {
            prefixSum[i+1] = prefixSum[i] + nums[i];
        }

        long long res = INT_MAX;
        int resI = -1;
        for (int i = 0; i < n; i++) {
            long long s1 = prefixSum[i+1];
            long long s2 = prefixSum[n] - prefixSum[i+1];
            s1 /= i + 1;
            if (i != n-1)
                s2 /= n - i - 1;
            
            if (abs(s1 - s2) < res) {
                res = abs(s1 - s2);
                resI = i;
            }
        }
        return resI;
    }
};
