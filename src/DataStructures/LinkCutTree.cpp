// Link-Cut Tree (1-indexed): Dynamic trees in O(log N) amortized.
// Usage: LinkCutTree lct(n); lct.setVal(u, x); lct.link(u, v); lct.cut(u, v); auto [sum, mx] = lct.queryPath(u, v);
// Edge weights: create node e with setVal(e, w), link(u, e), link(e, v).
struct LinkCutTree {
    static constexpr long long INF = 4e18;
    struct Node {
        int ch[2] = {0, 0}, p = 0, sz = 0;
        long long val = 0, sum = 0, mx = -INF;
        bool rev = false;
    };
    vector<Node> T;
    LinkCutTree(int n = 0) : T(n + 1) {
        for (int i = 1; i <= n; ++i) T[i].sz = 1, T[i].mx = 0;
    }
    bool isRoot(int x) const { return T[T[x].p].ch[0] != x && T[T[x].p].ch[1] != x; }
    void applyRev(int x) {
        if (!x) return;
        swap(T[x].ch[0], T[x].ch[1]);
        T[x].rev ^= 1;
    }
    void push(int x) {
        if (T[x].rev) {
            applyRev(T[x].ch[0]);
            applyRev(T[x].ch[1]);
            T[x].rev = false;
        }
    }
    void pull(int x) {
        int l = T[x].ch[0], r = T[x].ch[1];
        T[x].sz = 1 + T[l].sz + T[r].sz;
        T[x].sum = T[x].val + T[l].sum + T[r].sum;
        T[x].mx = max({T[x].val, T[l].mx, T[r].mx});
    }
    void rotate(int x) {
        int y = T[x].p, z = T[y].p, d = (T[y].ch[1] == x);
        if (!isRoot(y)) T[z].ch[T[z].ch[1] == y] = x;
        T[x].p = z;
        T[y].ch[d] = T[x].ch[d ^ 1];
        if (T[x].ch[d ^ 1]) T[T[x].ch[d ^ 1]].p = y;
        T[x].ch[d ^ 1] = y;
        T[y].p = x;
        pull(y); pull(x);
    }
    void splay(int x) {
        vector<int> path = {x};
        for (int u = x; !isRoot(u); u = T[u].p) path.push_back(T[u].p);
        for (int i = (int)path.size() - 1; i >= 0; --i) push(path[i]);
        while (!isRoot(x)) {
            int y = T[x].p, z = T[y].p;
            if (!isRoot(y)) rotate((T[y].ch[0] == x) == (T[z].ch[0] == y) ? y : x);
            rotate(x);
        }
    }
    int access(int x) {
        int last = 0;
        for (int u = x; u; u = T[u].p) {
            splay(u);
            T[u].ch[1] = last;
            pull(u);
            last = u;
        }
        splay(x);
        return last;
    }
    void makeRoot(int x) { access(x); applyRev(x); }
    int findRoot(int x) {
        access(x);
        while (true) {
            push(x);
            if (!T[x].ch[0]) break;
            x = T[x].ch[0];
        }
        splay(x);
        return x;
    }
    bool connected(int u, int v) { return u == v || findRoot(u) == findRoot(v); }
    bool link(int u, int v) {
        makeRoot(u);
        if (findRoot(v) == u) return false;
        T[u].p = v;
        return true;
    }
    bool cut(int u, int v) {
        makeRoot(u);
        if (findRoot(v) != u) return false;
        access(v);
        if (T[v].ch[0] != u || T[u].ch[1]) return false;
        T[v].ch[0] = T[u].p = 0;
        pull(v);
        return true;
    }
    void setVal(int u, long long v) { splay(u); T[u].val = v; pull(u); }
    pair<long long, long long> queryPath(int u, int v) {
        makeRoot(u); access(v);
        return {T[v].sum, T[v].mx};
    }
};
