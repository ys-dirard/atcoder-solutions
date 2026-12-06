// @problem https://atcoder.jp/contests/abc361/tasks/abc361_c
// @title ABC361 C - Make Them Narrow
// @summary 長さ N の数列 A から、ちょうど K 個を消す
// @summary 残った要素の（最大値）−（最小値）の最小値を答える
// @summary N ≤ 2×10^5、A_i ≤ 10^9
// @difficulty 342
// @tags ソート, 全探索, 区間
// @idea 最大と最小は並び順によらないので並べ替えてよい
// @idea 残すのは並べた後の連続した N-K 個。K+1 通りの区間の幅の最小
// @author ai-assisted
// @date 2026-12-11
// @article https://niwatori-techlab.com/articles/algo-005-brute-force-sort/
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int N, K;
    cin >> N >> K;
    vector<int> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];

    sort(A.begin(), A.end());           // 小さい順に並べる
    int M = N - K;                      // 残す個数
    int best = A[N - 1] - A[0];         // どの区間よりも大きくない初期値（全体の幅）
    for (int i = 0; i + M - 1 < N; i++) {
        // 並べた後の A[i] 〜 A[i + M - 1] を残す。最小は A[i]、最大は A[i + M - 1]
        best = min(best, A[i + M - 1] - A[i]);
    }
    cout << best << endl;
    return 0;
}
