// @problem https://atcoder.jp/contests/abc448/tasks/abc448_c
// @title ABC448 C - Except and Min
// @summary 整数 A_i が書かれた N 個のボールが袋にある。質問ごとに K 個（K ≤ 5）を取り出し、残ったボールの最小値を答えて戻す
// @summary N ≤ 3×10^5、Q ≤ 2×10^5
// @difficulty 262
// @tags ソート, 計算量, 入出力
// @idea ボールを値の小さい順に 1 回だけ並べておく
// @idea 取り出すのは 5 個以下なので、先頭から 6 個以内に残っているボールがある
// @author ai-assisted
// @date 2026-12-11
// @article https://niwatori-techlab.com/articles/algo-005-brute-force-sort/
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;
    vector<int> A(N + 1);
    for (int i = 1; i <= N; i++) cin >> A[i];

    vector<int> order(N);                       // ボールの番号を、書かれた整数の小さい順に並べる
    for (int i = 0; i < N; i++) order[i] = i + 1;
    sort(order.begin(), order.end(), [&](int x, int y) { return A[x] < A[y]; });

    for (int q = 0; q < Q; q++) {
        int K;
        cin >> K;
        vector<int> B(K);
        for (int k = 0; k < K; k++) cin >> B[k];

        for (int t = 0; t < N; t++) {           // 小さいほうから順に見る（多くても K + 1 個で止まる）
            int ball = order[t];
            bool removed = false;               // このボールは取り出されているか
            for (int k = 0; k < K; k++) {
                if (B[k] == ball) removed = true;
            }
            if (!removed) {                     // 袋に残っている最初のボールが最小
                cout << A[ball] << '\n';
                break;
            }
        }
    }
    return 0;
}
