// 2D KD-Tree: O(N log N) build (nth_element), O(log N) avg nearest squared Euclidean dist.
// Pass skip_id >= 0 to ignore point with matching id (safe with duplicate coords!).
struct KDTree {
    struct Pt { long long x, y; int id = -1; };
    struct Node {
        Pt pt;
        long long x0, x1, y0, y1;
        int l = -1, r = -1;
    };
    vector<Node> tr;
    static long long dist2(const Pt &a, const Pt &b) {
        long long dx = a.x - b.x, dy = a.y - b.y;
        return dx * dx + dy * dy;
    }
    static long long boxDist2(const Node &nd, const Pt &p) {
        long long dx = p.x < nd.x0 ? nd.x0 - p.x : (p.x > nd.x1 ? p.x - nd.x1 : 0);
        long long dy = p.y < nd.y0 ? nd.y0 - p.y : (p.y > nd.y1 ? p.y - nd.y1 : 0);
        return dx * dx + dy * dy;
    }
    int build(vector<Pt> &pts, int l, int r, int dep) {
        if (l >= r) return -1;
        int mid = (l + r) >> 1;
        nth_element(pts.begin() + l, pts.begin() + mid, pts.begin() + r,
            [dep](const Pt &a, const Pt &b) { return dep & 1 ? a.y < b.y : a.x < b.x; });
        int u = (int)tr.size();
        tr.push_back({pts[mid], pts[mid].x, pts[mid].x, pts[mid].y, pts[mid].y, -1, -1});
        int lc = build(pts, l, mid, dep + 1);
        int rc = build(pts, mid + 1, r, dep + 1);
        tr[u].l = lc; tr[u].r = rc;
        for (int c : {lc, rc}) if (c != -1) {
            tr[u].x0 = min(tr[u].x0, tr[c].x0); tr[u].x1 = max(tr[u].x1, tr[c].x1);
            tr[u].y0 = min(tr[u].y0, tr[c].y0); tr[u].y1 = max(tr[u].y1, tr[c].y1);
        }
        return u;
    }
    int root = -1;
    KDTree(vector<Pt> pts) { tr.reserve(pts.size()); root = build(pts, 0, (int)pts.size(), 0); }
    void dfs(int u, const Pt &q, int skip_id, long long &best) const {
        if (u == -1 || boxDist2(tr[u], q) >= best) return;
        if (tr[u].pt.id != skip_id) best = min(best, dist2(tr[u].pt, q));
        int a = tr[u].l, b = tr[u].r;
        long long da = a == -1 ? LLONG_MAX : boxDist2(tr[a], q);
        long long db = b == -1 ? LLONG_MAX : boxDist2(tr[b], q);
        if (da > db) swap(a, b), swap(da, db);
        if (da < best) dfs(a, q, skip_id, best);
        if (db < best) dfs(b, q, skip_id, best);
    }
    long long nearest(const Pt &q, int skip_id = -1) const {
        long long best = LLONG_MAX;
        dfs(root, q, skip_id, best);
        return best;
    }
};
