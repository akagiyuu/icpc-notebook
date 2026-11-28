// Implicit Treap (0-indexed [l, r)): split/merge, lazy reverse, range add & sum.
// Usage: Node* rt = nullptr; rt = ins(rt, new Node(v), pos);
//        reverse_range(rt, l, r); range_add(rt, l, r, v); range_sum(rt, l, r);
mt19937 treap_rng(chrono::steady_clock::now().time_since_epoch().count());
struct Node {
    Node *l = nullptr, *r = nullptr;
    int c = 1;
    uint32_t y = treap_rng();
    long long val, sum, lz = 0;
    bool rev = false;
    Node(long long v) : val(v), sum(v) {}
};
int cnt(Node* n) { return n ? n->c : 0; }
long long get_sum(Node* n) { return n ? n->sum : 0; }
void apply_add(Node* n, long long v) {
    if (!n) return;
    n->val += v; n->sum += v * n->c; n->lz += v;
}
void apply_rev(Node* n) {
    if (!n) return;
    swap(n->l, n->r); n->rev ^= 1;
}
void push(Node* n) {
    if (!n) return;
    if (n->rev) { apply_rev(n->l); apply_rev(n->r); n->rev = false; }
    if (n->lz) { apply_add(n->l, n->lz); apply_add(n->r, n->lz); n->lz = 0; }
}
void recalc(Node* n) {
    if (!n) return;
    n->c = cnt(n->l) + cnt(n->r) + 1;
    n->sum = get_sum(n->l) + get_sum(n->r) + n->val;
}
pair<Node*, Node*> split(Node* n, int k) {
    if (!n) return {nullptr, nullptr};
    push(n);
    if (cnt(n->l) >= k) {
        auto [L, R] = split(n->l, k);
        n->l = R; recalc(n);
        return {L, n};
    } else {
        auto [L, R] = split(n->r, k - cnt(n->l) - 1);
        n->r = L; recalc(n);
        return {n, R};
    }
}
Node* merge(Node* l, Node* r) {
    if (!l || !r) return l ? l : r;
    if (l->y > r->y) { push(l); l->r = merge(l->r, r); recalc(l); return l; }
    else { push(r); r->l = merge(l, r->l); recalc(r); return r; }
}
Node* ins(Node* t, Node* n, int pos) {
    auto [l, r] = split(t, pos);
    return merge(merge(l, n), r);
}
void reverse_range(Node*& t, int l, int r) { // [l, r)
    auto [ab, c] = split(t, r);
    auto [a, b] = split(ab, l);
    apply_rev(b);
    t = merge(merge(a, b), c);
}
void range_add(Node*& t, int l, int r, long long v) { // [l, r)
    auto [ab, c] = split(t, r);
    auto [a, b] = split(ab, l);
    apply_add(b, v);
    t = merge(merge(a, b), c);
}
long long range_sum(Node*& t, int l, int r) { // [l, r)
    auto [ab, c] = split(t, r);
    auto [a, b] = split(ab, l);
    long long res = get_sum(b);
    t = merge(merge(a, b), c);
    return res;
}
