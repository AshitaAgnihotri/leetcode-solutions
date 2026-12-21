class Solution {
public:
    int n, m;
    unordered_map<string, bool> dp;
    bool solve(int i, int j, int diff, string &s1, string &s2) {
        if (i == n && j == m)
            return diff == 0;
        string key = to_string(i) + "," + to_string(j) + "," + to_string(diff);
        if (dp.count(key))
            return dp[key];
        bool ans = false;
        if (i < n && isdigit(s1[i])) {
            int num = 0;
            for (int k = i; k < min(n, i + 3) && isdigit(s1[k]); k++) {
                num = num * 10 + (s1[k] - '0');
                if (solve(k + 1, j, diff + num, s1, s2))
                    return dp[key] = true;
            }
        }
        if (j < m && isdigit(s2[j])) {
            int num = 0;
            for (int k = j; k < min(m, j + 3) && isdigit(s2[k]); k++) {
                num = num * 10 + (s2[k] - '0');
                if (solve(i, k + 1, diff - num, s1, s2))
                    return dp[key] = true;
            }
        }
        if (i < n && !isdigit(s1[i]) && diff < 0) {
            if (solve(i + 1, j, diff + 1, s1, s2))
                return dp[key] = true;
        }
        if (j < m && !isdigit(s2[j]) && diff > 0) {
            if (solve(i, j + 1, diff - 1, s1, s2))
                return dp[key] = true;
        }
        if (i < n && j < m && !isdigit(s1[i]) &&
            !isdigit(s2[j]) && diff == 0 && s1[i] == s2[j]) {
            if (solve(i + 1, j + 1, 0, s1, s2))
                return dp[key] = true;
        }
        return dp[key] = false;
    }
    bool possiblyEquals(string s1, string s2) {
        n = s1.size();
        m = s2.size();
        dp.clear();
        return solve(0, 0, 0, s1, s2);
    }
};
