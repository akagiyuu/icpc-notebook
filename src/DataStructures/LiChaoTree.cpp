// Dynamic Li Chao Tree on [minX, maxX]: min/max line & segment queries in O(log X) / O(log^2 X).
// Usage: LiChaoTree lct(-1e9, 1e9, false); lct.add_line({a, b}); lct.add_segment({a, b}, L, R); lct.query(x);
struct LiChaoTree {
    struct Line {
        long long a, b;
        Line(long long _a = 0, long long _b = LLONG_MAX) : a(_a), b(_b) {}
        long long get(long long x) const { return a * x + b; }
    };
    struct Node {
        Line line;
        Node *l = nullptr, *r = nullptr;
        Node(Line _ln) : line(_ln) {}
        ~Node() { delete l; delete r; }
    };
    Node *root = nullptr;
    long long minX, maxX;
    bool isMax; // false = min, true = max
    LiChaoTree(long long _minX, long long _maxX, bool _isMax = false)
        : minX(_minX), maxX(_maxX), isMax(_isMax) {}
    ~LiChaoTree() { delete root; }
    inline long long neutral() const { return isMax ? LLONG_MIN : LLONG_MAX; }
    inline bool isBetter(long long y1, long long y2) const { return isMax ? y1 > y2 : y1 < y2; }
    inline long long better(long long y1, long long y2) const { return isMax ? max(y1, y2) : min(y1, y2); }
    void add_line(Line nw) { add_line(root, minX, maxX, nw); }
    void add_line(Node *&node, long long l, long long r, Line nw) {
        if (!node) { node = new Node(nw); return; }
        long long mid = (l + r) >> 1;
        bool lb = isBetter(nw.get(l), node->line.get(l));
        bool mb = isBetter(nw.get(mid), node->line.get(mid));
        if (mb) swap(nw, node->line);
        if (l == r) return;
        if (lb != mb) add_line(node->l, l, mid, nw);
        else add_line(node->r, mid + 1, r, nw);
    }
    void add_segment(Line nw, long long L, long long R) { add_segment(root, minX, maxX, nw, L, R); }
    void add_segment(Node *&node, long long l, long long r, Line nw, long long L, long long R) {
        if (r < L || R < l) return;
        if (L <= l && r <= R) { add_line(node, l, r, nw); return; }
        if (!node) node = new Node(Line(0, neutral()));
        long long mid = (l + r) >> 1;
        add_segment(node->l, l, mid, nw, L, R);
        add_segment(node->r, mid + 1, r, nw, L, R);
    }
    long long query(long long x) const { return query(root, minX, maxX, x); }
    long long query(Node *node, long long l, long long r, long long x) const {
        if (!node) return neutral();
        long long res = node->line.get(x);
        if (l == r) return res;
        long long mid = (l + r) >> 1;
        return better(res, x <= mid ? query(node->l, l, mid, x) : query(node->r, mid + 1, r, x));
    }
};
