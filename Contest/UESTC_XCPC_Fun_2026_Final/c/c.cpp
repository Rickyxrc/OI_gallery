#include <array>
#include <stdio.h>
#include <vector>

#define maxn 100007

typedef long long i64;

i64 sumn(i64 x) { return 1ll * x * (x + 1) / 2; }

int n, q, op;

i64 flas(int rm, i64 v) {
    int l = rm, r = n + 1;
    while (r - l > 1) {
        int mid = (l + r) >> 1;
        if (sumn(mid) - sumn(rm) <= v)
            l = mid;
        else
            r = mid;
    }
    return l;
}

std::array<i64, 4> cal(int rm, i64 v) {
    // now : rm+1, rm+2, ..., las (+ rem)
    // int len = n - (rm + 1) + 1;
    int las = flas(rm, v);
    int len = las - rm;

    // printf("> find last %d\n", las);

    // printf("> vals init: ");
    // for (int i = rm + 1; i <= las; i++)
    //     printf("%d ", i);
    // printf("[len = %d]", len);
    // puts("");
    i64 rem = v - (sumn(las) - sumn(rm));
    // printf("> remain %lld\n", rem);

    if (len == 0)
        return {0, 0, 0, 0};

    // everyone + rem/len
    // last rem%len +1
    // the very last =

    // printf("> everyone + %lld\n", rem / len);
    // printf("> last %lld +1\n", rem);
    // printf("> last val = %lld\n", las + rem / len + bool(rem % len));

    return {len, las, rem / len, rem % len};
}

bool check(int rm, i64 v) {
    auto [len, las, lif, lasa] = cal(rm, v);
    // int las = rm + len - 1;
    // return (las + rem / len + bool(rem / len)) <= n;
    if (len == 0)
        return v == 0;
    return las + lif + bool(lasa) <= n;
}

std::pair<std::pair<int, int>, std::pair<int, int>> calsq(int rm, i64 v) {
    auto [len, las, lif, lasa] = cal(rm, v);

    if (len == 0)
        return {{-1, -1}, {-1, -1}};

    if (lasa == 0)
        return {{int(rm + 1 + lif), int(las + lif)}, {-1, -1}};

    // puts("!!");
    return {{int(rm + 1 + lif), int(rm + len - lasa + lif)},
            {int(rm + len - lasa + lif + 2), int(las + 1 + lif)}};
}

i64 v;

int val[maxn];
inline int lowbit(int x) { return x & (-x); }
void add(int x, int v) {
    while (x < maxn)
        val[x] += v, x += lowbit(x);
}
int query(int index) {
    int res = 0;
    while (index) {
        res += val[index];
        index -= lowbit(index);
    }
    return res;
}

int main() {
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= q; i++) {
        scanf("%d%lld", &op, &v);
        if (op == 1) {
            int l = 0, r = n + 1;
            while (r - l > 1) {
                int mid = (l + r) >> 1;
                // printf("mid %d\n", mid);
                if (check(mid, v))
                    l = mid;
                else
                    r = mid; // 原为 r = mid - 1
            }
            // printf("accual remove = %d\n", l);

            // auto [len, las, lif, lasa] = cal(rm, v);
            auto [L, R] = calsq(l, v);
            if (L.first != -1 and L.second != -1) {
                auto [l, r] = L;
                // printf("1: %d, %d\n", l, r);
                add(r + 1, -1);
                add(l, 1);
            }
            if (R.first != -1 and R.second != -1) {
                auto [l, r] = R;
                // printf("2: %d, %d\n", l, r);
                add(r + 1, -1);
                add(l, 1);
            }

        } else if (op == 2) {
            printf("%d\n", query(v));
        }
    }
    return 0;
}
