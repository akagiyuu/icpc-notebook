# Hướng dẫn sử dụng ICPC Notebook — Team FPTU-SRO

Tài liệu này giúp **cả 3 thành viên trong team** nắm rõ toàn bộ **104 file trong `src/`** (tương ứng đúng 8 mục trong `notebook.pdf`, giới hạn 25 trang): mỗi file dùng để làm gì, nhận diện dấu hiệu đề bài, quy ước chỉ số (`0-indexed` hay `1-indexed`), cách gọi nhanh và các bẫy hay gặp khi thi.

---

## 0. Quy ước chung & Lệnh Build / Kiểm tra

### Macro chuẩn mặc định

Một số template (String / DSU / Graph) giả định file bài làm đã có sẵn các macro sau ở đầu:

```cpp
using ll = long long;
using pii = pair<int, int>;
using vi = vector<int>;
#define sz(x) (int)(x).size()
#define all(x) begin(x), end(x)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define REP(i, n) for (int i = 0; i < (n); ++i)
#define emb emplace_back
```

### Quy tắc sửa file trong `src/` & Build PDF

- **Không được có dòng trống** và **không được có dấu cách thừa cuối dòng** trong bất kỳ file nào thuộc `src/` (CI sẽ báo lỗi ngay).
- Kiểm tra format & compile:

```bash
python .github/scripts/check_src.py
```

- Build file `notebook.pdf` (giới hạn cứng `--max-pages 25`):

```bash
python .github/scripts/build_notebook.py ./src -a "FPTU-SRO" -i "SRO" -o notebook.pdf --max-pages 25 --watermark-image "Logo Đại học FPT.png" --watermark-image "logo_clb (1).pdf"
```

---

## Tra nhanh: Gặp bài dạng X thì mở file nào?

| Dấu hiệu đề bài | Mở ngay file |
| :--- | :--- |
| Truy vấn đoạn tĩnh offline, thêm/xóa 1 phần tử nhanh | `Algorithm/mo algorithm.cpp` hoặc `mo algorithm on trees.cpp` |
| Nhiều truy vấn cùng tìm "thời điểm sớm nhất thỏa mãn..." | `Algorithm/parallel binary search.cpp` |
| Hàm lồi/lõm 1 cực trị trên số nguyên | `Algorithm/Ternary Search.cpp` |
| Tìm phần tử thứ $k$ trên đoạn `[l, r]` tĩnh | `DataStructures/PersistentSeg.cpp` hoặc `WaveletTree.cpp` |
| Tìm vị trí đầu tiên thỏa `a[i] >= x` trên SegTree có range add | `DataStructures/LazySegWalk.cpp` |
| Cập nhật `a[i] = min(a[i], x)` / `max(a[i], x)` + tính tổng đoạn | `DataStructures/SegTreeBeats.cpp` |
| Tối ưu DP dạng `a*x + b` (CHT) | Đơn điệu: `hull optimization.cpp`; Động: `line container.cpp`; Đoạn thẳng: `LiChaoTree.cpp` |
| Chặt/nối/đảo đoạn mảng động | `DataStructures/Treap.cpp` |
| Thêm/xóa cạnh cây động + truy vấn đường đi | `DataStructures/LinkCutTree.cpp` |
| Diện tích hợp hình chữ nhật / Sweep Line đếm phủ đoạn | `DataStructures/RectUnion.cpp` |
| Ràng buộc hiệu `val[v] - val[u] = w` hoặc đồ thị 2 phía động | `DataStructures/PotentialDSU.cpp` |
| Tập con XOR max / thứ $k$ / kiểm tra tạo được `x` | `DataStructures/XorBasis.cpp` |
| Tối ưu DP chọn đúng $k$ đoạn (lồi/lõm) | `DP/AliensTrick.cpp` |
| DP phân hoạch $O(KN^2) \to O(KN \log N)$ / DP đoạn $O(N^3) \to O(N^2)$ | `DP/DivideAndConquer.cpp` / `DP/Knuth Opt.cpp` |
| DP hàm lồi từng khúc ($\lvert x - a \rvert$, $x_{i-1} \le x_i$, $\lvert x_i - x_{i-1} \rvert \le D$) | `DP/SlopeTrick.cpp` |
| Thành phần liên thông mạnh (SCC) / Đồ thị DAG nén | `Graph/AllAboutTarjan.cpp` |
| Cầu, Đỉnh khớp, Cây cầu (Bridge Tree), Block-Cut Tree | `Graph/Biconnected.cpp` |
| Thêm & xóa cạnh đồ thị vô hướng (offline) | `Graph/delete on dsu.cpp` + `DataStructures/dsu with undo.cpp` |
| Đường đi / Chu trình đi qua mọi cạnh đúng 1 lần | `Graph/EulerianPath.cpp` |
| Hệ ràng buộc logic `x OR y`, `x XOR y`, `x -> y` | `Graph/TwoSAT.cpp` |
| Cây khung nhỏ nhất đồ thị có hướng | `Graph/DirectedMST.cpp` |
| Luồng cực đại / Lát cắt nhỏ nhất / Luồng có cận dưới | `Graph/Flow/Dinic.cpp` / `FlowWithLowerBounds.cpp` |
| Luồng cực đại chi phí nhỏ nhất (MCMF) | `Graph/Flow/MaxFlowMinCost.cpp` |
| Cặp ghép đồ thị 2 phía / Đồ thị bất kỳ / Cặp ghép chi phí nhỏ nhất | `BipartiteMatching.cpp` / `GeneralMatching.cpp` / `Hungarian.cpp` |
| Truy vấn đường đi & cây con trên cây | `Graph/Tree/HLD.cpp` / `DSUonTree.cpp` / `Centroid.cpp` / `VirtualTree.cpp` |
| Tập đỉnh đi được từ `u` qua cạnh $\le W$ | `Graph/Tree/KruskalTree.cpp` |
| So khớp nhiều mẫu / Xâu đối xứng / Thứ tự hậu tố / Đếm xâu con | `Aho.cpp` / `Manacher.cpp` / `PalindromicTree.cpp` / `SuffixArray.cpp` / `suffix automaton.cc` |
| Nhân đa thức / Hàm sinh / Tích chập bitwise | `Math/FFT.cpp` / `NTT.cpp` / `Poly.cpp` / `Walsh Hadamard FFT.cpp` |
| Phân tích thừa số nguyên tố số $10^{18}$ / Đếm số nguyên tố $\pi(n)$ | `Math/Pollard Rho.cpp` / `Prime Counting.cpp` |
| Lý thuyết trò chơi (Nim, Grundy, Hackenbush) & Interactive | `Magic/GameTheoryAndTips.tex` |

---

## 1. Algorithm (5 files)

