#include <iostream>
#include <map>
#include <stdio.h>
#include <string>
#include <vector>
typedef long long i64;
typedef __int128 i128;

#define maxn

int n;
int T, op, siz;
std::string s, r;

int mk[3];
void cl_mk() { mk[0] = mk[1] = mk[2] = 0; }
int fd_mk() {
    for (int i = 0; i < 3; i++)
        if (mk[i] == 0)
            return i;
}

int main() {
    std::cin >> n >> op;
    if (op == 1) {
        for (int i = 1; i <= n; i++) {
            std::cin >> siz >> s;
            r.clear();

            // if (siz == 1) {
            //     std::cout << s[0] << ((s[0] - '0') ^ 1);
            //     std::cout << std::endl;
            // } else
            {
                // std::cout << s[0];
                r += s[0];
                for (int i = 1; i < siz; i++) {
                    cl_mk();
                    mk[s[i] - '0'] = 1;
                    mk[s[i - 1] - '0'] = 1;
                    r += char(fd_mk() + '0');
                    r += s[i];
                    // std::cout << fd_mk() << s[i];
                }
                std::cout << r.size() << std::endl << r << std::endl;
            }
        }
    } else {
        for (int i = 1; i <= n; i++) {
            std::cin >> siz >> s;
            for (int i = 0; i < siz; i += 2)
                std::cout << s[i];
            std::cout << std::endl;
        }
    }
    return 0;
}