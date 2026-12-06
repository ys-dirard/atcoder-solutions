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
