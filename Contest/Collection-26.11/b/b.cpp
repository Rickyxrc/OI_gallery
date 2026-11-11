#include <stdio.h>
#include <vector>
#define maxn 307

int f[maxn][maxn], v[maxn];
std::vector<int> edge[maxn], roots;
int n, k, fa;

void dfs(int index) {
    f[index][1] = v[index];

    for (auto t : edge[index]) {
        dfs(t);
        for (int v = k; v >= 1; v--)
            for (int v1 = 1; v1 <= v; v1++) {
                f[index][v] =
                    std::max(f[index][v], f[index][v1] + f[t][v - v1]);
            }

        for (int i = 1; i <= k; i++)
            f[index][i] = std::max(f[index][i], f[index][i - 1]);
    }
}

int main() {
    scanf("%d%d", &n, &k);
    k++;

    for (int i = 1; i <= n; i++) {
        scanf("%d%d", &fa, v + i);
        edge[fa].push_back(i);
    }

    dfs(0);

    printf("%d", f[0][k]);
    return 0;
}