// @problem https://atcoder.jp/contests/typical90/tasks/typical90_b
// @title 典型90 002 - Encyclopedia of Parentheses（★3）
// @variant ライブラリ版（util/bits.hpp、) の位置を N/2 個だけ選ぶ）
// @idea 正しいカッコ列は ( と ) が N/2 個ずつなので、) の位置を N/2 個選ぶ for_each_combination だけを試す（N = 20 で 2^20 → C(20, 10) = 184756 通り）
// @idea 作る順は辞書順ではないので、集めてから sort して出力する
// @author ai-assisted
// @date 2026-12-12
#include <bits/stdc++.h>
using namespace std;
#include "util/bits.hpp"

int main() {
    int N;
    cin >> N;
    if (N % 2 == 1) return 0;            // 長さが奇数の正しいカッコ列はない（何も出力しない）

    vector<string> out;
    for_each_combination(N, N / 2, [&](long long s) {
        // s で 1 になっているけた i を、上から数えて N - 1 - i 文字目の ')' にする
        string t(N, '(');
        for (int i : bits_of(s)) t[N - 1 - i] = ')';
        // 前から見て、開いている数が負にならなければ正しい（( と ) は同じ数なので最後は必ず 0）
        int open = 0;
        for (char c : t) {
            open += (c == '(') ? 1 : -1;
            if (open < 0) return;        // ラムダ式の中の return：この選び方は捨てて次へ
        }
        out.push_back(t);
    });
    sort(out.begin(), out.end());        // 辞書順に並べ直す
    for (const string& t : out) cout << t << '\n';
    return 0;
}
