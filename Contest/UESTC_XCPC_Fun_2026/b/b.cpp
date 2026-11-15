#include <iostream>
#include <map>
#include <string>

#define maxn

std::map<std::string, int> m;
std::map<int, std::string> mp;

std::string b, x, r;

int n;
int main() {

    m["C"] = 0, m["C#"] = 1, m["D"] = 2, m["D#"] = 3, m["E"] = 4, m["F"] = 5,
    m["F#"] = 6, m["G"] = 7, m["G#"] = 8, m["A"] = 9, m["A#"] = 10, m["B"] = 11;

    mp[1] = "I", mp[2] = "#I", mp[3] = "II", mp[4] = "#II", mp[5] = "III",
    mp[6] = "IV", mp[7] = "#IV", mp[8] = "V", mp[9] = "#V", mp[10] = "VI",
    mp[11] = "#VI", mp[12] = "VII";

    std::cin >> n >> b;
    int base = m[b];
    for (int i = 1; i <= n; i++) {
        std::cin >> r;
        int t = (m[r] + 12 - base) % 12 + 1;
        std::cout << mp[t] << " ";
    }

    return 0;
}