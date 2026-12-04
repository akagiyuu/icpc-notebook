// 2D Sparse Table (0-indexed [0..m-1] x [0..n-1]): O(MN log M log N) build, O(1) min query.
struct RMQ2D {
    int m, n, lgm, lgn;
    vector<vector<vector<vector<int>>>> st;
    RMQ2D(const vector<vector<int>> &a) {
        m = a.size(); n = m ? a[0].size() : 0;
        lgm = __lg(max(1, m)) + 1; lgn = __lg(max(1, n)) + 1;
        st.assign(lgm, vector<vector<vector<int>>>(lgn, vector<vector<int>>(m, vector<int>(n))));
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j) st[0][0][i][j] = a[i][j];
        for (int l = 1; l < lgn; ++l)
            for (int i = 0; i < m; ++i)
                for (int j = 0; j + (1 << l) <= n; ++j)
                    st[0][l][i][j] = min(st[0][l - 1][i][j], st[0][l - 1][i][j + (1 << (l - 1))]);
        for (int k = 1; k < lgm; ++k)
            for (int l = 0; l < lgn; ++l)
                for (int i = 0; i + (1 << k) <= m; ++i)
                    for (int j = 0; j + (1 << l) <= n; ++j)
                        st[k][l][i][j] = min(st[k - 1][l][i][j], st[k - 1][l][i + (1 << (k - 1))][j]);
    }
    int query(int x1, int y1, int x2, int y2) const { // inclusive [x1..x2] x [y1..y2]
        int k = __lg(x2 - x1 + 1), l = __lg(y2 - y1 + 1);
        return min({st[k][l][x1][y1], st[k][l][x1][y2 - (1 << l) + 1],
                    st[k][l][x2 - (1 << k) + 1][y1], st[k][l][x2 - (1 << k) + 1][y2 - (1 << l) + 1]});
    }
};
