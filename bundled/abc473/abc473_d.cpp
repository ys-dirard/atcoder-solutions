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
