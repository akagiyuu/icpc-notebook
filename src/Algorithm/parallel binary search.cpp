// Parallel Binary Search: min t in [1..Q] where check(i) holds (Q+1 if never).
// Usage: auto ans = parallel_binary_search(M, Q, [&]{reset();}, [&](int t){apply(t);}, [&](int i){return ok(i);});
template <class Reset, class Apply, class Check>
vector<int> parallel_binary_search(int M, int Q, Reset reset, Apply apply, Check check) {
    vector<int> lo(M, 1), hi(M, Q + 1);
    vector<vector<int>> bucket(Q + 1);
    while (true) {
        bool any = false;
        for (int t = 1; t <= Q; ++t) bucket[t].clear();
        for (int i = 0; i < M; ++i) if (lo[i] < hi[i]) {
            any = true;
            bucket[(lo[i] + hi[i]) >> 1].push_back(i);
        }
        if (!any) break;
        reset();
        for (int t = 1; t <= Q; ++t) {
            apply(t);
            for (int i : bucket[t]) {
                if (check(i)) hi[i] = t;
                else lo[i] = t + 1;
            }
        }
    }
    return lo;
}
