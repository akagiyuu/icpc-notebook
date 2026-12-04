// Min-Cost Max-Flow (0-indexed, Johnson Potentials + Dijkstra): O(F * E log V).
// Usage: MCMF mf(n); mf.addEdge(u,v,cap,cost); auto [flow,cost] = mf.minCostFlow(s,t,maxf,hasNeg);
struct MCMF {
    static constexpr long long INF = 4e18;
    struct Edge { int to, rev; long long cap, flow, cost; };
    int n;
    vector<vector<Edge>> g;
    vector<long long> pot, dist;
    vector<int> pv, pe;
    MCMF(int _n = 0) : n(_n), g(_n), pot(_n, 0), dist(_n), pv(_n), pe(_n) {}
    int addEdge(int u, int v, long long cap, long long cost) {
        int id = g[u].size();
        g[u].push_back({v, (int)g[v].size(), cap, 0, cost});
        g[v].push_back({u, id, 0, 0, -cost});
        return id;
    }
    void initPot(int s) { // call only if negative costs exist (no neg cycle)
        fill(pot.begin(), pot.end(), INF);
        vector<char> inq(n, 0);
        queue<int> q;
        pot[s] = 0; q.push(s); inq[s] = 1;
        while (!q.empty()) {
            int u = q.front(); q.pop(); inq[u] = 0;
            for (const auto &e : g[u]) if (e.cap > e.flow && pot[u] + e.cost < pot[e.to]) {
                pot[e.to] = pot[u] + e.cost;
                if (!inq[e.to]) q.push(e.to), inq[e.to] = 1;
            }
        }
    }
    pair<long long, long long> minCostFlow(int s, int t, long long maxf = INF, bool hasNeg = false) {
        fill(pot.begin(), pot.end(), 0);
        if (hasNeg) initPot(s);
        long long flow = 0, cost = 0;
        while (flow < maxf) {
            fill(dist.begin(), dist.end(), INF);
            using P = pair<long long, int>;
            priority_queue<P, vector<P>, greater<P>> pq;
            dist[s] = 0; pq.push({0, s});
            while (!pq.empty()) {
                auto [d, u] = pq.top(); pq.pop();
                if (d != dist[u]) continue;
                for (int i = 0; i < (int)g[u].size(); ++i) {
                    const auto &e = g[u][i];
                    if (e.cap <= e.flow) continue;
                    long long nd = d + e.cost + pot[u] - pot[e.to];
                    if (nd < dist[e.to]) {
                        dist[e.to] = nd; pv[e.to] = u; pe[e.to] = i;
                        pq.push({nd, e.to});
                    }
                }
            }
            if (dist[t] == INF) break;
            for (int i = 0; i < n; ++i) if (dist[i] < INF) pot[i] += dist[i];
            // if (pot[t] >= 0) break; // uncomment to minimize cost for ANY flow (not max flow)
            long long add = maxf - flow;
            for (int v = t; v != s; v = pv[v]) add = min(add, g[pv[v]][pe[v]].cap - g[pv[v]][pe[v]].flow);
            for (int v = t; v != s; v = pv[v]) {
                auto &e = g[pv[v]][pe[v]];
                e.flow += add; g[v][e.rev].flow -= add;
            }
            flow += add; cost += add * pot[t];
        }
        return {flow, cost};
    }
};
