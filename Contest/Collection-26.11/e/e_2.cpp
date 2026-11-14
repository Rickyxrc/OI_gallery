#include <algorithm>
#include <stdio.h>
#include <vector>
#define maxn 800007

typedef long long i64;

std::vector<int> divs[maxn], edge[maxn];

void pre_run(int ul) {
    for (int i = 1; i < ul; i++)
        for (int j = i; j < ul; j += i)
            divs[j].push_back(i);
}

int prime[maxn], check[maxn], mu[maxn], cnt;

void ola_prime() {
    mu[1] = 1;
    for (int i = 2; i < maxn; i++) {
        if (!check[i]) {
            prime[++cnt] = i;
            mu[i] = -1;
        }
        for (int j = 1; j <= cnt && i * prime[j] < maxn; j++) {
            check[i * prime[j]] = 1;
            if (!(i % prime[j]))
                break;
            mu[i * prime[j]] = -mu[i];
        }
    }

    return;
}

int T;
int n, u, v;

i64 glob[maxn];
std::vector<int> glob_touched;

int cur[maxn];
i64 cur2[maxn];
std::vector<int> cur_touched;

int buckets[maxn];
std::vector<int> touched;
void divsum(int x) {
    for (auto d : divs[x]) {
        if (not buckets[d])
            touched.push_back(d);
        buckets[d]++;
    }
}

int vis[maxn], rev[maxn], size[maxn], rcnt;
std::vector<int> muls[maxn];
void dfs1(int index, int fa) {
    vis[++rcnt] = index;
    rev[index] = rcnt;
    size[index] = 1;

    for (auto d : divs[index])
        muls[d].push_back(rev[index]);

    for (auto v : edge[index])
        if (v != fa)
            dfs1(v, index), size[index] += size[v];
}

void dfs2(int index, int fa) {
    for (auto v : edge[index])
        if (v != fa)
            dfs2(v, index);

    cur_touched.push_back(1);
    cur[1] = 1, cur2[1] = 1;

    for (auto v : edge[index])
        if (v != fa) {
            auto lo = std::lower_bound(muls[index].begin(), muls[index].end(),
                                       rev[v]),
                 hi = std::upper_bound(muls[index].begin(), muls[index].end(),
                                       rev[v] + size[v] - 1);

            for (auto it = lo; it < hi; it++)
                divsum(vis[*it] / index);

            for (auto x : touched) {
                if (not cur[x])
                    cur_touched.push_back(x);
                cur[x] += buckets[x];
                cur2[x] += 1ll * buckets[x] * buckets[x];
                buckets[x] = 0;
            }
            touched.clear();
        }

    for (auto x : cur_touched) {
        i64 v = (1ll * cur[x] * cur[x] - cur2[x]) >> 1;
        if (v) {
            if (not glob[x])
                glob_touched.push_back(x);
            glob[x] += v;
        }
        cur[x] = 0;
        cur2[x] = 0;
    }
    cur_touched.clear();
}

int main() {
    pre_run(maxn);
    ola_prime();

    scanf("%d", &T);
    while (T--) {
        scanf("%d", &n);

        rcnt = 0;
        touched.clear();
        for (int i = 1; i <= n; i++)
            edge[i].clear(), muls[i].clear();

        for (int i = 1; i < n; i++)
            scanf("%d%d", &u, &v), edge[u].push_back(v), edge[v].push_back(u);

        dfs1(1, 0);
        dfs2(1, 0);

        i64 ans = 0;
        for (auto x : glob_touched) {
            ans += 1ll * mu[x] * glob[x];
            glob[x] = 0;
        }
        glob_touched.clear();
        printf("%lld\n", ans);
    }
    return 0;
}