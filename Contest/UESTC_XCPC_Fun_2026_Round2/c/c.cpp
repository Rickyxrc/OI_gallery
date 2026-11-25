#include <algorithm>
#include <stdio.h>
#include <vector>

typedef long long i64;

#define maxn 200007
int n, m, u, v;
i64 li[maxn], lmin[maxn], rmin[maxn];
std::vector<std::pair<i64, i64>> ve;
int main() {
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++)
        scanf("%d%d", &u, &v), ve.push_back({u, v});
    std::sort(ve.begin(), ve.end());
    for (auto [i, v] : ve)
        li[i] = v;

    for (int i = 1; i <= n; i++)
        lmin[i] = rmin[i] = (1ll << 61);

    i64 minv = 1ll << 61;
    for (int i = 1; i <= n; i++) {
        minv++;
        if (minv > li[i])
            minv = li[i];

        lmin[i] = minv;
    }

    minv = 1ll << 61;
    for (int i = n; i >= 1; i--) {
        minv++;
        if (minv > li[i])
            minv = li[i];

        rmin[i] = minv;
    }

    i64 ans = 0;
    for (int i = 1; i <= n; i++)
        ans += li[i] - std::min(lmin[i], rmin[i]);

    printf("%lld", ans);

    return 0;
}