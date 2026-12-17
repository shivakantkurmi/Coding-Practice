#include <vector>
#include <queue>
using namespace std;

class Solution {
public:
    bool isTree(int V, vector<vector<int>>& edges) {
        // A tree with V vertices must have exactly V - 1 edges.
        if ((int)edges.size() != V - 1) {
            return false;
        }

        // Single vertex with 0 edges is a valid tree.
        if (V == 1) {
            return true;
        }

        vector<vector<int>> adj(V);
        for (const auto& e : edges) {
            int u = e[0];
            int v = e[1];
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<bool> visited(V, false);
        queue<int> q;

        visited[0] = true;
        q.push(0);
        int visitedCount = 1;

        while (!q.empty()) {
            int curr = q.front();
            q.pop();

            for (int nxt : adj[curr]) {
                if (!visited[nxt]) {
                    visited[nxt] = true;
                    visitedCount++;
                    q.push(nxt);
                }
            }
        }

        // With V - 1 edges, reaching all V vertices means connected and acyclic.
        return visitedCount == V;
    }
};
