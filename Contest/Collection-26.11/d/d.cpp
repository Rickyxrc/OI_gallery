#include <stdio.h>
#define maxn 1000007

typedef long long i64;
typedef __int128 i128;

i64 f[maxn], s[maxn], rs[maxn];
int xs[maxn], ps[maxn], cs[maxn];
int n;

i128 px[maxn], py[maxn];
int qed, qfr;

// return y1/x1 > y2/x2  (x1, x2 > 0)
bool slope_greater(i128 y1, i128 x1, i128 y2, i128 x2) {
    return y1 * x2 > y2 * x1;
}

i64 min(i64 a, i64 b) { return a < b ? a : b; }

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
        scanf("%d%d%d", xs + i, ps + i, cs + i);

    for (int i = 1; i <= n; i++)
        s[i] = ps[i] + s[i - 1], rs[i] = xs[i] * ps[i] + rs[i - 1];

    px[qed] = 0;
    py[qed] = 0;
    qed++;

    f[1] = cs[1];
    px[qed] = s[1];
    py[qed] = rs[1] + f[1];
    qed++;

    for (int i = 2; i <= n; i++) {
        int k = xs[i];

        // qed-1 means the last value of the queue.
        // here we rep the slope as the slope of p (i, i+1)
        // trick, set last to inf
        py[qed] = (i128)1 << 100;
        px[qed] = px[qed - 1] + 1;

        int l = qfr, r = qed - 1;

        while (r - l > 0) {
            int mid = (l + r) >> 1;
            if (slope_greater(py[mid + 1] - py[mid], px[mid + 1] - px[mid], k,
                              1))
                r = mid;
            else
                l = mid + 1;
        }

        i128 b = py[l] - (i128)k * px[l];
        f[i] = b + (i128)xs[i] * s[i] - rs[i] + cs[i];

        i128 x = s[i];
        i128 y = rs[i] + f[i];
        // printf("at %d: (%lld, %lld)\n", i, (i64)x, (i64)y);

        // pop
        while (qed - qfr >= 2 and
               not slope_greater(y - py[qed - 1], x - px[qed - 1],
                                 py[qed - 1] - py[qed - 2],
                                 px[qed - 1] - px[qed - 2]))
            qed--;

        // push_back
        px[qed] = x;
        py[qed] = y;
        qed++;
    }

    i64 ans = f[n];

    int x = n;
    while (ps[x] == 0)
        x--, ans = min(ans, f[x]);

    printf("%lld", ans);

    return 0;
}