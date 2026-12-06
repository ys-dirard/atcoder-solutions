// @problem https://atcoder.jp/contests/abc368/tasks/abc368_c
// @title ABC368 C - Triple Attack
// @summary 体力 H_i の敵が N 人並んでいる。T を 1 増やして先頭の生きている敵を攻撃し、T が 3 の倍数なら 3、そうでなければ 1 減らす
// @summary 全員の体力が 0 以下になったときの T を答える
// @summary N ≤ 2×10^5、H_i ≤ 10^9
// @difficulty 368
// @tags シミュレーション, 整数
// @idea 連続する 3 回の攻撃では T のうち 1 つが 3 の倍数なので合計 5 減る
// @idea 体力 / 5 回分をまとめて進め、残り 4 以下は 1 回ずつ動かす
// @author ai-assisted
// @date 2026-12-09
// @article https://niwatori-techlab.com/articles/algo-003-simulation/
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int N;
    cin >> N;
    vector<long long> H(N);
    for (int i = 0; i < N; i++) cin >> H[i];

    long long T = 0;
    for (int i = 0; i < N; i++) {
        long long h = H[i];
        // 3 回続けて攻撃すると、T の 3 つの値のうちちょうど 1 つが 3 の倍数なので、合計 5 減る
        long long k = h / 5;
        T += 3 * k;
        h -= 5 * k;
        // 残り（4 以下）は 1 回ずつ動かす
        while (h > 0) {
            T++;
            if (T % 3 == 0) h -= 3;
            else h -= 1;
        }
    }
    cout << T << endl;
    return 0;
}
