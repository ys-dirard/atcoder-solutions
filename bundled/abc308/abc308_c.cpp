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
