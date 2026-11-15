#include <iostream>
#include <map>
#include <stdio.h>
#include <string>
#include <vector>
typedef unsigned long long i64;
typedef __int128 i128;

#define maxn 200007

i64 li[maxn], si[maxn];

int n, q, l, r, p;
int main() {
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; i++)
        scanf("%lld", li + i), si[i] = li[i] + si[i - 1];

    // r-l -> max -> sum mod 2^p = 0!!!!!

    for (int i = 1; i <= q; i++) {
        scanf("%d%d%d", &l, &r, &p);
        if (r - l >= 20)
            puts("0");
        else {
            i128 m = 1, mod = (i128)1 << p;
            for (int i = l; i <= r; i++)
                for (int j = i; j <= r; j++) {
                    m = m * (si[j] - si[i - 1]) % mod;
                }

            printf("%d\n", (int)m);
        }
    }

    return 0;
}