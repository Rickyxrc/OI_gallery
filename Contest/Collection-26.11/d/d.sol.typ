#import "../../../lib.typ": code-block

顺手再来一道斜率优化！感觉我已经什么都不缺了！

由于只能往右边运输，很容易发现如果 dp 是没有后效性的。令 $f_i$ 为前 $i$ 个的答案。仍旧思考递推式，枚举间断点：

$
  f_i & = min_(j in [0,i)) ( sum_(k=j+1)^i p_k dot (x_i - x_k) + c_i + f_j ) \
  f_i & = min_(j in [0,i)) (x_i sum_(k=j+1)^i p_k - sum_(k=j+1)^i x_k dot p_k + c_i + f_j ) \
$

令 $s_i = sum_(j=1)^i p_j, r = sum_(j=1)^i x_j dot p_j$，继续化简：

$
                        f_i & = min_(j in [0,i)) (x_i dot (s_i-s_j) - (r_i - r_j) + c_i + f_j) \
  f_i - x_i s_i + r_i - c_i & = min_(j in [0,i)) (-x_i dot s_j + r_j + f_j)
$

我们令 $x_i = s_i, k_i = x_i, y_i = r_i + f_i, m = f_i - x_i dot s_i + r_i - c_i$，我们就得到了斜率优化的式子：

$
  m_i = min_(j in [0,i))(y_j - k_i dot x_j)
$

仍然用上面 C 题的方法维护下凸壳，仍然可以尺取（不过因为我是复制代码所以还是二分）。

我说斜率优化是魔法！

#code-block(read("d.cpp"))
