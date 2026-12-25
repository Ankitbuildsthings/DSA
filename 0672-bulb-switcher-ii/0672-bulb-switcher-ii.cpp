
class Solution {
public:
    int flipLights(int n, int presses) {
        set<string> st;

        int m = min(n, 4);

        for (int mask = 0; mask < 16; mask++) {

            int cnt = __builtin_popcount(mask);

            if (cnt > presses || (presses - cnt) % 2 != 0)
                continue;

            string s = "";

            for (int i = 1; i <= m; i++) {

                int flip = 0;

                flip ^= (mask & 1);
                flip ^= ((mask & 2) && i % 2 == 0);
                flip ^= ((mask & 4) && i % 2 == 1);
                flip ^= ((mask & 8) && (i - 1) % 3 == 0);

                int on = 1 ^ flip;

                s += (on ? '1' : '0');
            }

            st.insert(s);
        }

        return st.size();
    }
};
