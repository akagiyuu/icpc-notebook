// Rollback DSU (0-indexed): O(log N) per op.
// Usage: RollbackUF uf(n); int t = uf.time(); uf.join(u, v); uf.rollback(t);
struct RollbackUF {
  vi e;
  vector<pii> st;
  RollbackUF(int n) : e(n, -1) {}
  int size(int x) { return -e[find(x)]; }
  int find(int x) { return e[x] < 0 ? x : find(e[x]); }
  int time() { return sz(st); }
  void rollback(int t) {
    for (int i = time(); i-- > t;)
      e[st[i].first] = st[i].second;
    st.resize(t);
  }
  bool join(int a, int b) {
    a = find(a), b = find(b);
    if (a == b) return false;
    if (e[a] > e[b]) swap(a, b);
    st.emb(a, e[a]);
    st.emb(b, e[b]);
    e[a] += e[b];
    e[b] = a;
    return true;
  }
};
