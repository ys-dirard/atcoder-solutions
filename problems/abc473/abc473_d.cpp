// @problem https://atcoder.jp/contests/abc473/tasks/abc473_d
// @title ABC473 D - Coefficient Stair
// @summary Σ i×A_i = K を満たす長さ N の非負整数列 A を辞書順にすべて出力
// @summary N ≤ 10、K ≤ 2×10^5、答えは 3×10^5 個以下
// @difficulty 838
// @tags 再帰, DFS, 辞書順
// @idea 前から決め、i×v ≤ rest の範囲で試す。A_N は rest / N で決まり、割り切れないなら打ち切る
// @idea 出力は文字列にためて最後に出す
// @author ai-assisted
// @date 2026-12-18
// @article https://niwatori-techlab.com/articles/algo-010-recursive-search/
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int N, K;
vector<int> A;
string out;   // 出力をためておき、最後にまとめて出す

// A[1] 〜 A[i-1] まで決まっていて、残りの合計（i × A_i + ... で作る値）が rest
void build(int i, int rest) {
    if (i == N) {                        // 最後の A_N は rest / N に決まる
        if (rest % N != 0) return;       // 割り切れないなら作れない
        A[N] = rest / N;
        for (int t = 1; t <= N; t++) {
            out += to_string(A[t]);
            out += (t < N ? ' ' : '\n');
        }
        return;
    }
    for (int v = 0; i * v <= rest; v++) {   // A_i を 0 から順に試す → 辞書順に出る
        A[i] = v;
        build(i + 1, rest - i * v);
    }
}

int main() {
    cin >> N >> K;
    A.assign(N + 1, 0);
    build(1, K);
    cout << out;
    return 0;
}
