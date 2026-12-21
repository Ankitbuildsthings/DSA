
class Solution {
public:
    int n, m;
    string a, b;

    set<tuple<int, int, int>> visited;

    bool dfs(int i, int j, int diff) {

        if (i == n && j == m) {
            return diff == 0;
        }

        if (visited.count({i, j, diff})) {
            return false;
        }

        visited.insert({i, j, diff});

        if (i < n && isdigit(a[i])) {
            int num = 0;

            for (int k = i; k < n && k < i + 3; k++) {
                if (!isdigit(a[k])) break;

                num = num * 10 + (a[k] - '0');

                if (dfs(k + 1, j, diff + num))
                    return true;
            }
        }

        if (j < m && isdigit(b[j])) {
            int num = 0;

            for (int k = j; k < m && k < j + 3; k++) {
                if (!isdigit(b[k])) break;

                num = num * 10 + (b[k] - '0');

                if (dfs(i, k + 1, diff - num))
                    return true;
            }
        }

        if (diff > 0 && j < m && isalpha(b[j])) {
            if (dfs(i, j + 1, diff - 1))
                return true;
        }

        else if (diff < 0 && i < n && isalpha(a[i])) {
            if (dfs(i + 1, j, diff + 1))
                return true;
        }

        else if (diff == 0 && i < n && j < m &&
                 isalpha(a[i]) && isalpha(b[j])) {

            if (a[i] == b[j]) {
                if (dfs(i + 1, j + 1, 0))
                    return true;
            }
        }

        return false;
    }

    bool possiblyEquals(string s1, string s2) {
        a = s1;
        b = s2;

        n = a.size();
        m = b.size();

        visited.clear();

        return dfs(0, 0, 0);
    }
};
