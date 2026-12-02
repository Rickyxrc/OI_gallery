#include <bits/stdc++.h>
#include <set>
#include <stdio.h>

const int b = 30, M = (1 << b) - 1;
typedef long long i64;
#define maxn 100007

std::multiset<int> mt;
inline int min(int a, int b) { return a < b ? a : b; }
int ormin() {
    std::vector<i64> ve;
    int cnt = 0;
    for (auto x : mt) {
        ve.push_back(x);
        if (++cnt >= 40)
            break;
    }

    int mn = 2147483647;
    for (auto it1 = ve.begin(); it1 < ve.end(); it1++)
        for (auto it2 = it1 + 1; it2 < ve.end(); it2++) {
            mn = min(mn, (*it1) | (*it2));
        }

    return mn;
}

int li[maxn];
int n, q, x, v;
i64 s;

i64 max(i64 a, i64 b) { return a > b ? a : b; }
i64 sol() {
    i64 ans = s;
    if (n >= 2)
        ans = max(ans, (s + M - (*mt.begin())));
    if (n >= 3)
        ans = max(ans, s + 2ll * (M - ormin()));
    return ans;
}

int main() {
    scanf("%d%d", &n, &q);

    for (int i = 1; i <= n; i++)
        scanf("%d", li + i);

    for (int i = 1; i < n; i++)
        mt.insert(li[i] ^ li[i + 1]), s += li[i] ^ li[i + 1];

    printf("%lld\n", sol());
    for (int i = 1; i <= q; i++) {
        scanf("%d%d", &x, &v);

        if (x != 1)
            s -= li[x - 1] ^ li[x], mt.erase(mt.find(li[x - 1] ^ li[x]));
        if (x != n)
            s -= li[x] ^ li[x + 1], mt.erase(mt.find(li[x] ^ li[x + 1]));

        li[x] = v;

        if (x != 1)
            s += li[x - 1] ^ li[x], mt.insert(li[x - 1] ^ li[x]);
        if (x != n)
            s += li[x] ^ li[x + 1], mt.insert(li[x] ^ li[x + 1]);

        printf("%lld\n", sol());
    }

    return 0;
}