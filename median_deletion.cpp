#include <algorithm>
#include <iostream>
#include <memory>

using namespace std;

struct SegTree {
    int n;
    unique_ptr<int[]> mn, mx;

    void init(const int* a, int size) {
        n = size;
        mn.reset(new int[2 * n]);
        mx.reset(new int[2 * n]);
        for (int i = 0; i < n; ++i) {
            mn[n + i] = mx[n + i] = a[i];
        }
        for (int i = n - 1; i >= 1; --i) {
            mn[i] = min(mn[2 * i], mn[2 * i + 1]);
            mx[i] = max(mx[2 * i], mx[2 * i + 1]);
        }
    }

    int qmin(int l, int r) const {
        if (l > r) return n + 1;
        int res = n + 1;
        for (l += n, r += n + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res = min(res, mn[l++]);
            if (r & 1) res = min(res, mn[--r]);
        }
        return res;
    }

    int qmax(int l, int r) const {
        if (l > r) return -1;
        int res = -1;
        for (l += n, r += n + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res = max(res, mx[l++]);
            if (r & 1) res = max(res, mx[--r]);
        }
        return res;
    }
};

void build_suffix_minmax(const int* a, int n, int* smin, int* smin_idx,
                         int* smax, int* smax_idx) {
    smin[n - 1] = smax[n - 1] = a[n - 1];
    smin_idx[n - 1] = smax_idx[n - 1] = n - 1;
    for (int i = n - 2; i >= 0; --i) {
        if (a[i] < smin[i + 1]) {
            smin[i] = a[i];
            smin_idx[i] = i;
        } else {
            smin[i] = smin[i + 1];
            smin_idx[i] = smin_idx[i + 1];
        }
        if (a[i] > smax[i + 1]) {
            smax[i] = a[i];
            smax_idx[i] = i;
        } else {
            smax[i] = smax[i + 1];
            smax_idx[i] = smax_idx[i + 1];
        }
    }
}

void solve_case2_suffix(const int* a, int n, int posn, const SegTree& seg,
                        const int* smin, const int* smin_idx,
                        const int* smax, const int* smax_idx,
                        int* ans) {
    int s_min = n + 1, idx_smin = -1;
    for (int i = posn + 1; i < n; ++i) {
        if (i == n - 1) {
            ans[i] = 3;
        } else {
            int x = a[i];
            int mR = smin[i + 1], idx_mR = smin_idx[i + 1];
            int MR = smax[i + 1], idx_MR = smax_idx[i + 1];
            bool hasS_R = (mR < x);
            bool hasB_R = (MR > x);

            if (!hasS_R) {
                ans[i] = 3;
            } else if (!hasB_R) {
                ans[i] = (s_min < mR) ? 3 : 4;
            } else if (idx_mR < idx_MR) {
                ans[i] = (s_min < mR) ? 3 : 5;
            } else if (s_min >= mR) {
                ans[i] = 4;
            } else {
                int max_after = seg.qmax(idx_smin + 1, i - 1);
                ans[i] = (max_after > MR) ? 3 : 4;
            }
        }
        if (a[i] < s_min) {
            s_min = a[i];
            idx_smin = i;
        }
    }
}

void solve() {
    int n;
    cin >> n;
    unique_ptr<int[]> p(new int[n]), ans(new int[n]);
    for (int i = 0; i < n; ++i) {
        cin >> p[i];
    }

    if (n == 1) {
        cout << "1\n";
        return;
    }

    int pos1 = -1, posn = -1;
    for (int i = 0; i < n; ++i) {
        if (p[i] == 1) pos1 = i;
        if (p[i] == n) posn = i;
    }

    bool rev = false;
    if (pos1 > posn) {
        rev = true;
        reverse(p.get(), p.get() + n);
        pos1 = n - 1 - pos1;
        posn = n - 1 - posn;
    }

    ans[pos1] = 2;
    ans[posn] = 2;

    unique_ptr<int[]> pmax(new int[n]), pmax_idx(new int[n]);
    unique_ptr<int[]> smin(new int[n]), smin_idx(new int[n]);
    unique_ptr<int[]> smax(new int[n]), smax_idx(new int[n]);

    pmax[0] = p[0];
    pmax_idx[0] = 0;
    for (int i = 1; i < n; ++i) {
        if (p[i] > pmax[i - 1]) {
            pmax[i] = p[i];
            pmax_idx[i] = i;
        } else {
            pmax[i] = pmax[i - 1];
            pmax_idx[i] = pmax_idx[i - 1];
        }
    }
    build_suffix_minmax(p.get(), n, smin.get(), smin_idx.get(), smax.get(), smax_idx.get());

    SegTree seg;
    seg.init(p.get(), n);

    for (int i = pos1 + 1; i < posn; ++i) {
        int x = p[i];
        int ML = pmax[i - 1], idx_ML = pmax_idx[i - 1];
        int mR = smin[i + 1], idx_mR = smin_idx[i + 1];
        bool hasB_L = (ML > x);
        bool hasS_R = (mR < x);
        bool l_ok = (pos1 < idx_ML);
        bool r_ok = (idx_mR < posn);

        if (!hasB_L && !hasS_R) {
            ans[i] = 3;
        } else if (!hasB_L && hasS_R) {
            ans[i] = r_ok ? 3 : 4;
        } else if (hasB_L && !hasS_R) {
            ans[i] = l_ok ? 3 : 4;
        } else if (!l_ok && !r_ok) {
            ans[i] = 5;
        } else if (l_ok != r_ok) {
            ans[i] = 4;
        } else {
            bool ok = (seg.qmax(i + 1, idx_mR - 1) > ML) ||
                      (seg.qmin(idx_ML + 1, i - 1) < mR);
            ans[i] = ok ? 3 : 5;
        }
    }

    solve_case2_suffix(p.get(), n, posn, seg, smin.get(), smin_idx.get(),
                       smax.get(), smax_idx.get(), ans.get());

    if (pos1 > 0) {
        unique_ptr<int[]> q(new int[n]), ans_q(new int[n]);
        for (int j = 0; j < n; ++j) {
            q[j] = n + 1 - p[n - 1 - j];
        }
        int posn_q = n - 1 - pos1;
        build_suffix_minmax(q.get(), n, smin.get(), smin_idx.get(), smax.get(), smax_idx.get());
        seg.init(q.get(), n);
        solve_case2_suffix(q.get(), n, posn_q, seg, smin.get(), smin_idx.get(),
                           smax.get(), smax_idx.get(), ans_q.get());
        for (int i = 0; i < pos1; ++i) {
            ans[i] = ans_q[n - 1 - i];
        }
    }

    if (rev) {
        reverse(ans.get(), ans.get() + n);
    }

    for (int i = 0; i < n; ++i) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    return 0;
}