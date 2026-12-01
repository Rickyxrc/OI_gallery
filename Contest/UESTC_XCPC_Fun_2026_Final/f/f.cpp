#include <algorithm>
#include <stdio.h>

const int mod = 998244353;

struct mint {
    int x;
    mint(int v = 0) : x(v) {}
};

inline mint operator+(mint a, mint b) {
    int x = a.x + b.x;
    if (x >= mod)
        return x - mod;
    return x;
}
inline mint operator+=(mint &a, mint b) { return a = a + b; }

inline mint operator-(mint a) { return mod - a.x; }
inline mint operator-(mint a, mint b) { return a + (-b); }
inline mint operator*(mint a, mint b) { return 1ll * a.x * b.x % mod; }

mint pow(mint a, int x) {
    if (x == 0)
        return 1;

    mint b = pow(a, x >> 1);
    if (x & 1)
        return b * b * a;
    return b * b;
}
inline mint inv(mint a) { return pow(a, mod - 2); }
inline mint operator/(mint a, mint b) { return a * inv(b); }

#define maxn 1007
#define maxv 200007
mint f[maxn][maxn * 2], invs[maxv];

int n, c, m, p, a1, a2, a3, a4, a5;

// debug
void rationalize(mint x) {
    if (x.x == 0) {
        printf("0     ");
        return;
    }
    for (int i = 1; i < 10000; i++)
        if ((x * i).x <= 100000) {
            printf("%2d/%2d ", (x * i).x, i);
            return;
        }
    printf("?     ");
}

int main() {
    invs[1] = 1;
    for (int i = 2; i < maxv; i++)
        invs[i] = mint(mod / i) * (-invs[mod % i]);

    scanf("%d%d%d%d", &n, &c, &m, &p);
    scanf("%d%d%d%d%d", &a1, &a2, &a3, &a4, &a5);

    f[1][0] = 1;

    for (int i = 1; i <= n; i++) {
        for (int L = 0; L <= (2 * n); L++) {
            int W = std::min(p * L, a1);

            // inGod stat
            if ((m != 0) and ((i % (m + c) > c) or (i % (m + c) == 0)))
                // puts("inGod"),
                W = 0;
            int S = W + a2 + a3 + a4 + a5;

            // printf("%d, %d W=%d, S=%d\n", i, L, W.x, S.x);

            // W/S ignored.

            // a2/S
            if (L)
                f[i + 1][L - 1] += f[i][L] * a2 * invs[S];
            else
                f[i + 1][L] += f[i][L] * a2 * invs[S];

            // a3/S
            f[i + 1][L] += f[i][L] * a3 * invs[S];

            // a4/S
            f[i + 1][L + 1] += f[i][L] * a4 * invs[S];

            // a5/S
            f[i + 1][L + 2] += f[i][L] * a5 * invs[S];
        }

        // for (int L = 0; L <= (2 * n); L++)
        //     // printf("%d ", f[i][L].x);
        //     rationalize(f[i + 1][L]);
        // puts("");
    }

    mint ans = 0;
    for (int i = 0; i <= (2 * n); i++)
        ans += f[n + 1][i];

    // rationalize(ans);
    printf("%d", ans.x);
    return 0;
}