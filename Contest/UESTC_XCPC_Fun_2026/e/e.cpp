#include <algorithm>
#include <iostream>
#include <map>
#include <set>
#include <stdio.h>
#include <string>
#include <vector>
typedef long long i64;
typedef __int128 i128;

#define maxn 200007

std::multiset<int> s;
std::vector<int> ins[maxn], outs[maxn], seqs[maxn];

int n, l, r;

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        scanf("%d%d", &l, &r);
        ins[l].push_back(r);
        outs[r].push_back(r);
        // outs[r].push_back(l);
    }

    for (int i = 0; i < maxn; i++) {
        for (auto x : ins[i])
            s.insert(x);

        if (s.size() >= 2) {
            int mx = *(--s.end());
            int mx2 = *(--(--s.end()));

            // printf("%d, %d\n", i, mx2);

            // (i, mx2)
            seqs[mx2].push_back(i);
        }

        for (auto x : outs[i])
            s.erase(x);
    }

    std::vector<std::pair<int, int>> ret;
    for (int i = 0; i < maxn; i++)
        if (not seqs[i].empty()) {
            ret.push_back(
                {*std::min_element(seqs[i].begin(), seqs[i].end()), i});
        }

    printf("%d\n", ret.size());
    for (auto [u, v] : ret) {
        printf("%d %d\n", u, v);
    }
    return 0;
}