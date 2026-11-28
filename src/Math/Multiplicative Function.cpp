void build() {
    vector<int> pr;
    f[1] = 1;
    for (int i = 2; i < N; ++i) {
        if (!is_composite[i]) {
            pr.push_back(i);
            f[i] = 1; cnt[i] = 1; pw[i] = i; // f(p)
        }
        for (int j = 0; j < pr.size() && i * pr[j] < N; ++j) {
            is_composite[i * pr[j]] = true;
            if (i % pr[j] == 0) {
                pw[i * pr[j]] = pw[i] * pr[j];
                cnt[i * pr[j]] = cnt[i] + 1;
                f[i * pr[j]] = f[i / pw[i]] * f_pk(pr[j], cnt[i] + 1);
                break;
            } else {
                pw[i * pr[j]] = pr[j];
                cnt[i * pr[j]] = 1;
                f[i * pr[j]] = f[i] * f[pr[j]];
            }
        }
    }
}
