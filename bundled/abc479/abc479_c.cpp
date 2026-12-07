#include <iostream>
#include <vector>
using namespace std;

int main() {
    int N;
    long long W;
    cin >> N >> W;
    vector<long long> A(N), B(N);
    for (int i = 0; i < N; i++) cin >> A[i] >> B[i];

    long long best = 0;                          // 何も選ばないときの 0 から始める
    for (int mask = 0; mask < (1 << N); mask++) {  // 選び方を 0 から 2^N - 1 の整数で表す
        long long taste = 0, volume = 0;
        for (int i = 0; i < N; i++) {
            if (mask >> i & 1) {                 // mask の i けた目が 1 なら、おかず i を選ぶ
                taste += A[i];
                volume += B[i];
            }
        }
        if (volume <= W && taste > best) best = taste;
    }
    cout << best << endl;
    return 0;
}
