#import "../../../lib.typ": code-block

这道题给我燃尽了……但是学会了超级多东西……总的来说非常赚。

统计 $x<y, gcd(x, y) = lcm(x, y)$ 的数对 $(x,y)$ 的个数，我们来直接推导式子吧。（所有的式子可能都会省略求和上界）

$
    & sum_i sum_(j>i) [gcd(i, j) = "lca"(i, j)] \
  = & sum_w sum_i sum_(j>i) [gcd(i, j)=w] ["lca"(i,j)=w]
$

首先考虑 $"lca"(i,j) = w$ 这个约束，容易发现它的充要条件是 $i,j$ 位于 $w$ 的不同子节点的子树。

我们令集合 $T_(x,k)$ 代表 $x$ 节点的第 $k$ 棵子树（所构成的集合），特别的，$T_(x,0)={x}$

所以我们的 lca 就拆分成枚举不同子树就好了！

$
    & sum_w sum_x sum_(y>x) sum_(i in S_(w,x)) sum_(j in S_(w,y)) [gcd
        (i,j)=w] \
  = & sum_w sum_x sum_(y>x) sum_(i in S_(w,x)) sum_(j in S_(w,y)) [w|i] [w|j] [gcd
        (i/w,j/w)=1] \
$

到这里，我们就能发现 $[gcd(i, j)=1] = epsilon(gcd(i, j)) = sum_(d| gcd(i, j)) mu(d) = sum_(d|i) sum_(d|j) mu(d)$，是套路的莫反容斥。

但是为什么要容斥？往下看。

$
  = & sum_w sum_x sum_(y>x) sum_(i in S_(w,x)) sum_(j in S_(w,y)) [w|
        i] [w|j] sum_(d|i/w) sum_(d|j/w) mu(d) \
$

然后，就该施展数论魔法了！

你也许还会疑惑，为什么这样的方法就可以降低复杂度，明明我们的求和符号这么多，明明式子变得更复杂了……莫反最根本的原理是什么？

我觉得，至少是对于我，我学习莫反的疑问就在这里迎刃而解。

我们*变换求和顺序*。

$
  = & sum_w sum_d mu(d) sum_x sum_(y>x) sum_(i in S_(w,x)) sum_(j in S_(w,y)) [w|
        i] sum_(y>x)sum_(j in S_(w,y)) [w|j] [d|i/w] [d|j/w] \
  = & sum_w sum_d mu(d) sum_x sum_(i in S_(w,x)) [w|
        i] [d|i/w] sum_(y>x)sum_(j in S_(w,y)) [w|j] [d|j/w] \
$

我们令 $c_(w,x) (d) = sum_(i in S_(w,x)) [w|i][d|i_w]$ 来分一下组，然后发现两个求和形式是一样的，这意味着我们实际上是在统计对数，也就是*两两相乘*。

$
  = & sum_w sum_d mu(d) sum_(y>x) c_(w,x)(d) dot c_(w,y)(d)
$

我们有 $(a_1 + a_2 + a_3 + dots + a_n)^2 - (a_1^2 + a_2^2 + a_3^2 + dots + a_n^2) = 2a_1a_2 + 2a_1a_3 + 2a_1a_4 + 2a_1a_5 + dots = 2(sum_i sum_(j>i) a_i a_j)$，证明略。

$
  = & sum_w sum_d mu(d) ((sum_(x) c_(w,x)(d))^2 - sum_x c_(w,x)^2(d))/2
$

所以，我们需要做的是：

对于每个子节点 $w$，统计它下面满足 $[w|i]$ 的这些点，我们通过令 $i = k dot w$ 的形式实现（暂且这样实现）

由于最后的答案要按照 $d$ 分组并乘上 $mu(d)$ 枚举，所以我们也维护一个桶，将所有 $[d|i/w]$ 的 $d$ 所在的桶都加一，在遍历完一棵子树之后我们就更新 $sum_x c_(w,x)(d)$ 和 $sum_x c_(w,x)^2(d)$，最终向答案添加 $mu(d) ((sum_(x) c_(w,x)(d))^2 - sum_x c_(w,x)^2(d))/2$.

于是，我们就得到了本题的 AC 代码：

#code-block(read("e_1.cpp"))

但是到这里，还没有结束！

```cpp
for (auto v : edge[index])
    if (v != fa) {
        for (int i = index; i <= n; i += index)
            // 这里采用的是 dfs 序 + 子树大小的判断方式，O(1)
            if (in_subtree(v, i))
                ......
      ......
}
```

这个枚举方法是可以被 hack 的：考虑一个树，所有节点都直接连向 1，那么判断每棵子树都要 $O(n)$ 跑一遍，直接就 $O(n^2)$ 跑飞了。

考虑我们维护因数表的方式：

```cpp
void pre_run(int ul) {
    for (int i = 1; i < ul; i++)
        for (int j = i; j < ul; j += i)
            divs[j].push_back(i);
}
```

我们通过相同的方式维护一个乘数表：

```cpp
void dfs1(int index, int fa) {
    ......

    for (auto d : divs[index])
        muls[d].push_back(rev[index]);

    for (auto v : edge[index])
        if (v != fa)
            dfs1(v, index), size[index] += size[v];
}
```

由于在 `dfs` 中进行，我们的 `muls` 还有一个更优的性质：里面的元素一定是有 dfs 序的。

这样，我们就只需要*二分*子树的在 dfs 序列上的起点和终点，在这个范围内去操作就好了。

```cpp
for (auto v : edge[index])
        if (v != fa) {
            auto lo = std::lower_bound(muls[index].begin(), muls[index].end(),
                                       rev[v]),
                 hi = std::upper_bound(muls[index].begin(), muls[index].end(),
                                       rev[v] + size[v] - 1);

            for (auto it = lo; it < hi; it++)
                divsum(vis[*it] / index);

            ......
        }
```

这样的话，枚举因数的复杂度是 $O(log n)$ 的，我们每个点的枚举量最大是 $sum_i n/i ~ log n$，就实现了一个均摊 $O(n log^2 n)$ 的做法。

所以，在莫反里面，我们相当于改变了统计的对象，让它变成一个可以用更低复杂度统计出来的值，然后通过 $mu$ 的容斥来算出答案。

#code-block(read("e_2.cpp"))