| File | Công dụng & Khi nào dùng | Cách dùng & Lưu ý quan trọng |
| :--- | :--- | :--- |
| **`gentest.cpp`** | Sinh số ngẫu nhiên 64-bit (`mt19937_64`) phục vụ stress-test, random base, randomized algorithm. Kèm nhắc 1 dòng duyệt tập con của bitmask `m`. | Gọi `get_rand(l, r)` trả số nguyên đều trong `[l, r]`. |
| **`mo algorithm.cpp`** | Thuật toán Mo trên mảng tĩnh `[l, r]` (**0-indexed**), đã có odd-even block sort ($O((N+Q)\sqrt{N})$). Dùng cho các truy vấn đoạn offline (đếm giá trị phân biệt, tần suất...). | Tạo `vector<MoQuery> qs` với `{l, r, id}`, gọi `run_mo(n, qs, add, del, calc)`. |
| **`mo algorithm on trees.cpp`** | Thuật toán Mo trên đường đi `u..v` của cây (**0-indexed**) dùng Euler tour nhân đôi độ dài $2N$ + LCA. | `MoOnTree mo(n); mo.addEdge(u,v); auto ans = mo.solve(qs, toggle, calc);`. Hàm `toggle(u)` bật/tắt đỉnh `u` dựa theo mảng `vis[u] ^= 1` (tự động xử lý đỉnh LCA thừa). |
| **`parallel binary search.cpp`** | Tìm kiếm nhị phân song song cho $M$ truy vấn cùng lúc trên $Q$ bước cập nhật ($O((Q+M)\log Q \cdot T_{\text{op}})$). | `parallel_binary_search(M, Q, reset, apply, check)` trả về `t` nhỏ nhất trong `[1..Q]` thỏa `check(i)` (hoặc `Q+1` nếu không bao giờ thỏa). `apply(t)` chạy 1-indexed `1..Q`, `check(i)` chạy 0-indexed `0..M-1`. |
| **`Ternary Search.cpp`** | Tìm **cực đại (MAX)** của hàm đơn đỉnh (unimodal) trên đoạn số nguyên `[a, b]`. | `int idx = ternary_search(a, b, [&](int x){ return f(x); });`. **Lưu ý:** Muốn tìm **MIN** thì đổi dấu `<` thành `>` ở hai vị trí `(A)` và `(B)`. |

---

## 2. DataStructures (21 files)

| File | Công dụng & Khi nào dùng | Cách dùng & Lưu ý quan trọng |
| :--- | :--- | :--- |
| **`BIT2D.cpp`** | Fenwick Tree 2D nén tọa độ offline (**1-indexed** `[1..n]`), truy vấn `max` tiền tố 2D `(x, y)` trong $O(\log^2 N)$. | 3 bước: (1) gọi `fakeupdate(x, y)` cho mọi thao tác update; (2) gọi `init(def_val)` (truyền `-INF` nếu có số âm); (3) gọi `update(x, y, val)` / `get(x, y)`. Đổi `max` thành `+=` nếu cần tính tổng. |
| **`dsu with undo.cpp`** | DSU hỗ trợ hoàn tác (`RollbackUF`, **0-indexed**, $O(\log N)$ mỗi thao tác — không dùng path compression). | `int t = uf.time(); uf.join(u, v); ... uf.rollback(t);`. Là thành phần bắt buộc của `Graph/delete on dsu.cpp`. |
| **`FenwickAndRMQ.cpp`** | Gộp 2 CTDL cơ bản hay dùng nhất: **1D BIT** (**1-indexed**) kèm `lower_bound(k)` $O(\log N)$ (tìm vị trí nhỏ nhất có tổng tiền tố $\ge k$, cần giá trị không âm) và **1D Sparse Table** (**0-indexed**, `query(l, r)` min trong $O(1)$). | `BIT b(n); b.add(i, v); b.lower_bound(k);` và `SparseTable<int> st(a); st.query(l, r);`. |
| **`hull optimization.cpp`** | Monotonic CHT (`MinHull`) $O(N)$ khi thêm đường `a*x + b` có **hệ số góc `a` giảm dần** và truy vấn **`x` tăng dần**. Dùng `__int128` tránh tràn số, xử lý được đường song song. | `MinHull<ll> h; h.addLine(a, b); h.query(x);`. Muốn **MaxHull** (khi `a` tăng dần, `x` tăng dần): gọi `addLine(-a, -b)` và lấy `-query(x)`. |
| **`kdTree.cpp`** | KD-Tree 2D build $O(N \log N)$ bằng `nth_element`, tìm điểm gần nhất theo khoảng cách Euclid bình phương trong $O(\log N)$ trung bình. | `KDTree kd(pts);` (mỗi điểm `{x, y, id}`). Gọi `kd.nearest(q, skip_id)` — truyền `skip_id = id` để bỏ qua chính nó (an toàn cả khi có điểm trùng tọa độ). |
| **`LazySegWalk.cpp`** | Lazy Segment Tree (**1-indexed** `[1..n]`) hỗ trợ cộng đoạn `add(l, r, v)`, hỏi max `qmax(l, r)`, và **walk trên cây** `find_first(l, r, x)` tìm chỉ số nhỏ nhất $i \in [l, r]$ có $a[i] \ge x$ trong $O(\log N)$. | `LazySegWalk st; st.build(a);` (`a` 1-indexed size `n+1`). Trả `-1` nếu không có. |
| **`LiChaoTree.cpp`** | Li Chao Tree động trên `[minX, maxX]`: thêm đường thẳng $O(\log X)$, thêm **đoạn thẳng** trên `[L, R]` $O(\log^2 X)$, hỏi min/max tại `x`. Không cần hệ số góc hay `x` đơn điệu. | `LiChaoTree lct(-1e9, 1e9, false);` (`false` = MIN, `true` = MAX). Gọi `add_line({a, b})`, `add_segment({a, b}, L, R)`, `query(x)`. |
| **`line container.cpp`** | Dynamic CHT bằng `multiset`: thêm đường `k*x + m` và hỏi **MAX** tại `x` bất kỳ trong $O(\log N)$. | `LineContainer lc; lc.add(k, m); ll ans = lc.query(x);`. Muốn hỏi **MIN**: `add(-k, -m)` rồi lấy `-query(x)`. |
| **`LinkCutTree.cpp`** | Link-Cut Tree (**1-indexed** `[1..n]`): duy trì rừng động với `link`, `cut`, `makeRoot`, `connected`, `setVal`, `queryPath` (`{sum, max}`) trong $O(\log N)$ amortized. | Trọng số trên **cạnh** `(u, v, w)`: tạo thêm 1 đỉnh ảo `e`, `setVal(e, w)`, rồi `link(u, e)` và `link(e, v)`. |
| **`OrderStatisticsTree.cpp`** | Policy-Based Tree (`ordered_set<T>`) hỗ trợ `find_by_order(k)` và `order_of_key(val)` trong $O(\log N)$. | `find_by_order(k)` là **0-indexed** và trả về **iterator** (nhớ lấy `*`). Muốn dùng như multiset thì dùng `ordered_set<pair<T, int>>`. |
| **`persistent trie.cpp`** | Gồm 2 loại Trie bền vững: **Binary Trie** (số nguyên không âm 31-bit, đếm số phần tử `< key`) và **String Trie** (gán/tra giá trị theo xâu thường `'a'..'z'`). | Binary: `rt[i] = modify(rt[i-1], x, +1); sum_smaller(rt[i], x);`. String: `rt[i] = set_val(rt[i-1], s, v); get(rt[i], s);`. |
| **`PersistentDSU.cpp`** | DSU bền vững hoàn toàn (dựng trên Persistent SegTree, **1-indexed** `[1..n]`), cho phép quay về bất kỳ phiên bản cũ `k` nào rồi nhánh tiếp trong $O(\log^2 N)$. | `ver[0] = build(1, n); ver[i] = unite(ver[k], u, v); ver[i] = ver[k];`. Chú ý `MAX_NODES = 1e7 + 5` tốn ~120MB RAM. |
| **`PersistentSeg.cpp`** | Persistent Segment Tree (**1-indexed** `[1..n]`): cộng điểm, hỏi tổng đoạn trên phiên bản `rt`, và **tìm phần tử thứ `k` trên đoạn `[l, r]`** bằng hiệu 2 phiên bản `kth(rt[l-1], rt[r], k)`. | `PersistentSeg st(V); rt[0] = 0; rt[i] = st.update_add(rt[i-1], a[i], 1); st.kth(rt[l-1], rt[r], k);` (`k` 1-indexed). |
| **`PotentialDSU.cpp`** | DSU có trọng số / thế năng (**0-indexed**): duy trì hệ phương trình hiệu `val[v] - val[u] = w` và phát hiện mâu thuẫn online trong $O(\alpha(N))$. | `dsu.unite(u, v, w)` trả `false` nếu mâu thuẫn; `dsu.diff(u, v)` trả `val[v] - val[u]`. Muốn dùng cho **đồ thị 2 phía / XOR** (`val[u] ^ val[v] = w`): thay `+`, `-` bằng `^` (bỏ `d = -d`). |
| **`RectUnion.cpp`** | Sweep Line + Segment Tree (không cần lazy push) tính **diện tích hợp của nhiều hình chữ nhật** tọa độ lớn trong $O(N \log N)$. | Truyền `vector<array<ll, 4>>` gồm `{x1, y1, x2, y2}` vào `rectUnionArea(rects)`. |
| **`RMQ 2D.cpp`** | Sparse Table 2D (**0-indexed**): trả về `min` của hình chữ nhật con `[x1..x2] x [y1..y2]` trong $O(1)$, build $O(MN \log M \log N)$. | `RMQ2D rmq(mat); int mn = rmq.query(x1, y1, x2, y2);`. Lưu ý RAM lớn nếu $M, N > 500$. |
| **`SegTreeBeats.cpp`** | Segment Tree Beats (**1-indexed** `[1..n]`): hỗ trợ đồng thời `chmin(l,r,x)` ($a_i \leftarrow \min(a_i, x)$), `chmax(l,r,x)`, `add(l,r,x)` và hỏi `qsum`, `qmin`, `qmax`. | `SegTreeBeats st; st.build(a);` (`a` 1-indexed size `n+1`). Độ phức tạp $O((N+Q)\log N)$ không có `add`, $O((N+Q)\log^2 N)$ khi có `add`. |
| **`Treap.cpp`** | Implicit Treap (**0-indexed** nửa mở `[l, r)`): chèn tại vị trí bất kỳ, đảo đoạn `reverse_range`, cộng đoạn `range_add`, tính tổng đoạn `range_sum` trong $O(\log N)$. | `Node* rt = nullptr; rt = ins(rt, new Node(v), pos); reverse_range(rt, l, r);`. |
| **`trie.cpp`** | Trie tĩnh cơ bản cho xâu chữ thường `'a'..'z'`. | **Nhớ gọi `t.init()` trước khi dùng** và tăng `MS` nếu tổng độ dài xâu $> 10^5$. `add(s, 0)` để thêm, `add(s, 1)` để đếm số lần xuất hiện của `s`. |
| **`WaveletTree.cpp`** | Wavelet Tree trên mảng tĩnh (**1-indexed** `[l, r]`, giá trị trong `[lo, hi]`): hỏi k-th nhỏ nhất, đếm $\le k$, đếm $= k$, tổng các số $\le k$ trong $O(\log V)$. | `WaveletTree wt(a, lo, hi);` (không làm thay đổi mảng `a`). Gọi `kth(l,r,k)`, `lte(l,r,k)`, `count(l,r,k)`, `sum_lte(l,r,k)`. |
| **`XorBasis.cpp`** | Cơ sở tuyến tính XOR trên $\mathbb{F}_2$ (tối đa 62 bit): chèn số, kiểm tra tạo được `x`, tìm XOR lớn nhất, nhỏ nhất, thứ $k$, gộp 2 basis trong $O(62)$. | `kth_xor(k)` là 1-indexed (phần tử thứ 1 là `0`). **Lưu ý:** `min_xor(x)` tối thiểu hóa `x ^ subset` (có tính tập rỗng `0`); XOR khác 0 nhỏ nhất là phần tử `b[i]` khác 0 ở chỉ số `i` nhỏ nhất (hoặc `0` nếu `sz < n`). |

