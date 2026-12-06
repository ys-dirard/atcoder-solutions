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
