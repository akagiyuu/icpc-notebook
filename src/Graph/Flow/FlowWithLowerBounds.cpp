// Flow with lower bounds [lo, hi] (0-indexed, requires DinicFlow; returns -1 if infeasible).
// Usage: BoundedFlow bf(n); int id=bf.addEdge(u,v,lo,hi); bf.feasible()/maxFlow(s,t)/minFlow(s,t);
// Actual flow on edge id = lo + bf.dinic.edges[id].flow.
struct BoundedFlow {
    int n, SS, TT;
    DinicFlow dinic;
    vector<long long> dem;
    BoundedFlow(int _n) : n(_n), SS(_n), TT(_n + 1), dinic(_n + 2), dem(_n, 0) {}
    int addEdge(int u, int v, long long low, long long high) {
        dem[u] -= low;
        dem[v] += low;
        return dinic.addEdge(u, v, high - low);
    }
    bool feasible() {
        long long need = 0;
        for (int i = 0; i < n; ++i) {
            if (dem[i] > 0) dinic.addEdge(SS, i, dem[i]), need += dem[i];
            else if (dem[i] < 0) dinic.addEdge(i, TT, -dem[i]);
        }
        return dinic.maxFlow(SS, TT) == need;
    }
    // Returns -1 if infeasible; call once per instance
    long long maxFlow(int s, int t) {
        int e_ts = dinic.addEdge(t, s, LLONG_MAX / 4);
        if (!feasible()) return -1;
        long long base = dinic.edges[e_ts].flow;
        dinic.edges[e_ts].cap = dinic.edges[e_ts].flow = 0;
        dinic.edges[e_ts ^ 1].cap = dinic.edges[e_ts ^ 1].flow = 0;
        return base + dinic.maxFlow(s, t);
    }
    long long minFlow(int s, int t) {
        int e_ts = dinic.addEdge(t, s, LLONG_MAX / 4);
        if (!feasible()) return -1;
        long long base = dinic.edges[e_ts].flow;
        dinic.edges[e_ts].cap = dinic.edges[e_ts].flow = 0;
        dinic.edges[e_ts ^ 1].cap = dinic.edges[e_ts ^ 1].flow = 0;
        return base - dinic.maxFlow(t, s);
    }
};
