// @problem https://atcoder.jp/contests/abc321/tasks/abc321_c
// @title ABC321 C - 321-like Searcher
// @variant ライブラリ版（util/bits.hpp）
// @idea has_bit(mask, d) で数字 d を使うかを調べる。考え方は手で書いた版と同じ
// @author ai-assisted
// @date 2026-12-12
#include <bits/stdc++.h>
using namespace std;
#include "util/bits.hpp"

int main() {
    int K;
    cin >> K;
    vector<long long> nums;
    for (int mask = 1; mask < (1 << 10); mask++) {   // 0〜9 の数字のうち、どれを使うか
        long long x = 0;
        for (int d = 9; d >= 0; d--) {               // 大きい数字から順に並べる
            if (has_bit(mask, d)) x = x * 10 + d;
        }
        if (x > 0) nums.push_back(x);               // 0 だけを選んだときの 0 は正の整数ではない
    }
    sort(nums.begin(), nums.end());
    cout << nums[K - 1] << endl;                     // K 番目（0 から数えると K - 1 番目）
    return 0;
}
