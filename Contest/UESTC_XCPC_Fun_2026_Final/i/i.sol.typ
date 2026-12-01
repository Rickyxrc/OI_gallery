#import "../../../lib.typ": code-block

最优的构造方案是从低位到高位补 0，然后再一位一位删掉 1.

代码就是数最高位 1 的位置，数 0 的数量。

#code-block(read("i.cpp"))
