#include <deque>
#include <stdio.h>
using namespace std;

#define maxn 60007

typedef long long i64;
typedef __int128 i128;

int c[maxn];
i64 f[maxn], s[maxn];

// y_j = f[j] + s[j]^2 and k*x_j can both exceed 64 bits for the largest
// allowed C_i, so the hull coordinates and every cross product are i128.
i128 xs[maxn], ys[maxn];
int qfr, qed;

// return y1/x1 > y2/x2  (x1, x2 > 0)
bool slope_greater(i128 y1, i128 x1, i128 y2, i128 x2) {
    return y1 * x2 > y2 * x1;
}

deque<pair<pair<i64, i64>, int>> q;

int n, L, L_;
int main() {
    scanf("%d%d", &n, &L);
    L_ = L + 1;

    for (int i = 1; i <= n; i++)
        scanf("%d", c + i), s[i] = c[i] + s[i - 1];
    for (int i = 1; i <= n; i++)
        s[i] += i;

    // point 0: (s[0], f[0] + s[0]^2) = (0, 0)
    xs[qed] = 0;
    ys[qed] = 0;
    qed++;

    f[0] = 0;
    f[1] = 1ll * (c[1] - L) * (c[1] - L);

    xs[qed] = s[1];
    ys[qed] = (i128)f[1] + (i128)s[1] * s[1];
    qed++;

    for (int i = 2; i <= n; i++) {
        i64 k = 2 * (s[i] - L_);

        // qed-1 means the last value of the queue.
        // here we rep the slope as the slope of p (i, i+1)

        // trick, set last to inf
        ys[qed] = (i128)1 << 100;
        xs[qed] = xs[qed - 1] + 1;

        int l = qfr, r = qed - 1;
        while (r - l > 0) {
            int mid = (l + r) >> 1;
            if (slope_greater(ys[mid + 1] - ys[mid], xs[mid + 1] - xs[mid], k,
                              1))
                r = mid;
            else
                l = mid + 1;
        }
        i128 b = ys[l] - (i128)k * xs[l];
        f[i] = (i64)(b + (i128)(s[i] - L_) * (s[i] - L_));

        i128 x = s[i];
        i128 y = (i128)f[i] + (i128)s[i] * s[i];

        // pop
        while (qed - qfr >= 2 and
               not slope_greater(y - ys[qed - 1], x - xs[qed - 1],
                                 ys[qed - 1] - ys[qed - 2],
                                 xs[qed - 1] - xs[qed - 2]))
            qed--;

        // push_back
        xs[qed] = x;
        ys[qed] = y;
        qed++;
    }

    printf("%lld\n", f[n]);
    return 0;
}
