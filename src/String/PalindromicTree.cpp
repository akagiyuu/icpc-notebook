// Palindromic Tree (Eertree): O(N), distinct palindromes = sz - 2.
// Usage: Eertree et(s); et.calc_occ(); // nodes 2..sz-1: len[i], total occ[i], #suffix pals num[i]
struct Eertree {
    string s;
    vector<array<int, 26>> nxt;
    vector<int> len, link, occ, num;
    int last, sz;
    Eertree(const string &_s = "") { init(_s); }
    void init(const string &_s) {
        s = _s;
        int n = s.size();
        nxt.assign(n + 2, {});
        len.assign(n + 2, 0);
        link.assign(n + 2, 0);
        occ.assign(n + 2, 0);
        num.assign(n + 2, 0);
        len[0] = 0; link[0] = 1;
        len[1] = -1; link[1] = 1;
        last = 0; sz = 2;
        for (int i = 0; i < n; ++i) extend(i);
    }
    int get_link(int u, int pos) {
        while (pos - len[u] - 1 < 0 || s[pos - len[u] - 1] != s[pos])
            u = link[u];
        return u;
    }
    void extend(int pos) {
        int c = s[pos] - 'a';
        int cur = get_link(last, pos);
        if (!nxt[cur][c]) {
            int nw = sz++;
            len[nw] = len[cur] + 2;
            link[nw] = nxt[get_link(link[cur], pos)][c];
            num[nw] = num[link[nw]] + 1;
            nxt[cur][c] = nw;
        }
        last = nxt[cur][c];
        occ[last]++;
    }
    void calc_occ() {
        for (int i = sz - 1; i >= 2; --i) occ[link[i]] += occ[i];
    }
};
