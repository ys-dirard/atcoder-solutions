// @problem https://atcoder.jp/contests/typical90/tasks/typical90_d
// @title 典型90 004 - Cross Sum（★2）
// @summary H × W のマス目の各マスについて、同じ行または同じ列にあるマス（自分を含む）の数の合計を答える
// @summary H, W ≤ 2000
// @difficulty
// @tags 2 次元配列, 計算量
// @idea 行の合計と列の合計を先に作っておく
// @idea 答えは 行の合計 + 列の合計 - 自分（2 回数えた分を引く）
// @author ai-assisted
// @date 2026-12-08
// @article https://niwatori-techlab.com/articles/algo-002-brute-force/
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int H, W;
    cin >> H >> W;
    vector<vector<int>> A(H, vector<int>(W));
    for (int i = 0; i < H; i++)
        for (int j = 0; j < W; j++) cin >> A[i][j];

    vector<int> row(H, 0), col(W, 0);  // 行の合計と列の合計を先に作る
    for (int i = 0; i < H; i++)
        for (int j = 0; j < W; j++) {
            row[i] += A[i][j];
            col[j] += A[i][j];
        }

    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            if (j > 0) cout << ' ';
            cout << row[i] + col[j] - A[i][j];  // 自分は 2 回数えたので 1 回引く
        }
        cout << '\n';
    }
    return 0;
}
