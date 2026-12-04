// 2-SAT via Tarjan SCC (0-indexed: 2*x = true, 2*x+1 = false).
// Usage: TwoSAT ts(n); ts.either(x,1,y,0) [x OR !y]; ts.setVal(x,1); if(ts.solve()) use ts.ans[i];
// XOR(x,y): either(x,1,y,1) & either(x,0,y,0); XNOR(x==y): either(x,1,y,0) & either(x,0,y,1).
struct TwoSAT {
    int n, timer, sccCnt;
    vector<vector<int>> g;
    vector<int> disc, low, comp, st;
    vector<char> inSt, ans;
    TwoSAT(int _n = 0) : n(_n), timer(0), sccCnt(0), g(2 * _n),
        disc(2 * _n, 0), low(2 * _n, 0), comp(2 * _n, -1), inSt(2 * _n, 0), ans(_n, 0) {}
    int id(int x, bool val) const { return 2 * x + !val; }
    void implies(int x, bool vx, int y, bool vy) { g[id(x, vx)].push_back(id(y, vy)); }
    void either(int x, bool vx, int y, bool vy) {
        implies(x, !vx, y, vy);
        implies(y, !vy, x, vx);
    }
    void setVal(int x, bool val) { implies(x, !val, x, val); }
    void dfs(int u) {
        disc[u] = low[u] = ++timer;
        st.push_back(u);
        inSt[u] = 1;
        for (int v : g[u]) {
            if (!disc[v]) { dfs(v); low[u] = min(low[u], low[v]); }
            else if (inSt[v]) low[u] = min(low[u], disc[v]);
        }
        if (low[u] == disc[u]) {
            while (true) {
                int v = st.back(); st.pop_back(); inSt[v] = 0;
                comp[v] = sccCnt;
                if (v == u) break;
            }
            ++sccCnt;
        }
    }
    bool solve() {
        for (int i = 0; i < 2 * n; ++i) if (!disc[i]) dfs(i);
        for (int i = 0; i < n; ++i) {
            if (comp[2 * i] == comp[2 * i + 1]) return false;
            ans[i] = (comp[2 * i] < comp[2 * i + 1]);
        }
        return true;
    }
};