---

## 3. DP (6 files)

| File | Công dụng & Khi nào dùng | Cách dùng & Lưu ý quan trọng |
| :--- | :--- | :--- |
| **`AliensTrick.cpp`** | Aliens Trick (WQS Binary Search) bỏ chiều "chọn đúng $k$ đoạn/phần tử" khi hàm đáp án $f(k)$ lồi (tìm min) hoặc lõm (tìm max). | Viết `solve(C)` tối ưu $f(x) + Cx$ (với min) trả `{best_val, min_cnt_khi_hoa}` rồi gọi `aliens_min(k, lo, hi, solve)`. **Lưu ý:** Chọn `[lo, hi]` vừa bằng cận độ dốc (tránh `1e18` gây tràn `mid * k`). |
| **`DivideAndConquer.cpp`** | Tối ưu DP phân lớp `dp_cur[i] = min(dp_prev[k] + C(k+1, i))` từ $O(KN^2)$ xuống $O(KN \log N)$ khi điểm tối ưu đơn điệu `opt[i] <= opt[i+1]`. | Định nghĩa hàm chi phí `C(l, r)`. Mỗi tầng `j = 1..K`: reset `dp_cur = INF`, gọi `compute(1, n, 0, n-1)`, rồi `swap(dp_prev, dp_cur)`. |
| **`DP Digit.cpp`** | Mẫu Quy hoạch động chữ số đếm số nguyên trong `[1, R]` thỏa điều kiện (ví dụ mẫu: tổng chữ số chia hết cho 3). | Gọi `solve_digit(R) - solve_digit(L - 1)`. Mẹo nhiều test: chỉ memoize khi `!tight` để không cần `memset` lại mỗi test. |
| **`DP SOS.cpp`** | Sum over Subsets DP ($O(n \cdot 2^n)$): tính tổng trên mọi tập con (`sos_sub`) hoặc tập cha (`sos_sup`), hỗ trợ nghịch đảo Mobius (`inv = true`), tích chập OR/AND, đếm cặp `(x & y) == 0`. | `sos_sub(f, n, false)` biến `f[m]` thành tổng các tập con của `m`; `inv = true` khôi phục lại. Kèm ghi chú vòng lặp duyệt submask $O(3^n)$. |
| **`Knuth Opt.cpp`** | Tối ưu DP đoạn `dp[i][j] = min(dp[i][k] + dp[k+1][j]) + C(i, j)` từ $O(N^3)$ xuống $O(N^2)$ khi $C$ thỏa bất đẳng thức tứ giác (QI) và đơn điệu bao hàm. | `knuth_dp(n, base, C)` với `base[i] = dp[i][i]` và `C(l, r)` trên đoạn 0-indexed `[l, r]`. |
| **`SlopeTrick.cpp`** | Duy trì hàm lồi từng khúc $f(x)$ bằng 2 heap (`L`, `R`): cộng `max(0, x-a)`, `max(0, a-x)`, $\lvert x - a \rvert$, lấy prefix min (`clear_right`), suffix min (`clear_left`), và tịnh tiến miền (`shift(dl, dr)`). | DP dãy không giảm $x_{i-1} \le x_i$: gọi `add_abs(a[i])` rồi `clear_right()`. DP ràng buộc $\lvert x_i - x_{i-1} \rvert \le D$: gọi `shift(-D, +D)`. Đáp án min nằm ở `st.min_f`. |

---

## 4. Geometry (9 files)

> **Cảnh báo chung cho cả team về thư mục `Geometry/`** (hiện chưa được CI compile tự động — đồng đội phụ trách Hình học cần kiểm tra lại trước khi in):
>
> - `Geometry.cpp` dùng `typedef complex<double> P;` nhưng đang **thiếu định nghĩa** macro `nxt(g, i)` (`g[(i+1)%g.size()]`) và hàm `crosspoint(L, L)` (giao 2 đường thẳng).
> - `Lines Intersect.cpp` và `Pick Theorem.cpp` đang dùng `.x, .y` (struct Point), không khớp với `complex<double>`.
> - `Voronoi.cpp` có lỗi ngược dấu ở dòng 28 (`> 0` phải là `< 0`) và so sánh `== 0` trên số thực.
> - `Geometry.cpp` hàm `separated` ở dòng 128 nên đổi `steps < m` thành `steps < 2 * m`.

