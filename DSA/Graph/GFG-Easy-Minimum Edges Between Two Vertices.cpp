class Solution {
  public:
    int minEdges(vector<vector<int>>& adj, int u, int v) {
        int n = adj.size();
        queue<int> q;
        vector<bool> visited(n, false);
        vector<int> dist(n, -1);

        q.push(u);
        visited[u] = true;
        dist[u] = 0;

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            if (node == v)
                return dist[node];

            for (int neighbor : adj[node]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    dist[neighbor] = dist[node] + 1;
                    q.push(neighbor);
                }
            }
        }

        return -1;
    }
};
