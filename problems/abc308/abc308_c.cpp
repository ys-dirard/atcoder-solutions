// @problem https://atcoder.jp/contests/abc308/tasks/abc308_c
// @title ABC308 C - Standings
// @summary N 人がコインを投げ、人 i は表 A_i 回・裏 B_i 回だった
// @summary 成功率 A_i / (A_i + B_i) の高い順（同じなら番号の小さい順）に番号を出力する
// @summary N ≤ 2×10^5、A_i, B_i ≤ 10^9
// @difficulty 605
// @tags ソート, 整数
// @idea 成功率は double だと 19 桁目で区別できない
// @idea A_x (A_y + B_y) と A_y (A_x + B_x) を long long で比べる（分母を払う）
// @author ai-assisted
// @date 2026-12-10
// @article https://niwatori-techlab.com/articles/algo-004-sort/
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int N;
    cin >> N;
    vector<long long> A(N), B(N);
    for (int i = 0; i < N; i++) cin >> A[i] >> B[i];

    vector<int> order(N);
    for (int i = 0; i < N; i++) order[i] = i;

    sort(order.begin(), order.end(), [&](int x, int y) {
        // 成功率 A[x] / (A[x] + B[x]) と A[y] / (A[y] + B[y]) を、分母を払って整数で比べる
        long long left = A[x] * (A[y] + B[y]);
        long long right = A[y] * (A[x] + B[x]);
        if (left != right) return left > right;  // 成功率が高いほうを前に
        return x < y;                            // 同じなら番号が小さいほうを前に
    });

    for (int k = 0; k < N; k++) {
        if (k > 0) cout << ' ';
        cout << order[k] + 1;
    }
    cout << endl;
    return 0;
}