| File | Công dụng & Khi nào dùng | Cách dùng & Lưu ý quan trọng |
| :--- | :--- | :--- |
| **`Geometry.cpp`** | Thư viện Hình học 2D nền tảng: tích có hướng/vô hướng (`cross`, `dot`), hướng quay (`ccw`), giao điểm/khoảng cách Đường-Đoạn-Điểm, diện tích/trọng tâm đa giác, kiểm tra điểm trong đa giác lồi $O(\log N)$ (`convex_contain`), kiểm tra giao 2 đa giác lồi (`intersectGG`), trung trực (`bisector`), xoay điểm/góc, giao Đường tròn–Đường thẳng (`intersectCL`), giao 2 Đường tròn (`intersectCC`), tiếp tuyến chung 2 Đường tròn (`tangentCC`). | Quy ước đa giác lồi theo thứ tự ngược chiều kim đồng hồ (**CCW**). Khi chép ra dùng nhớ bổ sung thêm `#define nxt(g, i) (g)[((i)+1)%(g).size()]` và hàm `crosspoint(l, m)`. |
| **`Convex Hull.cpp`** | Tìm bao lồi 2D theo Andrew's Monotone Chain ($O(N \log N)$), trả về đỉnh theo thứ tự **CCW** (loại bỏ điểm thẳng hàng trên cạnh). | `G h = convex_hull(pts);`. Phụ thuộc `Geometry.cpp`. |
| **`Count Sub Convex.cpp`** | Ý tưởng DP $O(N^3)$ đếm số tập con điểm tạo thành đa giác lồi. | **Lưu ý:** File hiện là pseudocode dở dang (có `...` và `// TODO`), chỉ đọc để tham khảo ý tưởng sắp xếp theo góc quanh đỉnh cực tiểu `s`. |
| **`Lines Intersect.cpp`** | Sweep line $O(N \log N)$ kiểm tra xem trong $N$ đoạn thẳng có tồn tại cặp đoạn cắt nhau hay không (trả về cặp chỉ số đầu tiên). | **Lưu ý:** Dùng struct điểm có `.x, .y` và cần tự cài thêm hàm `intersect(seg, seg)`. Cẩn thận nếu có đoạn thẳng đứng. |
| **`Minimum Enclosing Circle.cpp`** | Thuật toán Welzl tìm đường tròn nhỏ nhất bao phủ $N$ điểm trong $O(N)$ kỳ vọng. | `C ans = minimum_enclosing_circle(pts);` (cần biến `rng`). Lưu ý cài đặt hiện dùng đệ quy sâu $N$, nếu $N \ge 10^5$ nên đổi sang 3 vòng `for` lặp để tránh stack overflow. |
| **`Minkowski Sum.cpp`** | Tính tổng Minkowski $A \oplus B = \lbrace a + b : a \in A, b \in B \rbrace$ của 2 đa giác lồi trong $O(N + M)$. Dùng cho bài khoảng cách ngắn nhất giữa 2 đa giác lồi hoặc va chạm vật thể. | `G sum = minkowski_sum(A, B);` (tự gọi `convex_hull` bên trong). Khoảng cách giữa $A, B$ = khoảng cách từ gốc $(0,0)$ đến `minkowski_sum(A, -B)`. |
| **`Pick Theorem.cpp`** | Định lý Pick cho đa giác đơn có đỉnh tọa độ **nguyên**: $2A = 2I + B - 2$, tính số điểm nguyên trên biên (`on_border`) và bên trong (`on_interior`). | Cần truyền `vector` điểm tọa độ `long long` có `.x, .y` (không truyền `complex<double>`). |
| **`Rotating Calipers (Triangle).cpp`** | Snippet ý tưởng 2 con trỏ xoay kẹp trên bao lồi với 2 pháp tuyến quay góc $\pi/6$ và $5\pi/6$ (dạng bài tam giác đều bao ngoài). | Chỉ là khung vòng lặp con trỏ (chưa tính đáp án cụ thể). |
| **`Voronoi.cpp`** | Cắt đa giác lồi bằng nửa mặt phẳng (`convex_cut` $O(N)$) và dựng 1 ô Voronoi quanh điểm `v[s]` trong khung `g` bằng Half-Plane Intersection $O(N \log N)$. | Khi dùng `voronoi_cell` / HPI: nhớ sửa dòng 28 thành `< 0` và thay `== 0` dòng 27 thành `abs(...) <= EPS`, đồng thời định nghĩa `crosspoint` và `nxt`. |

---

## 5. Graph (22 files)

### 5.1. Đồ thị tổng quát (8 files)

| File | Công dụng & Khi nào dùng | Cách dùng & Lưu ý quan trọng |
| :--- | :--- | :--- |
| **`AllAboutTarjan.cpp`** | Tarjan tìm **Thành phần liên thông mạnh (SCC)** & dựng **đồ thị DAG nén** (`buildCondensation`), **0-indexed**, $O(V + E)$. | `TarjanSCC scc(n); scc.addEdge(u,v); scc.run();`. **Quan trọng:** `comp[]` được đánh số theo **thứ tự topo ngược** (có cạnh $u \to v \implies \text{comp}[u] \ge \text{comp}[v]$). |
| **`Biconnected.cpp`** | Tìm **Cầu (`bridges`)**, **Đỉnh khớp (`isAP`)**, **Cây cầu 2-Edge-Connected (`bridgeTree`)** và **Block-Cut Tree (`blockCutTree`)** trong $O(V + E)$, **0-indexed**, hỗ trợ đa cạnh. | `Biconnected bc(n); bc.addEdge(u,v); bc.run();`. Trong Block-Cut Tree: nút `0..n-1` là đỉnh gốc, nút `n..n+bcc.size()-1` là các khối (block). |
| **`delete on dsu.cpp`** | Kết nối động Offline (`DynamicConn`): hỗ trợ thêm & xóa cạnh vô hướng qua $T$ thời điểm `[0..T-1]` bằng SegTree theo thời gian + `RollbackUF` ($O((Q+T)\log T \log N)$). | Cần copy cùng `DataStructures/dsu with undo.cpp`. Với mỗi cạnh tồn tại trên đoạn thời gian `[l, r]`, gọi `dc.addEdge(u, v, l, r)`, cuối cùng gọi `dc.solve()` trả về số thành phần liên thông tại mỗi thời điểm. |
| **`DirectedMST.cpp`** | Cây khung có hướng nhỏ nhất (Chu-Liu / Edmonds dùng Skew Heap, **0-indexed**) trong $O(E \log V)$. | `auto [cost, par] = dmst(n, root, edges);` (`edges` gồm `{u, v, w}`). Trả `{-1, {}}` nếu không đi tới được mọi đỉnh từ `root`. |
| **`EulerianPath.cpp`** | Thuật toán Hierholzer tìm **Đường đi / Chu trình Euler** cho cả đồ thị **có hướng** và **vô hướng** (**0-indexed**, $O(V+E)$). | `Eulerian eu(n, isDirected); eu.addEdge(u, v); auto path = eu.run(opt_start);`. Trả dãy $M+1$ đỉnh (hoặc rỗng nếu không tồn tại). |
| **`find_triangles.cpp`** | Liệt kê / đếm toàn bộ **tam giác (chu trình độ dài 3)** trong đồ thị vô hướng đơn (**0-indexed**, $O(N + M\sqrt{M})$). | `auto tris = find_all_triangles(n, edges);` (tự khử cạnh trùng kể cả cạnh ngược chiều). Nếu chỉ cần đếm số lượng để tối ưu tốc độ/RAM, thay `res.emplace_back` bằng `++ans`. |
| **`TwoSAT.cpp`** | Giải bài toán **2-SAT** bằng Tarjan SCC (**0-indexed**, $O(V + E)$). | `TwoSAT ts(n); ts.either(x, vx, y, vy);` (mệnh đề `(x==vx) OR (y==vy)`), `ts.setVal(x, v);`. Gọi `ts.solve()` -> nghiệm nằm ở `ts.ans[0..n-1]`. Các mẫu `XOR`, `XNOR` đã ghi sẵn ngay đầu file. |
| **`GraphTheorems.tex`** | **Bảng công thức & kỹ thuật dựng mạng đồ thị:** König + cách truy vết Min Vertex Cover, Hall's Marriage Theorem, Min Vertex Cut (cạnh ngoài dung lượng $\infty$), Min Path Cover trên DAG + Dilworth, Công thức Euler cho đồ thị phẳng, Định lý Matrix-Tree (Kirchhoff đếm cây khung), và **3 mẫu dựng Flow/Min-Cut/MCMF** (Project Selection, Min-Cut biến nhị phân, MCMF có cận dưới / cạnh âm). | Đọc trước khi code các bài Flow/Matching/Counting trên đồ thị! |

