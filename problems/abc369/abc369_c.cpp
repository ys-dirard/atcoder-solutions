// @problem https://atcoder.jp/contests/abc369/tasks/abc369_c
// @title ABC369 C - Count Arithmetic Subarrays
// @summary 長さ N の数列で、等差数列になる区間 (l, r) の数（長さ 1 も含む）
// @summary N ≤ 2×10^5
// @difficulty 323
// @tags 連続, 区間
// @idea 隣どうしの差の列をかたまりに分ける。長さ L のかたまりから L(L+1)/2 個、ほかに長さ 1 の N 個
// @author ai-assisted
// @date 2026-12-17
// @article https://niwatori-techlab.com/articles/algo-009-run-length/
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
