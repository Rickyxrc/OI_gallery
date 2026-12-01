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

#define maxn 5007
mint invs[maxn], H[maxn];

int T, n, k;
int main() {
    invs[1] = 1, H[1] = 1;
    for (int i = 2; i < maxn; i++)
        invs[i] = mint(mod / i) * (-invs[mod % i]), H[i] = H[i - 1] + invs[i];

    scanf("%d", &T);
    for (int i = 1; i <= T; i++)
        scanf("%d%d", &n, &k), printf("%d\n", (H[k] + H[n - k + 1] - 1).x);
    return 0;
}