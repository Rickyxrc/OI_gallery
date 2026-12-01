#import "../../../lib.typ": code-block

矩阵快速幂，求 $a_k = 10 dot a_(k-1) + y$ 即可。

$ T = mat(delim: "[", 1, 0; 10, 1) $

我们令 $display(A_k = mat(delim: "[", y; a_k))$，则：

$ T dot A_k = mat(delim: "[", 1, 0; 10, 1) dot mat(delim: "[", y; a_k) = mat(delim: "[", y; 10y + a_k) $

所以 $A_k = T^k dot A_0$，矩阵快速幂结束了。

#code-block(read("k.cpp"))
