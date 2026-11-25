#include <algorithm>
#include <functional>
#include <stdio.h>
#define maxn 200007

typedef long long i64;
typedef std::pair<i64, i64> pii;

int n;

pii li[maxn];

inline i64 ceildiv(i64 a, i64 b) {
    if (a >= 0)
        return (a + b - 1) / b;
    return a / b;
}

// a + bk <= x [kmin, kmax]
pii cal_range(pii p, i64 x) {
    i64 a = p.first, b = p.second, L, R;
    if (b == 0) {
        if (a > x)
            return {1, -1};
        L = 1, R = n;
    } else if (b > 0) {
        L = 1;
        R = (x - a) / b;
    } else {
        i64 c = -b;
        L = ceildiv(a - x, c);
        R = n;
    }

    if (L < 1)
        L = 1;
    if (R > n)
        R = n;
    return {L, R};
}

pii iv[maxn];
bool check(i64 x) {
    for (int i = 1; i <= n; i++) {
        iv[i] = cal_range(li[i], x);
        if (iv[i].first > iv[i].second)
            return false;
    }

    std::sort(iv + 1, iv + n + 1, std::greater<pii>());

    for (int k = 0; k < n; k++) {
        i64 i = n - k;
        if (i < iv[k + 1].first or i > iv[k + 1].second)
            return false;
    }
    return true;
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
        scanf("%lld%lld", &li[i].first, &li[i].second);

    i64 l = -(1ll << 60), r = (1ll << 60);
    while (l < r) {
        i64 mid = l + (r - l) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }
    printf("%lld\n", l);
    return 0;
}
