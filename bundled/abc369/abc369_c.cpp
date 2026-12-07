#include <iostream>
#include <vector>
using namespace std;

int main() {
    int N;
    cin >> N;
    vector<long long> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];

    long long ans = N;                       // 長さ 1 の区間は N 個あり、どれも等差数列
    // 隣どうしの差 A[i+1] - A[i] の並びを、同じ値が続くかたまりに分ける
    int i = 0;
    while (i < N - 1) {
        int j = i;
        while (j < N - 1 && A[j + 1] - A[j] == A[i + 1] - A[i]) j++;
        long long L = j - i;                 // 同じ差が L 個続いた
        ans += L * (L + 1) / 2;              // その中から差の区間を選ぶ方法の数
        i = j;
    }
    cout << ans << endl;
    return 0;
}
