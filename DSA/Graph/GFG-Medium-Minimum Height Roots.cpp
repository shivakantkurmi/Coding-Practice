class Solution {
public:
    vector<int> minHeightRoot(vector<vector<int>>& adj) {

        int n = adj.size();

        // Edge case
        if (n <= 2) {
            vector<int> ans;
            for (int i = 0; i < n; i++) {
                ans.push_back(i);
            }
            return ans;
        }

        // Calculate degree of every node
        vector<int> degree(n);

        queue<int> q;

        for (int i = 0; i < n; i++) {

            degree[i] = adj[i].size();

            // Leaf nodes
            if (degree[i] == 1) {
                q.push(i);
            }
        }

        // Remove leaf nodes level by level
        while (n > 2) {

            int size = q.size();

            n -= size;

            for (int i = 0; i < size; i++) {

                int node = q.front();
                q.pop();

                for (int neighbor : adj[node]) {

                    degree[neighbor]--;

                    if (degree[neighbor] == 1) {
                        q.push(neighbor);
                    }
                }
            }
        }

        // Remaining nodes are minimum height roots
        vector<int> ans;

        while (!q.empty()) {
            ans.push_back(q.front());
            q.pop();
        }

        return ans;
    }
};
