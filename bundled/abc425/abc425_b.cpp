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