### 5.2. Flow (6 files)

| File | Công dụng & Khi nào dùng | Cách dùng & Lưu ý quan trọng |
| :--- | :--- | :--- |
| **`Dinic.cpp`** | Luồng cực đại Dinic (**0-indexed**, dung lượng `long long`): $O(EV^2)$ tổng quát, $O(E\sqrt{V})$ trên mạng đơn vị / ghép cặp. | `DinicFlow f(n); f.addEdge(u, v, cap, bi); ll mf = f.maxFlow(s, t);`. Lấy **Min-Cut**: các đỉnh phía nguồn $S$ là các đỉnh có `f.dist[u] != -1` sau khi chạy `maxFlow`. |
| **`FlowWithLowerBounds.cpp`** | Luồng có **cận dưới và cận trên `[lo, hi]`** (**0-indexed**, dùng `DinicFlow`): kiểm tra tồn tại luồng tuần hoàn (`feasible`), tìm Max-Flow hoặc Min-Flow thỏa mãn cận dưới. | `BoundedFlow bf(n); int id = bf.addEdge(u, v, lo, hi); bf.maxFlow(s, t)` (trả `-1` nếu vô nghiệm). Luồng thực tế trên cạnh `id` là `lo + bf.dinic.edges[id].flow`. Mỗi object chỉ gọi `feasible`/`maxFlow`/`minFlow` **1 lần**. |
| **`GlobalMinCut.cpp`** | Thuật toán Stoer-Wagner tìm **Lát cắt toàn cục nhỏ nhất** trên đồ thị vô hướng có trọng số (**0-indexed**, $O(V^3)$). | `auto [cut_w, side] = globalMinCut(w);` (`w` là ma trận kề đối xứng `n x n` kiểu `long long`). Trả về trọng số lát cắt và danh sách đỉnh của 1 phía. |
| **`GomoryHu.cpp`** | Dựng bảng **Min-Cut giữa mọi cặp đỉnh $(u, v)$** trên đồ thị vô hướng bằng $N - 1$ lần chạy `DinicFlow`. | Tạo `DinicFlow f(n)` với `addEdge(u, v, cap, true)` (bắt buộc `bi = true`), gọi `auto d = gomoryHu(f);` -> `d[u][v]` là lát cắt nhỏ nhất giữa `u` và `v`. |
| **`MaxFlowFast.cpp`** | Thuật toán Push-Relabel + Global Relabeling (**0-indexed**, dung lượng `int`, flow `long long`) — dự phòng khi Dinic bị test dày làm chậm. | `MaxFlow f(n); f.addEdge(u, v, cap, bi); ll mf = f.getFlow(s, t);`. |
| **`MaxFlowMinCost.cpp`** | **Min-Cost Max-Flow (MCMF)** bản **0-indexed** dùng **Johnson Potentials + Dijkstra** ($O(F \cdot E \log V)$), hỗ trợ cạnh chi phí âm ban đầu (`hasNeg = true`). | `MCMF mf(n); mf.addEdge(u, v, cap, cost); auto [flow, cost] = mf.minCostFlow(s, t, maxf, hasNeg);`. Nếu bài hỏi **Min-Cost với luồng bất kỳ** (không ép max-flow), bỏ comment dòng `if (pot[t] >= 0) break;`. |

### 5.3. Matching (3 files)

| File | Công dụng & Khi nào dùng | Cách dùng & Lưu ý quan trọng |
| :--- | :--- | :--- |
| **`BipartiteMatching.cpp`** | Hopcroft-Karp tìm **Cặp ghép cực đại trên đồ thị 2 phía** (**0-indexed**, $O(E\sqrt{V})$). | Gán `nx`, `ny`, thêm cạnh `g[u].push_back(v)` (`0 <= u < nx`, `0 <= v < ny`), gọi `maxMatch()`. Đỉnh ghép với `u` là `mx[u]` (`-1` nếu chưa ghép). Nhớ clear `g[0..nx-1]` khi có nhiều test và tăng `N` nếu $> 50000$. |
| **`GeneralMatching.cpp`** | Edmonds Blossom tìm **Cặp ghép cực đại trên đồ thị vô hướng bất kỳ** (có chu trình lẻ, **1-indexed**, $O(V^3)$). | `edmonds.init(n); edmonds.add(u, v);` (chỉ gọi **1 lần** cho mỗi cạnh vô hướng!), `int res = edmonds.maxmat();`. Đỉnh ghép với `u` là `edmonds.mat[u]` (`0` nếu chưa ghép). |
| **`Hungarian.cpp`** | Thuật toán Hungary tìm **Cặp ghép hoàn hảo chi phí nhỏ nhất** trên đồ thị 2 phía đầy đủ $N \times M$ (**0-indexed**, yêu cầu $N \le M$, $O(N^2 M)$). | `auto [cost, match] = hungarian(a);` — hàng `i` ghép với cột `match[i]`. Muốn tìm **chi phí LỚN NHẤT**: đổi dấu toàn bộ ma trận `a` rồi đổi dấu kết quả trả về. |

### 5.4. Tree (5 files)

