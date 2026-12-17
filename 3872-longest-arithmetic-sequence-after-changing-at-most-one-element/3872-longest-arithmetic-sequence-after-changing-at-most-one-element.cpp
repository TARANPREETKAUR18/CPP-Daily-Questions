class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size(), ans = 0, clean = 0, before = 0, fresh = 0, old = 0;
        double pp = NAN, p = NAN;  // two previous difs
        for (int i = 1; i < n; i++) {
            double d = nums[i] - nums[i - 1];
            old = max(
                d == p ? old + 1 : 0,  // replacement stays where it was
                2 * d == pp + p ? fresh + 1 : 0  // pp and p were averaged, d continues them
            );
            fresh = 2 + (2 * pp == p + d ? before : 0);  // p and d are averaged now
            before = exchange(clean, d == p ? clean + 1 : 1);
            ans = max({ans, clean + 1, fresh, old});  // clean + 1: a free difference next to a plain run
            pp = exchange(p, d);
        }
        return min(ans, n - 1) + 1;
    }
};