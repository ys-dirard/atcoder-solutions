#include <iostream>
#include <vector>
using namespace std;

int N, K;
vector<int> R, seq;

// seq[0] 〜 seq[i-1] まで決まっていて、その合計が sum
void build(int i, int sum) {
    if (i == N) {                        // N 個全部決まった
        if (sum % K == 0) {
            for (int t = 0; t < N; t++) cout << seq[t] << (t + 1 < N ? ' ' : '\n');
        }
        return;
    }
    for (int v = 1; v <= R[i]; v++) {    // i 番目を小さい値から順に試す → 辞書順に出る
        seq[i] = v;
        build(i + 1, sum + v);
    }
}

int main() {
    cin >> N >> K;
    R.resize(N);
    seq.resize(N);
    for (int i = 0; i < N; i++) cin >> R[i];
    build(0, 0);
    return 0;
}