| File | Công dụng & Khi nào dùng | Cách dùng & Lưu ý quan trọng |
| :--- | :--- | :--- |
| **`Centroid.cpp`** | Phân rã trọng tâm (**0-indexed**, $O(N \log N)$): giải các bài đếm/tối ưu đường đi trên cây (độ dài $k$, tổng trọng số...). | `CentroidDecomp cd(n); cd.addEdge(u,v); cd.decompose(0, -1, [&](int c){ ... });` — trong lambda chỉ duyệt các đỉnh có `!cd.vis[v]`. |
| **`DSUonTree.cpp`** | DSU on Tree / Sack (**0-indexed**, $O(N \log N)$): trả lời truy vấn trên **mọi cây con** (đếm màu, tần suất lớn nhất...). | `DSUOnTree d(n); d.addEdge(u,v); d.run(0, add, del, ans);`. **Cấm kỵ:** Không dùng `unordered_map::clear()` trong `del` (sẽ thành $O(N^2)$ TLE); hãy dùng mảng `cnt[]` đã nén tọa độ. |
| **`HLD.cpp`** | Heavy-Light Decomposition (**1-indexed** `[1..n]`) tích hợp sẵn Lazy Sum SegTree & LCA: cập nhật/hỏi tổng trên đường đi (đỉnh hoặc cạnh) và cây con trong $O(\log^2 N)$. | `HLD h(n); h.addEdge(u,v); h.build(1);`. Dùng `path_add(u,v,val,isEdge)` / `path_sum(u,v,isEdge)` (`isEdge = true` sẽ tự loại trừ đỉnh LCA). |
| **`KruskalTree.cpp`** | **Kruskal Reconstruction Tree** (**0-indexed**, $O((N+M)\log N)$): biến tập đỉnh đi tới được từ `u` qua cạnh $\le W$ thành **1 đoạn liên tiếp `[tin[x], tout[x])`** các lá gốc `[0..n-1]`. | `KruskalTree kt(n); kt.build(edges);` (`edges` gồm `{w, u, v}`). Gọi `int x = kt.jump(u, W);` rồi truy vấn SegTree/PST trên `[kt.tin[x], kt.tout[x])`. Muốn duyệt cạnh $\ge W$ thì sort giảm dần và đổi `<=` thành `>=` trong `jump`. |
| **`VirtualTree.cpp`** | Dựng **Cây ảo (Auxiliary Tree)** chỉ giữ lại tập đỉnh đặc biệt $S$ và các LCA của chúng (**0-indexed**, $O(\lvert S \rvert \log \lvert S \rvert)$). Dùng cho bài nhiều truy vấn tổng $\sum \lvert S \rvert \le 2\cdot 10^5$. | `VirtualTree t(n); t.addEdge(u,v); t.init(0); auto vs = t.build(S);`. Gốc cây ảo là `vs[0]`, danh sách con có hướng của đỉnh `u` nằm trong `t.vt[u]`. |

---

## 6. Magic (6 files)

| File | Công dụng & Khi nào dùng | Cách dùng & Lưu ý quan trọng |
| :--- | :--- | :--- |
| **`fast hash table.cpp`** | Hash table `gp_hash_table` kèm hàm băm `splitmix64` (`chash`) chống hack collision $O(N^2)$ (nhanh hơn `unordered_map` 3–5 lần). | `gp_hash_table<long long, int, chash> mp;`. |
| **`fast knapsack.cpp`** | Bài toán Subset Sum tuyến tính của Pisinger: tìm tổng tập con lớn nhất $\le t$ từ các trọng số không âm `w[]` trong $O(N \cdot \max w_i)$ (nhanh hơn nhiều so với $O(N \cdot t)$ khi $w_i$ nhỏ). | `int best = knapsack(w, target);`. |
| **`FastIO.cpp`** | Đọc/ghi số nguyên siêu tốc bằng `fread`/`fwrite`. | `FastIO::readInt(x); FastIO::writeInt(x, '\n');`. **Lưu ý:** Không trộn chung với `cin`/`scanf`; nếu dùng cho bài Interactive phải gọi `FastIO::flush()` sau mỗi truy vấn. |
| **`GameTheoryAndTips.tex`** | Bảng công thức nhanh **Lý thuyết trò chơi** (Sprague-Grundy, Misère Nim, Staircase Nim, Green Hackenbush) + **Checklist Interactive** + **lệnh bash stress-test 1 dòng**. | Mở ngay khi gặp bài Game Theory hoặc Interactive! |
| **`OEIS.cpp`** | Bảng hằng số & công thức hay tra: số Catalan, Derangement, Stirling loại 1/2, Bell, Partition $p(n)$, **số nhiều ước nhất** (`<=1e5: 83160 (128)`, `<=1e6: 720720 (240)`, `<=1e9: 735134400 (1344)`, `<=1e18: 103680`), các modulo NTT 32-bit/64-bit (kèm căn nguyên thủy `g=3`), và các số nguyên tố Hash tốt. | Dùng để ước lượng độ phức tạp (số ước) và chọn mod NTT/Hash không bị sai số. |
| **`Pragma.cpp`** | Cờ tối ưu GCC (`O3,unroll-loops`, tùy chọn `avx2/bmi2`). | **Cẩn thận:** Không bật `fast-math` cho bài Hình học/số thực; chỉ bật `target("avx2...")` sau khi đã test thử ở buổi Practice không bị `SIGILL (RTE)`. |

---

## 7. Math (27 files)

> **Cảnh báo chung cho cả team về thư mục `Math/`** (chưa compile qua CI):
>
> - Nhiều file (`CRT.cpp`, `Discrete Log.cpp`, `Fibonacci.cpp`, `Floor Sum.cpp`, `GCD.cpp`, `nCk.cpp`, `NTT.cpp`, `Poly.cpp`) đang viết bằng kiểu **`int` 32-bit** -> **chắc chắn tràn số** với modulo $10^9+7$ / $998244353$ nếu không ép kiểu `1LL *` / `long long` (hoặc `#define int long long`).
> - Một số file (`Discrete Root.cpp`, `nCk.cpp`, `Poly.cpp`, `Pollard Rho.cpp`) còn thiếu định nghĩa hàm phụ (`powmod`, `inverse`, `mulmod`, `mul_truncate`...) — nhớ tự viết kèm khi sử dụng trong phòng thi.

