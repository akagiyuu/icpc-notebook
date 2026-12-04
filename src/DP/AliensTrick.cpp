// Aliens Trick (WQS Binary Search) for exact k items/segments. Keep |lo|,|hi| <= max slope.
// Min convex f(k): solve(C) minimizes f(x)+C*x -> {best_val, min_cnt_on_tie}; ans = aliens_min(k, lo, hi, solve);
// Max concave f(k): solve(C) maximizes f(x)-C*x -> {best_val, min_cnt_on_tie}; ans = aliens_max(k, lo, hi, solve);
template <class F>
long long aliens_min(long long k, long long lo, long long hi, F solve) {
    long long ans = 0;
    while (lo <= hi) {
        long long mid = lo + ((hi - lo) >> 1);
        auto [val, cnt] = solve(mid);
        if (cnt <= k) { ans = val - mid * k; hi = mid - 1; }
        else lo = mid + 1;
    }
    return ans;
}
template <class F>
long long aliens_max(long long k, long long lo, long long hi, F solve) {
    long long ans = 0;
    while (lo <= hi) {
        long long mid = lo + ((hi - lo) >> 1);
        auto [val, cnt] = solve(mid);
        if (cnt <= k) { ans = val + mid * k; hi = mid - 1; }
        else lo = mid + 1;
    }
    return ans;
}
