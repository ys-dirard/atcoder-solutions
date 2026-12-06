// @problem https://atcoder.jp/contests/abc323/tasks/abc323_b
// @title ABC323 B - Round-Robin Tournament
// @summary N 人の総当たり戦の結果が o / x の表で与えられる
// @summary 勝ち数の多い順（同じなら番号の小さい順）に番号を出力する
// @summary N ≤ 100
// @difficulty 75
// @tags ソート
// @idea 勝ち数を数え、番号の配列を比較関数で並べる
// @idea 勝ち数が違えば多いほうが前、同じなら番号の小さいほうが前
// @author ai-assisted
// @date 2026-12-10
// @article https://niwatori-techlab.com/articles/algo-004-sort/
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int N;
    cin >> N;
    vector<string> S(N);
    for (int i = 0; i < N; i++) cin >> S[i];

    vector<int> win(N, 0);              // win[i] = プレイヤー i（0 から数える）の勝ち数
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (S[i][j] == 'o') win[i]++;
        }
    }

    vector<int> order(N);               // 並べ替えるのはプレイヤーの番号
    for (int i = 0; i < N; i++) order[i] = i;

    sort(order.begin(), order.end(), [&](int a, int b) {
        if (win[a] != win[b]) return win[a] > win[b];  // 勝ち数が多いほうを前に
        return a < b;                                  // 同じなら番号が小さいほうを前に
    });

    for (int k = 0; k < N; k++) {
        if (k > 0) cout << ' ';
        cout << order[k] + 1;           // 1 から数える番号に直して出力
    }
    cout << endl;
    return 0;
}