| File | Công dụng & Khi nào dùng | Cách dùng & Lưu ý quan trọng |
| :--- | :--- | :--- |
| **`Burnside Lemma.tex`** | Định lý Burnside đếm số cấu hình phân biệt dưới nhóm phép biến đổi đối xứng $G$ (xoay vòng cổ, lật lưới...). | Đáp án $= \frac{1}{\lvert G \rvert} \sum_{g \in G} \lvert \text{Fix}(g) \rvert$. |
| **`CRT.cpp`** | Định lý số dư Trung Hoa (CRT) giải hệ $x \equiv r_i \pmod{m_i}$ kể cả khi $m_i$ không nguyên tố cùng nhau. | `auto [r, mod] = crt(rs, ms);` (trả `{-1, 0}` nếu vô nghiệm). **Phải đổi sang `long long` + `__int128`** để tránh tràn số. |
| **`Discrete Log.cpp`** | Baby-Step Giant-Step (BSGS) tìm $x$ nhỏ nhất sao cho $a^x \equiv b \pmod m$ trong $O(\sqrt{m})$, yêu cầu $\gcd(a, m) = 1$. | `discrete_log(a, b, m)` (`-1` nếu vô nghiệm). **Phải thêm `1LL *`** ở các phép nhân `% m`. |
| **`Discrete Root.cpp`** | Tìm căn nguyên thủy `generator(p)` và giải phương trình $x^k \equiv a \pmod n$ ($n$ nguyên tố) bằng BSGS. | **Cảnh báo:** Dòng 5 của `generator(p)` đang có `// TODO` phân tích thừa số `phi = p - 1` — bắt buộc phải tự viết vòng phân tích `phi` mới dùng được! |
| **`FFT.cpp`** | Fast Fourier Transform dùng `complex<double>` nhân đa thức hệ số thực/nguyên nhỏ trong $O(N \log N)$. | Nhớ gọi `init_fft()` trước. **Cảnh báo:** `N = 1 << 17` (131.072) — nếu tích 2 đa thức dài hơn $2^{17}$ (rất hay gặp khi bậc $10^5$) bắt buộc nâng `N = 1 << 19` hoặc `1 << 20`, nếu không sẽ WA âm thầm! |
| **`Fibonacci Identity.tex`** | 10 đẳng thức Fibonacci quan trọng (tổng, tổng chẵn, tổng bình phương, Catalan, Vajda, d'Ocagne, $\gcd(F_m, F_n) = F_{\gcd(m,n)}$). | Dùng để rút gọn công thức bài toán Toán/Số học. |
| **`Fibonacci.cpp`** | Fast Doubling tính cặp $(F_n, F_{n+1})$ trong $O(\log n)$. | Đổi sang `long long` và bổ sung `% MOD` (chú ý `(2*b - a + MOD) % MOD`). |
| **`Floor Sum.cpp`** | Tính tổng $\sum_{i=0}^{n} \lfloor \frac{ai + b}{c} \rfloor$ trong $O(\log c)$ (thuật toán Euclid mở rộng — dùng cho đếm điểm nguyên dưới đoạn thẳng, bài số học). | Yêu cầu $a, b \ge 0, c > 0$. **Phải đổi tất cả sang `long long` / `__int128`**. |
| **`Gaussian Elimination.cpp`** | Khử Gauss-Jordan giải hệ phương trình tuyến tính trên số thực `double` ($O(N^2 M)$). | `gauss(a, ans)` trả `0` (vô nghiệm), `1` (nghiệm duy nhất), `INF` (vô số nghiệm). Cần định nghĩa `EPS`, `INF`. |
| **`GCD.cpp`** | Euclid mở rộng `ext_gcd(a, b, x, y)` tìm $ax + by = \gcd(a, b)$ và tìm nghịch đảo modulo tổng quát. | Nên đổi sang `long long` khi dùng chung với CRT. |
| **`Generate all floor.cpp`** | Vòng lặp Harmonic Lemma duyệt toàn bộ $O(\sqrt{n})$ giá trị phân biệt của $\lfloor n / i \rfloor$. | Đoạn có cùng thương `q = n / l` là `[l, n / q]`. |
| **`Generating Function.tex`** | Công thức liên hệ hàm sinh xác suất $P(x)$ với kỳ vọng $\mu = P'(1)/P(1)$ và phương sai $\sigma^2 = (\ln P)'(1) + (\ln P)''(1)$. | Rất tiện khi bài yêu cầu tính kỳ vọng/phương sai của phân phối tổ hợp. |
| **`Gray code.cpp`** | Chuyển đổi hai chiều giữa số nhị phân $n$ và mã Gray (`g(n)` và `rev_g(g)` — 2 số liên tiếp khác nhau đúng 1 bit). | Dùng cho các bài Constructive trên bit/lưới/chu trình Hamilton siêu lập phương. |
| **`Lagrange Interpolation.tex`** | Công thức nội suy đa thức Lagrange tổng quát và trường hợp điểm liên tiếp $0..n$ tính trong $O(n)$ bằng prefix/suffix product + giai thừa. | Dùng cho bài tính tổng lũy thừa $\sum i^k$ hoặc DP có nghiệm là đa thức bậc $d$. |
| **`Mobius.cpp`** | Tính hàm Mobius $\mu(1..N)$ trong $O(N \log N)$ để làm công thức nghịch đảo Mobius $\sum_{d \mid n} \mu(d) = [n=1]$. | Nhớ khởi tạo mảng `mu[] = 0` trước. |
| **`Multiplicative Function.cpp`** | Sàng tuyến tính $O(N)$ cho **hàm nhân tính bất kỳ** $f(ab) = f(a)f(b)$ ($\gcd(a,b)=1$). | Thay `f[i] = f_pk(i, 1)` và cài hàm `f_pk(p, k)` trả về $f(p^k)$. Nếu $N > 10^7$, dùng `1LL * i * pr[j] < N`. |
| **`nCk Identity.tex`** | 4 đẳng thức tổ hợp cốt lõi: tổng đan dấu, Hockey-stick (2 dạng), và tích chập Vandermonde. | Rất hay dùng để hạ bậc vòng lặp $O(N^2) \to O(N)$ hoặc $O(1)$. |
| **`nCk.cpp`** | Tính $\binom{n}{k} \bmod m$ với **modulo $m$ bất kỳ** (kể cả hợp số) bằng Lucas + Định lý Granville cho $p^e$ + CRT. | **Cảnh báo:** Cần tự cài thêm `build_fact`, `factorial_p_exp`, `inverse`, `powmod`, kiểm tra `k < 0` hoặc `k > n`, và dùng `long long` trong các phép nhân. |
| **`NTT.cpp`** | Number Theoretic Transform mod `998244353` (`ROOT = 3`) nhân đa thức chính xác không sai số trong $O(N \log N)$. | **Phải thêm `1LL *`** ở các dòng nhân `% MOD` và định nghĩa `powmod`, `add`, `sub`, `inverse`. |
| **`Online NTT.cpp`** | CDQ Divide & Conquer + NTT giải công thức truy hồi kiểu tích chập $f_i = c_i + \sum_{j=0}^{i-1} f_j r_{i-j}$ trong $O(N \log^2 N)$. | Gọi `cdq(0, n)` (nửa mở `[l, R)`). Chú ý kiểm tra `i - l < (int)prod.size()` nếu `multiply` có cắt số 0 cuối. |
| **`Packed FFT.tex`** | Kỹ thuật đóng gói 2 đa thức thực $A, B$ vào 1 đa thức phức $C = A + iB$ để tính FFT của cả hai chỉ trong 1 lần gọi (giảm gần 2x thời gian). | Chỉ số $n - k$ hiểu theo modulo $n$ (với $k=0$ là $\overline{\hat{C}_0}$). |
| **`Pollard Rho.cpp`** | Kiểm tra nguyên tố tất định Miller-Rabin cho mọi số 64-bit (`is_prime`) + Phân tích thừa số nguyên tố $n \le 10^{18}$ trong $O(n^{1/4})$ (`factorize`). | Tự định nghĩa thêm `ull`, `mulmod` (dùng `__uint128_t`), `modpow` và biến `rng`. |
| **`Poly.cpp`** | Các phép toán đa thức nâng cao mod $998244353$: nghịch đảo (`invert_poly`), logarit (`log_poly`), mũ (`exp_poly`), lũy thừa (`pow_poly`, `pow_dn`), chia lấy dư (`div_mod`). | **Cảnh báo:** Cần cài đủ 6 hàm tiện ích khai báo ở đầu (`mul_truncate`, `mul_xk`, `div_xk`, `mod_xk`, `derivative`, `integral`) và thêm `1LL *` trong `pow_dn`. `div_mod` hiện là $O(NM)$. |
| **`Prime Counting.cpp`** | Thuật toán Lehmer đếm số lượng số nguyên tố $\pi(n)$ cho $n \le 10^{11}$ trong ~0.1–0.2s. | Gọi `gen()` 1 lần duy nhất rồi gọi `lehmer(n)`. **Cảnh báo RAM:** Mảng tĩnh chiếm **~195 MB** (nếu ML = 256MB hoặc 128MB, hãy giảm `N = 5e6`, `MAXP = 6`, `MAXM = 30030`). |
| **`Stirling Approximation.cpp`** | Công thức xấp xỉ Stirling $n! \approx \sqrt{2\pi n}(n/e)^n$ (hữu ích khi ước lượng $\log(n!)$ hoặc số chữ số của $n!$). | Dùng `lgamma(n + 1)` trong C++ nếu cần $\ln(n!)$ chính xác tuyệt đối. |
| **`Walsh Hadamard Characters.tex`** | Định nghĩa hàm đặc trưng $\chi_s(x) = (-1)^{\operatorname{popcount}(s \text{ AND } x)}$ của biến đổi Walsh-Hadamard (XOR). | Cơ sở lý thuyết cho bài đếm bitwise / biến đổi XOR trên vector. |
| **`Walsh Hadamard FFT.cpp`** | Fast Walsh-Hadamard Transform (FWHT) tính tích chập **OR**, **AND**, **XOR** của 2 mảng độ dài $2^k$ trong $O(N \log N)$. | `walsh_transform(a, n, XOR); walsh_transform(b, n, XOR);` -> nhân từng phần tử -> `inverse_walsh_transform(c, n, XOR)`. Nếu làm theo `% MOD`, thay `/ 2` ở dòng 10 bằng `* inv2 % MOD`. |

---

## 8. String (8 files)

| File | Công dụng & Khi nào dùng | Cách dùng & Lưu ý quan trọng |
| :--- | :--- | :--- |
| **`Aho.cpp`** | Aho-Corasick Automaton: tìm kiếm **nhiều xâu mẫu** đồng thời trên văn bản trong $O(\sum \lvert P_i \rvert + \lvert T \rvert)$ hoặc làm DP trên Automaton tránh tập xâu cấm. | **Lưu ý cực quan trọng:** Dòng 2 mặc định `first = 'A'` (chữ HOA) — **nhớ đổi thành `'a'`** nếu đề cho chữ thường! `ac.find(word)` trả về mẫu dài nhất khớp tại mỗi vị trí; `ac.findAll(pat, word)` trả về mọi vị trí xuất hiện. |
| **`Hashing.cpp`** | Double Rolling Hash với 2 modulo nguyên tố (`1e9+7`, `1e9+9`) và base sinh ngẫu nhiên (`mt19937_64`), trả mã hash 64-bit ghép cặp. | **0-indexed nửa mở `[l, r)`:** `PolyHash ph(s); uint64_t h = ph.get(l, r);` (hash của `s[l..r-1]`). |
| **`KMP.cpp`** | Gồm 3 công cụ: hàm tiền tố KMP (`pi`), **KMP Automaton** (`kmp_automaton` an toàn trạng thái `0..n` kể cả sau khi khớp đủ mẫu, dùng cho DP trên xâu), tìm mọi vị trí khớp (`match`), và **Z-function** (`z_func`: `z[i] = LCP(s, s[i..])`). | `auto aut = kmp_automaton(pat);` (chữ thường `'a'..'z'`, chuyển trạng thái `st = aut[st][c - 'a']`). `auto z = z_func(s);`. |
| **`Manacher.cpp`** | Tìm bán kính của mọi xâu con đối xứng (chẵn & lẻ) trong $O(N)$. | `auto p = manacher(s);` — kiểm tra nhanh `s[l..r]` có phải palindrome: `len = r - l + 1; (len & 1 ? p[1][(l+r)/2]*2+1 : p[0][(l+r+1)/2]*2) >= len`. |
| **`minimal string rotation.cc`** | Tìm vị trí bắt đầu của phép xoay vòng có **thứ tự từ điển nhỏ nhất** trong $O(N)$. | `int k = minRotation(s); rotate(s.begin(), s.begin() + k, s.end());`. |
| **`PalindromicTree.cpp`** | Cây Palindrome (Eertree) quản lý toàn bộ xâu con đối xứng phân biệt trong $O(N)$ (chữ thường `'a'..'z'`). | `Eertree et(s); et.calc_occ();`. Số palindrome phân biệt = `et.sz - 2`. Mỗi node `i` từ `2..sz-1` có độ dài `len[i]`, tổng số lần xuất hiện `occ[i]`, số palindrome hậu tố `num[i]`. |
| **`suffix automaton.cc`** | Suffix Automaton (`struct SAM`): nhận diện mọi xâu con, duy trì **online số lượng xâu con phân biệt** (`tot_sub`) trong $O(N \log \Sigma)$. | `SAM sam(n); for (char c : s) sam.extend(c);`. Nếu alphabet nhỏ (`'a'..'z'`) và $N \ge 2\cdot 10^5$, đổi `map<int,int> nxt` sang `array<int,26>` để chạy $O(N)$ chuẩn. |
| **`SuffixArray.cpp`** | Xây dựng **Suffix Array** và mảng **Kasai LCP** trong $O(N \log N)$. | `SuffixArray sa(s);`. `sa.sa[0] = n` (hậu tố rỗng), `sa.sa[1..n]` là các hậu tố tăng dần, `sa.lcp[i] = LCP(sa[i], sa[i-1])`. Số xâu con phân biệt $= \frac{n(n+1)}{2} - \sum \text{lcp}[i]$. Kết hợp `SparseTable` trên `lcp` để hỏi `LCP(i, j)` trong $O(1)$. |

---

## 9. Meta ICPC Việt Nam (2021–2026) & Checklist ngày thi Regional Đà Nẵng

### Tóm tắt Meta ra đề (Regional 2021–2025 + National & APAC 2026)

- **Hình học (5/5 năm Regional, 1–2 bài/đề + National 2026 B):** Hay kết hợp Binary Search (2024 A), Sweep Line + SegTree + DSU (2025 C), Range DP (2025 H), Convex Hull / LCT (2023 A, E).
- **Toán, Số học, Tổ hợp, Hàm sinh / NTT (5/5 năm, 2–4 bài/đề + National 2026 E, G):** Tần suất cao nhất ở nhóm bài phân loại huy chương — đặc biệt chú ý kiểm tra tràn 32-bit `int` khi dùng các file trong `Math/`.
- **Interactive & Game Theory (5/6 mùa: 2021 G, 2022 I, 2023 D/M, 2024 E/M, 2025 G/L, National 2026 F, APAC 2026 B):** Đọc ngay `Magic/GameTheoryAndTips.tex` (đã có đủ Sprague-Grundy, Misère Nim, Staircase Nim, Green Hackenbush trên cây).
- **Constructive + Đồ thị / Cây / Luồng (bùng nổ 2023–2026):** Rất hay gặp cặp MST + DSU + Tree (`KruskalTree.cpp`, `DSUonTree.cpp`, `HLD.cpp`), Parity/Bicoloring (`PotentialDSU.cpp`, `TwoSAT.cpp`, `Biconnected.cpp`), đường đi Euler (`EulerianPath.cpp`) và Luồng/MCMF (`MaxFlowMinCost.cpp`, `GraphTheorems.tex`).
- **Xâu & Hậu tố (2023 H, 2024 H, 2025 F, National 2026 K, APAC 2026 A):** Đã phủ đủ Rolling Hash, KMP Automaton, Z-function, Suffix Array + LCP, SAM, Manacher, Eertree, Aho-Corasick.

### Checklist trước & trong ngày thi

1. **Buổi thi thử (Practice Session):**
   - Nộp thử 1 bài bật `#pragma GCC target("avx2,bmi2...")` xem máy chấm có bị `SIGILL` không.
   - Kiểm tra phiên bản GCC (C++17/C++20), giới hạn stack (Linux ICPC thường unlimited hoặc bằng Memory Limit).
2. **Khi chia việc đọc đề (5 tiếng, 13 bài A–M):**
   - Gặp bài **Interactive**: tuyệt đối tắt `FastIO` (hoặc gọi `FastIO::flush()`), dùng `cout << ... << endl;` hoặc `cout.flush()`, nhớ đọc kết quả chấm và thoát ngay nếu judge trả `-1`.
   - Gặp bài **Geometry**: cẩn thận sai số `EPS`, ưu tiên tọa độ nguyên nếu có thể, tuyệt đối không bật `fast-math`.
   - Gặp bài **Math / NTT / CRT**: kiểm tra lại toàn bộ phép nhân xem đã có `1LL *` hoặc `long long` chưa.
   - Nếu đồng đội chỉnh sửa thêm `Math/` hoặc `Geometry/` bị vượt 25 trang: xóa [`src/Graph/Flow/MaxFlowFast.cpp`](src/Graph/Flow/MaxFlowFast.cpp) (112 dòng, đã có `Dinic.cpp`) hoặc [`src/Geometry/Count Sub Convex.cpp`](src/Geometry/Count%20Sub%20Convex.cpp) (78 dòng) để lấy lại ngay ~2–3 cột.
