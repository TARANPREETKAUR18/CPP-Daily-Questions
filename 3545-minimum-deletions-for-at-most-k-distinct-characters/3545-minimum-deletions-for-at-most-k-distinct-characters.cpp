class Solution {
public:
    int minDeletion(string s, int k) {
        int n = s.size();
        vector<int> freq(26, 0);
        for (char ch : s) freq[ch - 'a']++;
        vector<int> bucket(n + 1, 0);   // bucket[f] = how many letters have frequency f
        int d = 0;
        for (int x : freq)
            if (x > 0) { bucket[x]++; d++; }
        int remove = max(0, d - k), ans = 0;
        for (int f = 1; f <= n && remove > 0; f++) {
            int take = min(bucket[f], remove);
            ans += take * f;
            remove -= take;
        }
        return ans;
    }
};