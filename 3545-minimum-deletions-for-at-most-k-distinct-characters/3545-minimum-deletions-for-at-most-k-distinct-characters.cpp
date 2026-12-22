
class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int> freq(26, 0);

        for (char ch : s) {
            freq[ch - 'a']++;
        }

        vector<int> v;

        for (int x : freq) {
            if (x > 0) {
                v.push_back(x);
            }
        }

        sort(v.begin(), v.end());

        int ans = 0;
        int remove = v.size() - k;

        for (int i = 0; i < remove; i++) {
            ans += v[i];
        }

        return ans;
    }
};
