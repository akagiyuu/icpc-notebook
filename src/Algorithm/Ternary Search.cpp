// Finds MAX of unimodal f on integer [a, b]; flip '<' to '>' at (A),(B) for MIN.
template <class F>
int ternary_search(int a, int b, F f) {
    assert(a <= b);
    while (b - a >= 5) {
        int mid = a + (b - a) / 2;
        if (f(mid) < f(mid + 1)) a = mid; // (A)
        else b = mid + 1;
    }
    for (int i = a + 1; i <= b; ++i)
        if (f(a) < f(i)) a = i; // (B)
    return a;
}
