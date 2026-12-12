// 自作ライブラリを kp で展開したコードです（展開は生成 AI を使わないスクリプトで行っています）。
// ライブラリ: https://github.com/ys-dirard/kyopro-library
// このコードで使ったファイル（コミット 3a5fd8d34027）:
//   https://github.com/ys-dirard/kyopro-library/blob/3a5fd8d34027f442a88927fd69ee8d036f72fb18/lib/util/bits.hpp

#include <bits/stdc++.h>
using namespace std;
// ---- lib/util/bits.hpp ----
#include <bits/stdc++.h>

// mask の i けた目（右から 0, 1, 2, ... と数える）が 1 なら true。i は 0 以上 63 未満
template <class T>
bool has_bit(T mask, int i) {
    return (static_cast<unsigned long long>(mask) >> i) & 1ULL;
}

// mask を 2 進数で書いたときの 1 の個数。mask は 0 以上
// （C++20 の std::popcount は符号なし整数にしか使えず、名前もぶつかるので別の名前にしている）
template <class T>
int bit_count(T mask) {
    return __builtin_popcountll(static_cast<unsigned long long>(mask));
}

// mask の 1 のけたの番号を、小さい順に並べたもの。例：bits_of(0b1010) == {1, 3}
template <class T>
std::vector<int> bits_of(T mask) {
    std::vector<int> res;
    unsigned long long m = static_cast<unsigned long long>(mask);
    for (int i = 0; m != 0; i++, m >>= 1) {
        if (m & 1ULL) res.push_back(i);
    }
    return res;
}

// mask の部分集合 s（s のどの 1 のけたも mask で 1）を全部、大きい順に f(s) で渡す。
// mask 自身と 0（何も選ばない）も渡す。個数は 2^(mask の 1 の個数)。
// しくみ：s から 1 引くと、いちばん下の 1 が 0 になり、それより下が全部 1 になる。
//   それと mask の & を取ると、「mask の中で s より小さい次の部分集合」になる。
template <class F>
void for_each_submask(long long mask, F f) {
    assert(mask >= 0);
    long long s = mask;
    while (true) {
        f(s);
        if (s == 0) break;          // 0 を渡したら終わり（0 - 1 = -1 で回り続けるのを防ぐ）
        s = (s - 1) & mask;
    }
}

// 0〜n-1 の n 個から、ちょうど k 個を選ぶ選び方 s を全部、小さい順に f(s) で渡す。個数は C(n, k)。
// k == 0 なら 0 だけ、k > n なら何も渡さない。n は 62 以下。
// しくみ（Gosper's hack）：今の s に対して、1 が k 個の数のうち s の次に大きいものを作る。
//   low = いちばん下の 1、up = s + low（下から続く 1 のかたまりを 1 つ上に繰り上げる）、
//   繰り上げで消えた 1 の個数から 1 つ減らした数だけ、いちばん下に 1 を詰め直す。
template <class F>
void for_each_combination(int n, int k, F f) {
    assert(0 <= n && n <= 62);
    if (k < 0 || k > n) return;
    if (k == 0) {
        f(0LL);
        return;
    }
    long long s = (1LL << k) - 1;   // いちばん小さい選び方：下から k 個
    const long long limit = 1LL << n;
    while (s < limit) {
        f(s);
        long long low = s & -s;     // いちばん下の 1
        long long up = s + low;     // 下から続く 1 のかたまりを繰り上げる
        s = (((s & ~up) / low) >> 1) | up;
    }
}
// ---- ここまで lib/util/bits.hpp ----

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
