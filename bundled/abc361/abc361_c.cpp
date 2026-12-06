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
