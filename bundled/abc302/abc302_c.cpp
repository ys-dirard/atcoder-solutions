#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    vector<string> S(N);
    for (int i = 0; i < N; i++) cin >> S[i];

    sort(S.begin(), S.end());            // next_permutation は小さい順から始める
    do {
        bool ok = true;
        for (int i = 0; i + 1 < N; i++) {
            int diff = 0;                // 隣どうしで違う文字の数
            for (int j = 0; j < M; j++) {
                if (S[i][j] != S[i + 1][j]) diff++;
            }
            if (diff != 1) ok = false;
        }
        if (ok) {
            cout << "Yes" << endl;
            return 0;
        }
    } while (next_permutation(S.begin(), S.end()));
    cout << "No" << endl;
    return 0;
}
