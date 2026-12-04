// Mo's Algorithm (0-indexed [l, r], odd-even block sort): O((N + Q) * sqrt(N))
struct MoQuery { int l, r, id; };
template <class Add, class Del, class Calc>
vector<long long> run_mo(int n, vector<MoQuery> qs, Add add, Del del, Calc calc) {
    int B = max(1, (int)sqrt(max(1, n)));
    sort(qs.begin(), qs.end(), [&](const MoQuery &a, const MoQuery &b) {
        int ba = a.l / B, bb = b.l / B;
        if (ba != bb) return ba < bb;
        return (ba & 1) ? a.r > b.r : a.r < b.r;
    });
    vector<long long> ans(qs.size());
    int L = 0, R = -1;
    for (auto &q : qs) {
        while (L > q.l) add(--L);
        while (R < q.r) add(++R);
        while (L < q.l) del(L++);
        while (R > q.r) del(R--);
        ans[q.id] = calc();
    }
    return ans;
}
