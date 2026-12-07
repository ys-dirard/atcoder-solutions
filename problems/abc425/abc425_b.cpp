// @problem https://atcoder.jp/contests/abc425/tasks/abc425_b
// @title ABC425 B - Find Permutation 2
// @summary -1 か 1〜N の整数からなる長さ N の列 A
// @summary A_i ≠ -1 の場所で P_i = A_i となる 1〜N の順列 P があれば 1 つ出力、なければ No
// @summary N ≤ 10
// @difficulty 82
// @tags 順列全探索, 全探索
// @idea 1, 2, …, N から next_permutation で N! 通りを試し、決まっている場所が合えば出力
// @author ai-assisted
// @date 2026-12-15
// @article https://niwatori-techlab.com/articles/algo-007-permutation/
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];

    vector<int> P(N);
    for (int i = 0; i < N; i++) P[i] = i + 1;   // 1, 2, ..., N（小さい順から始める）
    do {
        bool ok = true;
        for (int i = 0; i < N; i++) {
            if (A[i] != -1 && P[i] != A[i]) ok = false;   // 決まっている場所が合わない
        }
        if (ok) {
            cout << "Yes" << endl;
            for (int i = 0; i < N; i++) cout << P[i] << (i + 1 < N ? ' ' : '\n');
            return 0;
        }
    } while (next_permutation(P.begin(), P.end()));      // 次の並べ方へ。最後まで来たら false
    cout << "No" << endl;
    return 0;
}
