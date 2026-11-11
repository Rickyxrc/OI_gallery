#include <iostream>
#include <stdio.h>
#include <string>
#include <unordered_map>

#define maxn 200007

using namespace std;
unordered_map<string, int> dif0, dif1, dif2;
string ss[maxn];
int f[maxn][6], g[maxn][6][6], e0[maxn], a1[maxn];
int n, m;

inline string genex1(const string &s, int ex) {
    string x;
    for (int j = 0; j < m; j++)
        if (j != ex)
            x.push_back(s[j]);
    return x;
}

inline string genex2(const string &s, int ex1, int ex2) {
    string x;
    for (int j = 0; j < m; j++)
        if (j != ex1 and j != ex2)
            x.push_back(s[j]);
    return x;
}

typedef long long i64;
i64 ans = 0;

int main() {
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++)
        cin >> ss[i], dif0[ss[i]]++;

    for (int ex = 0; ex < m; ex++) {
        dif1.clear();
        for (int i = 1; i <= n; i++)
            dif1[genex1(ss[i], ex)]++;

        for (int i = 1; i <= n; i++) {
            // exclude self
            f[i][ex] = dif1[genex1(ss[i], ex)] - 1;
        }
    }

    for (int ex1 = 0; ex1 < m; ex1++)
        for (int ex2 = ex1 + 1; ex2 < m; ex2++) {
            dif2.clear();
            for (int i = 1; i <= n; i++)
                dif2[genex2(ss[i], ex1, ex2)]++;

            for (int i = 1; i <= n; i++) {
                // exclude self
                g[i][ex1][ex2] = (dif2[genex2(ss[i], ex1, ex2)] - 1);
            }
        }

    for (int i = 1; i <= n; i++)
        e0[i] = dif0[ss[i]] - 1;

    for (int i = 1; i <= n; i++) {
        ans += e0[i];
    }

    for (int i = 1; i <= n; i++) {
        i64 ta = 0;
        for (int ex = 0; ex < m; ex++)
            ta += f[i][ex];
        ta -= m * e0[i];
        a1[i] = ta;
        ans += ta;
    }

    for (int i = 1; i <= n; i++) {
        i64 ta = 0;
        for (int ex1 = 0; ex1 < m; ex1++)
            for (int ex2 = ex1 + 1; ex2 < m; ex2++)
                ta += g[i][ex1][ex2];

        ta -= 1ll * m * (m - 1) / 2 * e0[i];
        ta -= (m - 1) * a1[i];
        ans += ta;
    }

    printf("%lld", ans / 2);

    return 0;
}