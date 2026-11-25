#include <iostream>
#include <stdio.h>
#include <string>
using std::cin;
using std::cout;
using std::endl;
using std::string;

int T;
string t, s, x;

int de(char c) { return c - 'a'; }
int mv(int x) { return (x + 260) % 26; }
char en(int x) { return x + 'a'; }

int n, m, k;
void run_alice() {
    cin >> n >> m >> k >> s >> t;
    int d = m / 2;

    for (int i = 0; i < d; i++) {
        int a = de(t[2 * i]), b = de(t[2 * i + 1]);
        int base = 30 * i;

        if (b != 0) {
            int ind = base + a;
            s[ind] = en(mv(de(s[ind]) + b));
        } else {
            s[base + 27] = en(a);
        }
    }

    cout << s << endl;
}

void run_bob() {
    cin >> n >> m >> s >> t;
    int d = m / 2;

    for (int i = 0; i < d; i++) {
        // cout << "group " << i << " / " << d << endl;
        int base = 30 * i;
        int f = 0;
        for (int d = 0; d < 26; d++)
            if (s[base + d] != t[base + d])
                f = 1,
                cout << en(d) << en(mv(de(t[base + d]) - de(s[base + d])));

        if (f == 0)
            // cout << "[" << s[base + 27] << 'a' << "]";
            cout << t[base + 27] << 'a';
    }
    cout << endl;
}

int main() {
    cin >> x;
    if (x == "alice") {
        cin >> T;
        while (T--)
            run_alice();
    }
    if (x == "bob") {
        cin >> T;
        while (T--)
            run_bob();
    }
    return 0;
}