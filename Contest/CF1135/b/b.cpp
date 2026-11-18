#include <cstdio>
#include <stdio.h>
#include <utility>
#define maxn 200007

int T;
int c0 = 0, c1 = 0, n, k;

void rd() {
    char c = 'a';
    do {
        c = getchar();
    } while (c != '0' and c != '1');
    if (c == '0')
        c0++;
    else
        c1++;
}

typedef long long i64;

i64 mul(i64 x) { return x * (x + 1) / 2; }
i64 cnt(i64 x) { return mul(x) + mul(n - x); }

int main() {
    scanf("%d", &T);
    while (T--) {
        scanf("%d%d", &n, &k);
        c0 = 0, c1 = 0;

        for (int i = 1; i <= n; i++)
            rd();

        if (c0 < c1)
            std::swap(c0, c1);

        if (c1 <= k) {
            printf("%lld\n", cnt(n) + 1);
        } else {
            printf("%lld\n", cnt(c1 - k) + 1);
        }
    }
    return 0;
}