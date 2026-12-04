// Sweep Line Rectangle Union Area (SegTree w/o lazy push): O(N log N).
// Usage: vector<array<long long, 4>> r = {{x1, y1, x2, y2}, ...}; ll area = rectUnionArea(r);
long long rectUnionArea(const vector<array<long long, 4>> &rects) {
    struct Ev { long long x, y1, y2; int d; };
    vector<long long> ys; ys.reserve(2 * rects.size());
    vector<Ev> evs; evs.reserve(2 * rects.size());
    for (auto &[x1, y1, x2, y2] : rects) if (x1 < x2 && y1 < y2) {
        ys.push_back(y1); ys.push_back(y2);
        evs.push_back({x1, y1, y2, +1}); evs.push_back({x2, y1, y2, -1});
    }
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    int m = (int)ys.size() - 1;
    if (m <= 0) return 0;
    sort(evs.begin(), evs.end(), [](const Ev &a, const Ev &b) { return a.x < b.x; });
    vector<int> cnt(4 * m + 5, 0);
    vector<long long> len(4 * m + 5, 0);
    auto upd = [&](auto &self, int p, int l, int r, int ql, int qr, int d) -> void {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) cnt[p] += d;
        else { int mid = (l + r) >> 1; self(self, p << 1, l, mid, ql, qr, d); self(self, p << 1 | 1, mid + 1, r, ql, qr, d); }
        len[p] = cnt[p] > 0 ? ys[r + 1] - ys[l] : (l == r ? 0 : len[p << 1] + len[p << 1 | 1]);
    };
    long long area = 0;
    for (size_t i = 0; i < evs.size(); ++i) {
        if (i > 0) area += len[1] * (evs[i].x - evs[i - 1].x);
        int l = (int)(lower_bound(ys.begin(), ys.end(), evs[i].y1) - ys.begin());
        int r = (int)(lower_bound(ys.begin(), ys.end(), evs[i].y2) - ys.begin()) - 1;
        upd(upd, 1, 0, m - 1, l, r, evs[i].d);
    }
    return area;
}
