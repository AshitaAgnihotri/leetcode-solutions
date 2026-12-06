class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> degree;

        // Build graph and calculate degree difference
        for (auto &p : pairs) {
            adj[p[0]].push_back(p[1]);
            degree[p[0]]++;
            degree[p[1]]--;
        }

        // Find starting node
        int start = pairs[0][0];

        for (auto &[node, d] : degree) {
            if (d == 1) {
                start = node;
                break;
            }
        }

        // Iterative Hierholzer's Algorithm
        vector<int> st, path;
        st.push_back(start);

        while (!st.empty()) {
            int node = st.back();

            if (!adj[node].empty()) {
                int next = adj[node].back();
                adj[node].pop_back();
                st.push_back(next);
            } 
            else {
                path.push_back(node);
                st.pop_back();
            }
        }

        reverse(path.begin(), path.end());

        vector<vector<int>> ans;
        for (int i = 0; i + 1 < path.size(); i++) {
            ans.push_back({path[i], path[i + 1]});
        }

        return ans;
    }
};
