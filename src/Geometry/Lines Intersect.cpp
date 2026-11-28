struct seg {
    P p, q;
    int id;
    double get_y(double x) const {
        if (abs(p.x - q.x) < EPS) return p.y;
        return p.y + (q.y - p.y) * (x - p.x) / (q.x - p.x);
    }
};
bool operator<(const seg& a, const seg& b) {
    double x = max(min(a.p.x, a.q.x), min(b.p.x, b.q.x));
    double ya = a.get_y(x), yb = b.get_y(x);
    return abs(ya - yb) > EPS ? ya < yb : a.id < b.id;
}
struct event {
    double x;
    int tp, id;
    event() {}
    event(double x, int tp, int id) : x(x), tp(tp), id(id) {}
    bool operator<(const event& e) const {
        return x != e.x ? x < e.x : tp > e.tp;
    }
};
set<seg> s;
vector<set<seg>::iterator> where;
pair<int, int> solve(const vector<seg>& a) {
    int n = a.size();
    vector<event> e;
    for (int i = 0; i < n; ++i) {
        e.push_back(event(min(a[i].p.x, a[i].q.x), +1, i));
        e.push_back(event(max(a[i].p.x, a[i].q.x), -1, i));
    }
    sort(e.begin(), e.end());
    s.clear();
    where.resize(n);
    for (int i = 0; i < e.size(); ++i) {
        int id = e[i].id;
        if (e[i].tp == +1) {
            auto nxt = s.lower_bound(a[id]), prv = nxt == s.begin() ? s.end() : prev(nxt);
            if (nxt != s.end() && intersect(*nxt, a[id])) return {nxt->id, id};
            if (prv != s.end() && intersect(*prv, a[id])) return {prv->id, id};
            where[id] = s.insert(nxt, a[id]);
        } else {
            auto nxt = next(where[id]), prv = where[id] == s.begin() ? s.end() : prev(where[id]);
            if (nxt != s.end() && prv != s.end() && intersect(*nxt, *prv)) return {prv->id, nxt->id};
            s.erase(where[id]);
        }
    }
    return {-1, -1};
}
