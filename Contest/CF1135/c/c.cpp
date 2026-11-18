#include <map>
#include <stdio.h>

const int mod = 1000000007;
int pow(int x, int a) {
    if (a == 0)
        return 1;
    int ans = pow(x, a >> 1);
    if (a & 1)
        return 1ll * ans * ans % mod * x % mod;
    return 1ll * ans * ans % mod;
}

int T, n, u, v, ans = 0;
std::map<int, int> m;

int main() {
    scanf("%d", &T);
    while (T--) {
        m.clear();
        ans = 1;

        scanf("%d", &n);
        for (int i = 1; i <= n; i++)
            scanf("%d", &u), m[u]++;

        int bef = 0;
        for (auto it = m.rbegin(); it != m.rend(); it++) {
            auto [u, v] = *it;
            if (v >= 2) {
                // printf("dup, counted 1\n");
                break;
            }

            // printf("counted %d * %d\n", pow(u - 1, bef + 1), 1);
            ans = (ans + 1ll * pow(u - 1, bef + 1) % mod) % mod;
            bef++;
        }

        printf("%d\n", ans);
    }
    return 0;
}