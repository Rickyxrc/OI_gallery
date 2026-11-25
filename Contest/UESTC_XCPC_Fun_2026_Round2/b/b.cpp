#include <stdio.h>

typedef long long i64;

#define maxn 200007
int n;
i64 li[maxn], k, f = 1, v;
int T;
int main() {
    scanf("%d", &T);
    while (T--) {
        f = 1;

        scanf("%d%lld", &n, &k);
        for (int i = 1; i <= n; i++)
            scanf("%lld", li + i);

        for (int i = 1; i <= n; i++) {
            scanf("%lld", &v);
            int delta = v - li[i];
            if ((k + delta) % 2 != 0)
                f = 0;
            else {
                int x = (k + delta) / 2;
                if (x < 0 or x > k)
                    f = 0;
            }
        }

        if (f)
            puts("YES");
        else
            puts("NO");
    }
    return 0;
}