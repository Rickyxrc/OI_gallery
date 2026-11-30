#import "../../../lib.typ": section, samples

=== 题目描述

本题是一道多趟（multi-pass）题。

Alice 和 Bob 想在工作时偷偷聊天。为了不被老板发现，他们决定通过修改 Git 仓库中一个无关紧要的字符串来传递消息。不过他们每次只能修改有限个字符。

具体来说，在第一次运行时，给定一个长度为 $n$ 的字符串 $s$ 和一个长度为 $m$ 的消息 $x$。你必须修改 $s$ 中至多 $k$ 个字符，得到字符串 $t$。你不能插入或删除字符。在第二次运行时，给定第一次运行中的原始字符串 $s$ 以及你的程序在第一次运行中输出的字符串 $t$。你必须还原出消息 $x$。

=== 输入格式

你的程序会运行两次：先作为发送方，再作为接收方。读入第一个字符串 `alice` 或 `bob` 来判断要模拟哪个角色。

==== 第一次运行

第一次运行的第一行是一个字符串 `alice`。第二行是一个整数 $T$ ($1 <= T <= 1000$)，表示测试数据组数。

对于每组测试数据，第一行包含三个整数 $n, m, k$，分别表示 $s$ 的长度、$x$ 的长度以及 Alice 最多可以修改的字符数。接下来两行包含 $s$ 和 $x$。所有字符串只包含小写英文字母，且 $|s| = n$、$|x| = m$。

==== 第二次运行

第二次运行的第一行是一个字符串 `bob`。第二行是一个整数 $T$ ($1 <= T <= 1000$)，表示测试数据组数。测试数据的组数和顺序都与第一次运行相同。

对于每组测试数据，第一行包含两个整数 $n$ 和 $m$，分别表示 $s$ 的长度和 Alice 想要传递的消息长度。接下来两行包含 $s$ 和 $t$，分别表示第一次运行中的原始字符串 $s$ 以及从第一次运行收到的字符串 $t$。所有字符串只包含小写英文字母，且 $|s| = n$、$|t| = n$。

在所有非样例测试中，$n = 600$、$m = 40$、$k = 20$。为了便于阅读，样例使用 $n = 40$、$m = 2$、$k = 1$。不过你的程序不需要针对样例的这种设定做特殊处理。

=== 输出格式

==== 第一次运行

输出 $T$ 行，按顺序对应每组测试数据。

对于每组测试数据，输出一行，包含一个只由小写英文字母组成的字符串 $t$，表示发送给 Bob 的消息。你应保证 $t$ 的长度为 $n$，且与对应的字符串 $s$ 至多相差 $k$ 个位置。

==== 第二次运行

输出 $T$ 行，按顺序对应每组测试数据。

对于每组测试数据，输出还原出的消息 $x$。它必须与第一次运行中对应测试数据的消息完全相同。

=== 样例

#samples(
  ("alice\n2\n40 2 1\nabcdefghijklmnopqrstuvwxyzabcdefghijklmn\nhi\n40 2 1\nzyxwvutsrqponmlkjihgfedcbazyxwvutsrqponm\nok", "zbcdefghijklmnopqrstuvwxyzabcdefghijklmn\nzyxwvutsrqponmlkjihgfedcbazyxwvutsrqpona", "第一次运行"),
  ("bob\n2\n40 2\nabcdefghijklmnopqrstuvwxyzabcdefghijklmn\nzbcdefghijklmnopqrstuvwxyzabcdefghijklmn\n40 2\nzyxwvutsrqponmlkjihgfedcbazyxwvutsrqponm\nzyxwvutsrqponmlkjihgfedcbazyxwvutsrqpona", "hi\nok", "第二次运行"),
)

=== 注释

原题样例中的换行只是为了排版美观，实际测试时并不存在这些换行。

在第一组测试数据中，$s$ 只有第一个字符从 `a` 变成了 `z`；在第二组测试数据中，只有最后一个字符从 `m` 变成了 `a`。每组测试数据都只用了一次修改。在第二次运行中，Bob 收到对应的原始字符串和修改后的字符串，并输出原始消息。

这些样例只演示了两次运行以及修改次数限制。所示的输出只是针对这些特定测试数据的一种可能示例，并不规定通用的通信方案。只要你的程序能在第二次运行中还原消息，输出不同的合法字符串 $t$ 也是允许的。

=== 本地测试

题目附带的脚本 `git-fish-chat-checker.py` 可以自动运行你的程序两次并检查结果：

```
g++ git-fish-chat.cpp -o git-fish-chat &&
python3 git-fish-chat-checker.py --input 1.txt ./git-fish-chat
```

文件 `1.txt` 必须使用第一次运行的输入格式。
