// @problem https://atcoder.jp/contests/typical90/tasks/typical90_n
// @title 典型90 014 - We Used to Sing a Song Together（★3）
// @summary 数直線上に N 人の家と N 校の学校がある。全員が別々の学校に通うように組を決める
// @summary 家から学校までの距離の合計の最小値を答える
// @summary N ≤ 10^5、位置 ≤ 10^9
// @difficulty
// @tags ソート, 貪欲
// @idea 家も学校も小さい順に並べ、同じ順位どうしを組にする
// @idea 数直線の区間ごとに通る人数の下限（左側の家の数と学校の数の差）をちょうど達成するので最小
// @author ai-assisted
// @date 2026-12-10
// @article https://niwatori-techlab.com/articles/algo-004-sort/
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int N;
    cin >> N;
    vector<long long> A(N), B(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    for (int i = 0; i < N; i++) cin >> B[i];

    sort(A.begin(), A.end());   // 家の位置を小さい順に
    sort(B.begin(), B.end());   // 学校の位置を小さい順に

    long long total = 0;
    for (int i = 0; i < N; i++) {
        total += abs(A[i] - B[i]);  // 小さい順で同じ順位どうしを組にする
    }
    cout << total << endl;
    return 0;
}
