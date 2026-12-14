class Solution {
private:
    void dfs1(int u, const vector<vector<int>>& adj, vector<int>& vis, vector<int>& order) {
        vis[u] = 1;
        for (int v : adj[u]) {
            if (!vis[v]) {
                dfs1(v, adj, vis, order);
            }
        }
        order.push_back(u);
    }

    void dfs2(int u, const vector<vector<int>>& rev, vector<int>& vis, int cid, vector<int>& compId, int& sz) {
        vis[u] = 1;
        compId[u] = cid;
        sz++;
        for (int v : rev[u]) {
            if (!vis[v]) {
                dfs2(v, rev, vis, cid, compId, sz);
            }
        }
    }

public:
    int reachableRooms(int n, vector<vector<int>>& gates) {
        vector<vector<int>> adj(n + 1), rev(n + 1);
        for (const auto& g : gates) {
            int u = g[0], v = g[1];
            adj[u].push_back(v);
            rev[v].push_back(u);
        }

        vector<int> vis(n + 1, 0), order;
        order.reserve(n);
        for (int i = 1; i <= n; i++) {
            if (!vis[i]) {
                dfs1(i, adj, vis, order);
            }
        }

        fill(vis.begin(), vis.end(), 0);
        vector<int> compId(n + 1, -1);
        vector<int> sizes;

        for (int i = static_cast<int>(order.size()) - 1; i >= 0; i--) {
            int u = order[i];
            if (!vis[u]) {
                int cid = static_cast<int>(sizes.size());
                int sz = 0;
                dfs2(u, rev, vis, cid, compId, sz);
                sizes.push_back(sz);
            }
        }

        int numSccs = static_cast<int>(sizes.size());
        vector<int> outDeg(numSccs, 0);
        for (const auto& g : gates) {
            int c1 = compId[g[0]];
            int c2 = compId[g[1]];
            if (c1 != c2) {
                outDeg[c1]++;
            }
        }

        int sinkCount = 0;
        int sinkSize = 0;
        for (int c = 0; c < numSccs; c++) {
            if (outDeg[c] == 0) {
                sinkCount++;
                sinkSize = sizes[c];
            }
        }

        return (sinkCount == 1) ? sinkSize : 0;
    }
};
