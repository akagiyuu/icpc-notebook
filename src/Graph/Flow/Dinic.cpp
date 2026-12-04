// Dinic MaxFlow (0-indexed): O(E*V^2), O(E*sqrt(V)) on unit networks.
// Usage: DinicFlow f(n); f.addEdge(u,v,cap,bi); ll mf=f.maxFlow(s,t); Min-Cut S-side: f.dist[u]!=-1.
struct DinicFlow {
    static constexpr int INF = 1e9;
    struct Edge { int u, v; long long cap, flow; };
    int n;
    vector<Edge> edges;
    vector<vector<int>> adj;
    vector<int> dist, ptr;
    DinicFlow(int _n = 0) { init(_n); }
    void init(int _n) {
        n = _n;
        edges.clear();
        adj.assign(n, {});
        dist.assign(n, -1);
        ptr.assign(n, 0);
    }
    int addEdge(int u, int v, long long cap, bool bi = false) {
        int id = edges.size();
        edges.push_back({u, v, cap, 0});
        edges.push_back({v, u, bi ? cap : 0, 0});
        adj[u].push_back(id);
        adj[v].push_back(id + 1);
        return id;
    }
    void resetFlow() {
        for (auto &e : edges) e.flow = 0;
    }
    bool bfs(int s, int t) {
        fill(dist.begin(), dist.end(), -1);
        dist[s] = 0;
        queue<int> q;
        q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int id : adj[u]) {
                if (edges[id].cap - edges[id].flow > 0 && dist[edges[id].v] == -1) {
                    dist[edges[id].v] = dist[u] + 1;
                    q.push(edges[id].v);
                }
            }
        }
        return dist[t] != -1;
    }
    long long dfs(int u, int t, long long pushed) {
        if (!pushed || u == t) return pushed;
        for (int &cid = ptr[u]; cid < (int)adj[u].size(); ++cid) {
            int id = adj[u][cid];
            int v = edges[id].v;
            if (dist[v] != dist[u] + 1 || edges[id].cap - edges[id].flow <= 0) continue;
            long long tr = dfs(v, t, min(pushed, edges[id].cap - edges[id].flow));
            if (!tr) continue;
            edges[id].flow += tr;
            edges[id ^ 1].flow -= tr;
            return tr;
        }
        return 0;
    }
    long long maxFlow(int s, int t) {
        long long flow = 0;
        while (bfs(s, t)) {
            fill(ptr.begin(), ptr.end(), 0);
            while (long long pushed = dfs(s, t, LLONG_MAX)) flow += pushed;
        }
        return flow;
    }
};
