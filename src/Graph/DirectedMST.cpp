// Directed MST (Chu-Liu/Edmonds via Skew Heap): O(E log V), 0-indexed.
// Usage: vector<DMEdge> es={{u,v,w},...}; auto [cost, par] = dmst(n, root, es); // {-1,{}} if unreachable
struct DMEdge { int a, b; long long w; };
struct DMNode {
    DMEdge key;
    DMNode *l = nullptr, *r = nullptr;
    long long delta = 0;
    void prop() {
        key.w += delta;
        if (l) l->delta += delta;
        if (r) r->delta += delta;
        delta = 0;
    }
    DMEdge top() { prop(); return key; }
};
DMNode *dm_merge(DMNode *a, DMNode *b) {
    if (!a || !b) return a ? a : b;
    a->prop(); b->prop();
    if (a->key.w > b->key.w) swap(a, b);
    swap(a->l, (a->r = dm_merge(b, a->r)));
    return a;
}
void dm_pop(DMNode *&a) { a->prop(); a = dm_merge(a->l, a->r); }
pair<long long, vector<int>> dmst(int n, int r, const vector<DMEdge> &g) {
    vector<int> uf(n, -1);
    vector<pair<int, int>> st;
    auto find = [&](int x) { while (uf[x] >= 0) x = uf[x]; return x; };
    auto join = [&](int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (uf[a] > uf[b]) swap(a, b);
        st.push_back({a, uf[a]}); st.push_back({b, uf[b]});
        uf[a] += uf[b]; uf[b] = a; return true;
    };
    auto rollback = [&](int t) {
        for (int i = (int)st.size(); i-- > t;) uf[st[i].first] = st[i].second;
        st.resize(t);
    };
    vector<DMNode*> heap(n, nullptr);
    vector<DMNode> pool; pool.reserve(g.size());
    for (auto e : g) { pool.push_back({e}); heap[e.b] = dm_merge(heap[e.b], &pool.back()); }
    long long res = 0;
    vector<int> seen(n, -1), path(n), par(n);
    seen[r] = r;
    vector<DMEdge> Q(n), in(n, {-1, -1, 0}), comp;
    deque<tuple<int, int, vector<DMEdge>>> cycs;
    for (int s = 0; s < n; ++s) {
        int u = s, qi = 0, w;
        while (seen[u] < 0) {
            if (!heap[u]) return {-1, {}};
            DMEdge e = heap[u]->top();
            heap[u]->delta -= e.w; dm_pop(heap[u]);
            Q[qi] = e; path[qi++] = u; seen[u] = s;
            res += e.w; u = find(e.a);
            if (seen[u] == s) {
                DMNode *cyc = nullptr;
                int end = qi, time = (int)st.size();
                do cyc = dm_merge(cyc, heap[w = path[--qi]]);
                while (join(u, w));
                u = find(u); heap[u] = cyc; seen[u] = -1;
                cycs.push_front({u, time, {Q.begin() + qi, Q.begin() + end}});
            }
        }
        for (int i = 0; i < qi; ++i) in[find(Q[i].b)] = Q[i];
    }
    for (auto &[u, t, c] : cycs) {
        rollback(t);
        DMEdge inEdge = in[u];
        for (auto &e : c) in[find(e.b)] = e;
        in[find(inEdge.b)] = inEdge;
    }
    for (int i = 0; i < n; ++i) par[i] = in[i].a;
    par[r] = r;
    return {res, par};
}
