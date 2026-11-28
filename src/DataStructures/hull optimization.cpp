// Monotonic CHT (MinHull): add lines in decreasing slope a, query in increasing x.
// For MaxHull: add lines in increasing slope (or negate a, b) and flip >= to <= in query().
template <typename T = long long>
struct MinHull {
  struct Line {
    T a, b;
    Line(T a, T b) : a(a), b(b) {}
    T calc(T x) const { return a * x + b; }
  };
  vector<Line> dq;
  size_t seen = 0;
  bool overlap(const Line& p1, const Line& p2, const Line& p3) const {
    return (__int128)(p3.b - p1.b) * (p1.a - p2.a) <=
           (__int128)(p2.b - p1.b) * (p1.a - p3.a);
  }
  void addLine(T a, T b) {
    Line newLine(a, b);
    while (dq.size() > seen + 1 &&
           overlap(dq[dq.size() - 2], dq.back(), newLine))
      dq.pop_back();
    dq.push_back(newLine);
  }
  T query(T x) {
    while (seen + 1 < dq.size() && dq[seen].calc(x) >= dq[seen + 1].calc(x))
      ++seen;
    return dq[seen].calc(x);
  }
};
