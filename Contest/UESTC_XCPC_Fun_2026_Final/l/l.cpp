#include <array>
#include <stack>
#include <stdio.h>
#include <vector>

#define maxn 500007
typedef long long i64;

std::vector<std::array<int, 3>> edge[maxn];
int ec;

int n, m, u, v, w, q;

inline int min(int a, int b) { return a < b ? a : b; }

int sid[maxn], scnt;

std::stack<int> st;
int dfn[maxn], low[maxn], cnt;
void tarjan(int index, int fai) {
    st.push(index);
    low[index] = dfn[index] = ++cnt;
    for (auto [v, _, ei] : edge[index]) {
        if (ei == (fai ^ 1))
            continue;

        if (not dfn[v])
            tarjan(v, ei), low[index] = min(low[index], low[v]);
        else
            low[index] = min(low[index], dfn[v]);
    }

    if (dfn[index] == low[index]) {
        // Mark EDCC
        sid[index] = ++scnt;
        while (st.top() != index) {
            sid[st.top()] = scnt;
            st.pop();
        }
        st.pop();
    }
}

// node value
int es[maxn];
std::vector<std::pair<int, int>> edge2[maxn];

const int fm = 18;
int fas[maxn][fm], dep[maxn], fl[maxn], root;
i64 wsum, wdif[maxn];

void dfs2(int index, int fa) {
    dep[index] = dep[fa] + 1;
    if (es[index])
        fl[index] = 1;

    fas[index][0] = fa;
    for (int i = 1; i < fm; i++)
        fas[index][i] = fas[fas[index][i - 1]][i - 1];

    for (auto [v, w] : edge2[index])
        if (v != fa)
            dfs2(v, index), fl[index] |= fl[v];
}

void dfs3(int index, int fa, int w) {
    if (fl[index])
        wsum += w, wdif[index] = wdif[fa] + 0;
    else
        wsum += 0, wdif[index] = wdif[fa] + w;
    for (auto [v, w] : edge2[index])
        if (v != fa)
            dfs3(v, index, w);
}

int lca(int u, int v) {
    // assume dep[u] >= dep[v]
    if (dep[u] < dep[v])
        std::swap(u, v);

    for (int i = fm - 1; i >= 0; i--)
        if (dep[u] - (1 << i) >= dep[v])
            u = fas[u][i];

    for (int i = fm - 1; i >= 0; i--)
        if (fas[u][i] != fas[v][i])
            u = fas[u][i], v = fas[v][i];

    if (u != v)
        u = fas[u][0], v = fas[v][0];
    return u;
}

int main() {
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= m; i++)
        scanf("%d%d%d", &u, &v, &w), edge[u].push_back({v, w, i << 1}),
            edge[v].push_back({u, w, i << 1 | 1});

    tarjan(1, 0);

    for (int u = 1; u <= n; u++)
        for (auto [v, w, _] : edge[u])
            if (u < v) {
                if (sid[u] == sid[v])
                    es[sid[u]]++, wsum += w, root = sid[u];
                else
                    edge2[sid[u]].push_back({sid[v], w}),
                        edge2[sid[v]].push_back({sid[u], w});
            }

    scanf("%d", &q);
    if (root != 0) {
        dfs2(root, 0);
        dfs3(root, 0, 0);
        for (int i = 1; i <= q; i++) {
            scanf("%d%d", &u, &v), u = sid[u], v = sid[v];
            int lc = lca(u, v);
            printf("%lld\n", wsum + wdif[u] + wdif[v] - wdif[lc]);
        }
    } else {
        dfs2(1, 0);
        dfs3(1, 0, 0);
        for (int i = 1; i <= q; i++) {
            scanf("%d%d", &u, &v), u = sid[u], v = sid[v];
            int lc = lca(u, v);
            printf("%lld\n", wsum + wdif[u] + wdif[v] - 2 * wdif[lc]);
        }
    }
    return 0;
}