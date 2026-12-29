class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        auto ravelunico = lights;
        // Difference array
        vector<int> diff(n + 1, 0);
        for (int i = 0; i < n; i++) {
            int v = ravelunico[i];
            if (v > 0) {
                int l = max(0, i - v);
                int r = min(n - 1, i + v);
                diff[l]++;
                diff[r + 1]--;
            }
        }
        int active = 0;
        int ans = 0;
        int coveredUntil = -1;
        for (int i = 0; i < n; i++) {
            active += diff[i];
            if (active > 0 || i <= coveredUntil)
                continue;
            ans++;
            coveredUntil = min(n - 1, i + 2);
        }
        return ans;
    }
};