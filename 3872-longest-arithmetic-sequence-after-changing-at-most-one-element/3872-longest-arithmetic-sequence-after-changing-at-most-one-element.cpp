class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        vector<int> left(n, 2), right(n, 2);
        left[0] = 1;
        right[n - 1] = 1;
        for (int i = 2; i < n; i++) {
            if (nums[i] - nums[i - 1] ==
                nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            }
        }
        for (int i = n - 3; i >= 0; i--) {
            if (nums[i + 1] - nums[i] ==
                nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }
        int ans = 2;
        ans = max(ans, right[1] + 1);
        ans = max(ans, left[n - 2] + 1);
        for (int i = 1; i < n - 1; i++) {
            int l = i - 1;
            int r = i + 1;
            ans = max(ans, left[l] + 1);
            ans = max(ans, right[r] + 1);
            int diff = nums[r] - nums[l];
            if (diff % 2 == 0) {
                diff /= 2;
                int len = 3;
                if (l > 0 &&
                    nums[l] - nums[l - 1] == diff) {
                    len += left[l] - 1;
                }
                if (r < n - 1 &&
                    nums[r + 1] - nums[r] == diff) {
                    len += right[r] - 1;
                }
                ans = max(ans, len);
            }
        }
        return ans;
    }
};
