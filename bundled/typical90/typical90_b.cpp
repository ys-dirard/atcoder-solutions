#include <iostream>
#include <string>
using namespace std;

int main() {
    int N;
    cin >> N;
    for (int mask = 0; mask < (1 << N); mask++) {
        // 上のけたから順に、0 なら '('、1 なら ')' にする
        string s = "";
        for (int i = N - 1; i >= 0; i--) {
            if (mask >> i & 1) s += ')';
            else s += '(';
        }
        // 正しいカッコ列か調べる：前から見て、開いている数が負にならず、最後に 0 になる
        int open = 0;
        bool ok = true;
        for (char c : s) {
            if (c == '(') open++;
            else open--;
            if (open < 0) { ok = false; break; }
        }
        if (open != 0) ok = false;
        if (ok) cout << s << '\n';
    }
    return 0;
}
