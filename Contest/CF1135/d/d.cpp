#include <array>
#include <map>
#include <stdio.h>
#include <vector>
#define maxn 200007

const int mod = 1000000007;

int T, n, k, v, m, q, c0, u;
int li[maxn];
long long s[maxn], p[maxn];
int invs[maxn], fac[maxn], facinv[maxn], ans[maxn];

inline int C(int n, int m) {
    if (n < m)
        return 0;
    return 1ll * fac[n] * facinv[m] % mod * facinv[n - m] % mod;
}

std::vector<std::array<int, 3>> edge[maxn];
std::map<long long, int> mp; // FIX1: key 与 p[] 同类型

int main() {
    invs[1] = 1;
    fac[0] = 1;
    fac[1] = 1;
    facinv[0] = 1;
    facinv[1] = 1;
    for (int i = 2; i < maxn; i++)
        invs[i] = 1ll * (mod - mod / i) * invs[mod % i] % mod,
        fac[i] = 1ll * i * fac[i - 1] % mod,
        facinv[i] = 1ll * invs[i] * facinv[i - 1] % mod;

    scanf("%d", &T);
    while (T--) {
        scanf("%d%d%d", &n, &m, &q);

        mp.clear();
        for (int i = 1; i <= n; i++)
            edge[i].clear();

        for (int i = 1; i <= n; i++)
            scanf("%d", li + i);

        for (int i = 1; i <= n; i++)
            s[i] = (long long)li[i] - li[n - i + 1];

        for (int i = 1; i <= n; i++) {
            p[i] = s[i] + p[i - 1];
            mp[p[i]]++;
        }

        c0 = 0;
        for (int i = 1; i < n; i++)
            c0 += (p[i] == 0);

        for (int i = 1; i <= q; i++)
            ans[i] = c0;

        for (int i = 1; i <= q; i++) {
            scanf("%d%d", &u, &v);
            if (u == n - u + 1)
                continue;

            int l = u;
            int r = n - u + 1;
            if (l < r) {
                edge[l].push_back({-v, i, 1});
                edge[r].push_back({-v, i, -1});
            } else {
                edge[r].push_back({v, i, 1});
                edge[l].push_back({v, i, -1});
            }
        }

        for (int i = 1; i <= n; i++) {
            for (auto [val, id, f] : edge[i]) {
                ans[id] += mp[val] * f;
                ans[id] -= mp[0] * f;
            }

            mp[p[i]]--;
        }

        for (int i = 1; i <= q; i++)
            printf("%d\n", C(ans[i], m - 1));
    }
    return 0;
}
