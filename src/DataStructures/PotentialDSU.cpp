// Potential / Weighted DSU (0-indexed): maintains val[v] - val[u] = w in O(alpha(N)).
// Usage: PotentialDSU dsu(n); bool ok = dsu.unite(u, v, w); ll d = dsu.diff(u, v);
// For Bipartite / XOR (val[u] ^ val[v] = w): replace +, - with ^ (drop d = -d on swap).
struct PotentialDSU {
    vector<int> p;
    vector<long long> pot; // pot[x] = val[x] - val[p[x]]
    PotentialDSU(int n = 0) : p(n, -1), pot(n, 0) {}
    int find(int x) {
        if (p[x] < 0) return x;
        int r = find(p[x]);
        pot[x] += pot[p[x]];
        return p[x] = r;
    }
    long long weight(int x) { find(x); return pot[x]; }
    bool same(int u, int v) { return find(u) == find(v); }
    long long diff(int u, int v) { return weight(v) - weight(u); } // val[v] - val[u]
    bool unite(int u, int v, long long w) { // enforce val[v] - val[u] = w; false if conflict
        int ru = find(u), rv = find(v);
        if (ru == rv) return pot[v] - pot[u] == w;
        long long d = w + pot[u] - pot[v];
        if (p[ru] > p[rv]) swap(ru, rv), d = -d;
        p[ru] += p[rv]; p[rv] = ru; pot[rv] = d;
        return true;
    }
};
