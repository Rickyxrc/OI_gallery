#import "../../../lib.typ": code-block

每个玩偶的选择情况是完全不相关的。

如果我们一个玩偶操作了 $c_i$ 步，它实际上就增加了 $c_i - (k - c_i) = 2c_i - k$ 步，而我们实际上在解 $2 c_i - k = b_i - a_i$ 这样一个整数方程。

所以先判断整除性，再看 $c_i$ 是否在范围内。

#code-block(read("b.cpp"))
