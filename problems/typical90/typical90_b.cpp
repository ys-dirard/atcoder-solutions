// @problem https://atcoder.jp/contests/typical90/tasks/typical90_b
// @title 典型90 002 - Encyclopedia of Parentheses（★3）
// @variant ライブラリなし
// @summary 長さ N の正しいカッコ列をすべて辞書順に出力（( が ) より前）
// @summary N ≤ 20
// @difficulty
// @tags bit 全探索, 辞書順, 文字列
// @idea 上のけたを 1 文字目にし、0 → (、1 → ) にすると mask の小さい順が辞書順になる
// @idea 前から開いている数を数え、負にならず最後に 0 なら正しい
// @author ai-assisted
// @date 2026-12-14
// @article https://niwatori-techlab.com/articles/algo-006-bit-search/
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
