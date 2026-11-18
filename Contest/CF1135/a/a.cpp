#include <stdio.h>
int T, n;
int main() {
    scanf("%d", &T);
    while (T--) {
        scanf("%d", &n);
        if (n < 4) {
            puts("-1");
            continue;
        }
        for (int i = 1; i <= n; i++) {
            if (i == 1)
                printf("4 ");
            else if (i == 4)
                printf("1 ");
            else
                printf("%d ", i);
        }
        puts("");
    }
    return 0;
}