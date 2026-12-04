// Suffix Automaton (SAM): O(N log Sigma); replace map with array<int,26> for O(N) on 'a'..'z'.
// Usage: SAM sam(n); for (char c : s) sam.extend(c); // distinct substrings = sam.tot_sub
struct SAM {
    struct State {
        int len = 0, link = -1;
        map<int, int> nxt;
    };
    vector<State> st;
    int last = 0;
    long long tot_sub = 0;
    SAM(int reserve_n = 0) { init(reserve_n); }
    void init(int reserve_n = 0) {
        st.clear();
        if (reserve_n) st.reserve(2 * reserve_n + 2);
        st.push_back({});
        last = 0; tot_sub = 0;
    }
    void extend(int c) {
        int cur = (int)st.size();
        st.push_back({st[last].len + 1, -1, {}});
        int p = last;
        for (; p != -1 && !st[p].nxt.count(c); p = st[p].link) st[p].nxt[c] = cur;
        if (p == -1) st[cur].link = 0;
        else {
            int q = st[p].nxt[c];
            if (st[p].len + 1 == st[q].len) st[cur].link = q;
            else {
                int cl = (int)st.size();
                st.push_back({st[p].len + 1, st[q].link, st[q].nxt});
                for (; p != -1 && st[p].nxt[c] == q; p = st[p].link) st[p].nxt[c] = cl;
                st[q].link = st[cur].link = cl;
            }
        }
        tot_sub += st[cur].len - st[st[cur].link].len;
        last = cur;
    }
};
