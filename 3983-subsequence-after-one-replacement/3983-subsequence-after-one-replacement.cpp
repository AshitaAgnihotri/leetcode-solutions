class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int m = s.size(), n = t.size();
        int i0 = 0;
        int i1 = 0;
        for (int j = 0; j < n && i1 < m; j++) {
            if (s[i1] == t[j]) {
                i1++;
            }
            i1 = max(i1, i0 + 1);
            if (i0 < m && s[i0] == t[j]) {
                i0++;
            }
        }
        return i1 == m;
    }
};