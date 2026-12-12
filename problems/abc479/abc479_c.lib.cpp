// @problem https://atcoder.jp/contests/abc479/tasks/abc479_c
// @title ABC479 C - Bento Packing
// @variant ライブラリ版（util/bits.hpp）
// @idea bits_of(mask) で選んだおかずの番号だけを回す。mask の回し方は手で書いた版と同じ
// @author ai-assisted
// @date 2026-12-12
#include <bits/stdc++.h>
using namespace std;
#include "util/bits.hpp"

int main() {
    int N;
    long long W;
    cin >> N >> W;
    vector<long long> A(N), B(N);
    for (int i = 0; i < N; i++) cin >> A[i] >> B[i];

    long long best = 0;                            // 何も選ばないときの 0 から始める
    for (int mask = 0; mask < (1 << N); mask++) {  // 選び方を 0 から 2^N - 1 の整数で表す
        long long taste = 0, volume = 0;
        for (int i : bits_of(mask)) {              // mask で 1 になっているけた = 選ぶおかず
            taste += A[i];
            volume += B[i];
        }
        if (volume <= W) best = max(best, taste);
    }
    cout << best << endl;
    return 0;
}
