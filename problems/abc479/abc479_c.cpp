// @problem https://atcoder.jp/contests/abc479/tasks/abc479_c
// @title ABC479 C - Bento Packing
// @variant ライブラリなし
// @summary N 個のおかず（おいしさ A_i、体積 B_i）から、体積の和が W 以下になるように選ぶ
// @summary おいしさの和の最大値を答える（何も選ばなくてよい）
// @summary N ≤ 20、W, A_i, B_i ≤ 10^9
// @difficulty 276
// @tags bit 全探索, 全探索
// @idea 選び方 2^N 通りを mask = 0〜2^N−1 で表し、i けた目が 1 ならおかず i を選ぶ
// @idea 和は 2×10^10 になるので long long
// @author ai-assisted
// @date 2026-12-14
// @article https://niwatori-techlab.com/articles/algo-006-bit-search/
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int N;
    long long W;
    cin >> N >> W;
    vector<long long> A(N), B(N);
    for (int i = 0; i < N; i++) cin >> A[i] >> B[i];

    long long best = 0;                          // 何も選ばないときの 0 から始める
    for (int mask = 0; mask < (1 << N); mask++) {  // 選び方を 0 から 2^N - 1 の整数で表す
        long long taste = 0, volume = 0;
        for (int i = 0; i < N; i++) {
            if (mask >> i & 1) {                 // mask の i けた目が 1 なら、おかず i を選ぶ
                taste += A[i];
                volume += B[i];
            }
        }
        if (volume <= W && taste > best) best = taste;
    }
    cout << best << endl;
    return 0;
}
