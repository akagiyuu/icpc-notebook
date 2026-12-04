// Slope Trick for convex piecewise-linear f(x).
// Usage: SlopeTrick st; st.add_abs(a[i]); st.clear_right() (enforce x_{i-1}<=x_i);
//        st.shift(-D, +D) (enforce |x_i - x_{i-1}| <= D); min val = st.min_f; eval f(x) = st.query(x).
struct SlopeTrick {
    static constexpr long long INF = 4e18;
    long long min_f = 0, add_l = 0, add_r = 0;
    priority_queue<long long> L;
    priority_queue<long long, vector<long long>, greater<long long>> R;
    long long top_L() const { return L.empty() ? -INF : L.top() + add_l; }
    long long top_R() const { return R.empty() ? INF : R.top() + add_r; }
    void push_L(long long x) { L.push(x - add_l); }
    void push_R(long long x) { R.push(x - add_r); }
    void add_const(long long c) { min_f += c; }
    // f(x) += max(0, x - a)
    void add_x_minus_a(long long a) {
        if (a < top_L()) { min_f += top_L() - a; push_R(top_L()); L.pop(); push_L(a); }
        else push_R(a);
    }
    // f(x) += max(0, a - x)
    void add_a_minus_x(long long a) {
        if (a > top_R()) { min_f += a - top_R(); push_L(top_R()); R.pop(); push_R(a); }
        else push_L(a);
    }
    // f(x) += |x - a|
    void add_abs(long long a) { add_x_minus_a(a); add_a_minus_x(a); }
    // g(x) = min_{y in [x - dr, x - dl]} f(y), requires dl <= dr
    void shift(long long dl, long long dr) { add_l += dl; add_r += dr; }
    void clear_right() { while (!R.empty()) R.pop(); } // prefix min: min_{y <= x} f(y)
    void clear_left() { while (!L.empty()) L.pop(); }  // suffix min: min_{y >= x} f(y)
    long long query(long long x) const {
        long long res = min_f;
        auto lq = L; while (!lq.empty()) { long long p = lq.top() + add_l; lq.pop(); if (p > x) res += p - x; }
        auto rq = R; while (!rq.empty()) { long long p = rq.top() + add_r; rq.pop(); if (x > p) res += x - p; }
        return res;
    }
};
