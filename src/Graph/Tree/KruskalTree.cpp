// Kruskal Reconstruction Tree (0-indexed, edges sorted ascending): O((N + M) log N).
// Usage: KruskalTree kt(n); kt.build(edges); // edges = {w, u, v}
// x = kt.jump(u, W) => highest node with val[x] <= W; leaves in subtree = [tin[x], tout[x]).
struct KruskalTree {
    int n, tot, LOG, timer = 0;
    vector<int> p, tin, tout;
    vector<long long> val;
    vector<vector<int>> ch, up;
    KruskalTree(int _n) : n(_n), tot(_n), LOG(32 - __builtin_clz(max(1, 2 * _n))),
        p(2 * _n, -1), tin(2 * _n), tout(2 * _n), val(2 * _n, 0),
        ch(2 * _n), up(2 * _n, vector<int>(LOG)) {}
    int find(int x) { return p[x] < 0 ? x : p[x] = find(p[x]); }
    void dfs(int u, int par) {
        up[u][0] = par;
        for (int j = 1; j < LOG; ++j) up[u][j] = up[up[u][j - 1]][j - 1];
        tin[u] = timer;
        if (u < n) ++timer;
        for (int v : ch[u]) dfs(v, u);
        tout[u] = timer;
    }
    void build(vector<tuple<long long, int, int>> edges) {
        sort(edges.begin(), edges.end()); // flip to greater<> & jump >= W for max-MST
        for (auto &[w, u, v] : edges) {
            u = find(u); v = find(v);
            if (u == v) continue;
            int id = tot++;
            val[id] = w; p[u] = p[v] = id;
            ch[id] = {u, v};
        }
        for (int i = tot - 1; i >= 0; --i) if (p[i] < 0) dfs(i, i);
    }
    int jump(int u, long long limit) const { // highest ancestor with val <= limit
        for (int j = LOG - 1; j >= 0; --j)
            if (val[up[u][j]] <= limit) u = up[u][j];
        return u;
    }
};
