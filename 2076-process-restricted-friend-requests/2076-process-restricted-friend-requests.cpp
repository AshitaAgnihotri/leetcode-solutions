class Solution {
public:
    vector<int> parent, rankv;

    int find(int x) {
        if (parent[x] == x)
            return x;
        return parent[x] = find(parent[x]);
    }

    void unite(int x, int y) {
        x = find(x);
        y = find(y);

        if (x == y) return;

        if (rankv[x] < rankv[y]) {
            parent[x] = y;
        }
        else if (rankv[x] > rankv[y]) {
            parent[y] = x;
        }
        else {
            parent[y] = x;
            rankv[x]++;
        }
    }

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        parent.resize(n);
        rankv.assign(n, 0);

        for (int i = 0; i < n; i++)
            parent[i] = i;

        vector<bool> ans;

        for (auto &req : requests) {
            int u = find(req[0]);
            int v = find(req[1]);

            bool valid = true;

            if (u != v) {
                for (auto &r : restrictions) {
                    int x = find(r[0]);
                    int y = find(r[1]);

                    if ((u == x && v == y) || (u == y && v == x)) {
                        valid = false;
                        break;
                    }
                }
            }
            ans.push_back(valid);
            if (valid)
                unite(u, v);
        }

        return ans;
    }
};