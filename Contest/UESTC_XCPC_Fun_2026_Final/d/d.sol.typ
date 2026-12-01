#import "../../../lib.typ": code-block

感觉那天的手感真的不好，不过也可能是思维问题。

最开始在分讨，后来发现一个性质：第三个点一定在正方形的端点上取得。

所以四个面积一算就好了，然后我们使用向量叉积的方法计算面积就好了。

当然，三角形的面积可以记作：

$ mat(delim: "|", x_1, y_1, 1; x_2, y_2, 1; x_3, y_3, 1) $

但是叉积更好算！

若 $a=(x_1,y_1), b=(x_2, y_2)$，则 $arrow(a) times arrow(b) = mat(delim: "|", x_1, y_1; x_2, y_2) = x_1 y_2 - x_2 y_1 = 2 S_(triangle A O B)$

赛时代码未公开。

#code-block(read("d.cpp"))
