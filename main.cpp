#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) {
        return 0;
    }
    struct Item { int p, w; long long v; };
    vector<Item> items;
    items.reserve(n);
    for (int i = 0; i < n; ++i) {
        int p, w; long long v;
        cin >> p >> w >> v;
        items.push_back({p, w, v});
    }

    const long long NEG_INF = LLONG_MIN / 4;
    vector<long long> dp(m + 1, NEG_INF), ndp(m + 1, NEG_INF);
    dp[0] = 0;

    for (const auto &it : items) {
        int w = it.w;
        long long v = it.v;
        int c = it.p;
        // Handle zero weight safely: if weight is 0, we can take at most c items; if v>0, capacity doesn't change.
        if (w == 0) {
            long long add = max(0, c) * v; // if v negative, best is take 0
            for (int j = 0; j <= m; ++j) {
                if (dp[j] != NEG_INF) ndp[j] = max(dp[j], dp[j] + (v > 0 ? add : 0));
                else ndp[j] = dp[j];
            }
            dp.swap(ndp);
            fill(ndp.begin(), ndp.end(), NEG_INF);
            continue;
        }

        fill(ndp.begin(), ndp.end(), NEG_INF);
        for (int r = 0; r < w; ++r) {
            // collect indices j = r + t*w
            deque<pair<int, long long>> dq; // (t, value = g[t] - t*v)
            int t = 0;
            for (int j = r; j <= m; j += w, ++t) {
                long long g_t = dp[j];
                long long val = (g_t == NEG_INF) ? (LLONG_MIN / 4) : (g_t - (long long)t * v);
                while (!dq.empty() && dq.front().first < t - c) dq.pop_front();
                while (!dq.empty() && dq.back().second <= val) dq.pop_back();
                dq.emplace_back(t, val);
                long long best = dq.front().second;
                if (best > LLONG_MIN / 8) {
                    ndp[j] = best + (long long)t * v;
                }
            }
        }
        dp.swap(ndp);
    }

    long long ans = 0;
    for (int j = 0; j <= m; ++j) ans = max(ans, dp[j]);
    cout << ans << '\n';
    return 0;
}

