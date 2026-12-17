
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        vector<int> left(n, 2), right(n, 2);

        left[0] = 1;
        right[n - 1] = 1;

        // Calculate left DP
        for (int i = 2; i < n; i++) {
            if (nums[i] - nums[i - 1] ==
                nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            }
        }

        // Calculate right DP
        for (int i = n - 3; i >= 0; i--) {
            if (nums[i + 1] - nums[i] ==
                nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = max(left[n - 2], right[1]) + 1;

        // Try replacing every middle element
        for (int i = 1; i < n - 1; i++) {

            int l = left[i - 1];
            int r = right[i + 1];

            // Extend only one side
            ans = max(ans, max(l, r) + 1);

            // Try connecting both sides
            int sum = nums[i - 1] + nums[i + 1];

            if (sum % 2 == 0) {

                int d = (nums[i + 1] - nums[i - 1]) / 2;

                int a = 1;
                int b = 1;

                if (i > 1 &&
                    nums[i - 1] - nums[i - 2] == d) {
                    a = l;
                }

                if (i + 2 < n &&
                    nums[i + 2] - nums[i + 1] == d) {
                    b = r;
                }

                ans = max(ans, a + b + 1);
            }
        }

        return ans;
    }
};
