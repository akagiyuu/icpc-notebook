// Random generator + Submask loop: for (int s = m; s; s = (s - 1) & m) {}
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
long long get_rand(long long l, long long r) {
    return uniform_int_distribution<long long>(l, r)(rng);
}
