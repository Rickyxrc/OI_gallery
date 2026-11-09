#include <stdio.h>
const int maxn = 20;
const int L = (1 << maxn) + 7;

typedef long long i64;
i64 f[L], s[L], A[maxn + 7];
int n, m;
i64 sum, k;

inline i64 min(i64 a, i64 b) { return a < b ? a : b; }

int main() {
    scanf("%d%d", &n, &m);

    for (int i = 0; i < (1 << n); i++)
        f[i] = (1ll << 62);
    f[0] = 0;

    for (int i = 0; i < n; i++)
        scanf("%lld", &s[1 << i]), sum += s[1 << i];
    k = sum / m;

    for (int i = 0; i < n; i++)
        f[1 << i] = (s[1 << i] - 1) / k, s[1 << i] %= k;

    for (int i = 1; i < (1 << n); i++)
        for (int j = 0; j < n; j++)
            if ((i & (1 << j)) == 0) {
                s[i | (1 << j)] = s[i] + s[(1 << j)];
                if (s[i] + s[1 << j] > k) {
                    s[i | (1 << j)] -= k;
                    f[i | (1 << j)] =
                        min(f[i | (1 << j)], f[i] + f[1 << j] + 1);
                } else {
                    if (s[i] + s[1 << j] == k)
                        s[i | (1 << j)] = 0;
                    f[i | (1 << j)] = min(f[i | (1 << j)], f[i] + f[1 << j]);
                }
            }

    printf("%lld\n", f[(1 << n) - 1]);

    return 0;
}