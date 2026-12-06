// @problem https://atcoder.jp/contests/abc396/tasks/abc396_c
// @title ABC396 C - Buy Balls
// @summary 価値 B_i の黒いボールが N 個、価値 W_j の白いボールが M 個ある（負もある）
// @summary 黒の個数 ≥ 白の個数になるように選ぶとき、価値の合計の最大値を答える（0 個でもよい）
// @summary N, M ≤ 2×10^5、|価値| ≤ 10^9
// @difficulty 291
// @tags ソート, 全探索, 貪欲
// @idea 黒の個数 k を全部試す
// @idea 黒は大きい順に k 個、白は大きい順に k 個まで正のものだけ。k を増やすときは差だけ足す
// @author ai-assisted
// @date 2026-12-11
// @article https://niwatori-techlab.com/articles/algo-005-brute-force-sort/
#include <algorithm>
#include <functional>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    vector<long long> B(N), W(M);
    for (int i = 0; i < N; i++) cin >> B[i];
    for (int j = 0; j < M; j++) cin >> W[j];

    sort(B.begin(), B.end(), greater<long long>());   // 黒を価値の大きい順に
    sort(W.begin(), W.end(), greater<long long>());   // 白を価値の大きい順に

    long long blackSum = 0;   // 黒を大きいほうから k 個選んだ合計
    long long whiteSum = 0;   // 白を大きいほうから k 個まで、正のものだけ選んだ合計
    long long best = 0;       // k = 0（何も選ばない）のときの 0
    for (int k = 1; k <= N; k++) {                    // 黒の個数 k を全部試す
        blackSum += B[k - 1];                         // k 個目の黒を足す
        if (k <= M && W[k - 1] > 0) whiteSum += W[k - 1];  // 白は k 個まで選べるようになる
        best = max(best, blackSum + whiteSum);
    }
    cout << best << endl;
    return 0;
}
