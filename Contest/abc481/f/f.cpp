#include <array>
#include <functional>
#include <queue>
#include <stdio.h>
#include <utility>
#include <vector>
#define maxn 200077

const int mod = 998244353;
typedef std::pair<int, int> pii;
int dis[maxn];

int n, m, u, v, w;
std::pair<int, int> last;

typedef std::array<int, 4> qobj;
std::priority_queue<qobj, std::vector<qobj>, std::greater<qobj>> q;

std::vector<pii> edge[maxn];
int rel[maxn], rank = 0;

int main() {
    scanf("%d%d", &n, &m);

    for (int i = 1; i <= m; i++)
        scanf("%d%d%d", &u, &v, &w), edge[u].push_back(std::make_pair(v, w));

    for (int i = 1; i <= n; i++)
        dis[i] = -1;
    dis[1] = 0;

    for (auto [v, c] : edge[1])
        q.push({0, c, v, c});

    while (not q.empty()) {
        auto [r, c, v, x] = q.top();
        q.pop();

        if (dis[v] != -1)
            continue;

        if (last != std::make_pair(r, c)) {
            rank++;
            last = {r, c};
        }

        dis[v] = x;
        for (auto [wd, wv] : edge[v])
            if (dis[wd] == -1)
                q.push({rank, wv, wd, int((1ll * x * 10 + wv) % mod)});
    }

    for (int i = 2; i <= n; i++)
        printf("%d\n", dis[i]);

    return 0;
}