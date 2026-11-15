#include <iostream>
#include <map>
#include <stdio.h>
#include <string>
#include <vector>
typedef long long i64;
typedef __int128 i128;

#define maxn 200007

int T;
int n, m, k;

inline int max(int a, int b) { return a > b ? a : b; }
inline int min(int a, int b) { return a < b ? a : b; }

int main() {
    scanf("%d", &T);
    while (T--) {
        scanf("%d%d%d", &n, &m, &k);
        printf("%d\n", min(n, (k + m - 1) / m));
    }
    return 0;
}