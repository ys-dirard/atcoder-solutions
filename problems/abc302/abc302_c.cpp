// @problem https://atcoder.jp/contests/abc302/tasks/abc302_c
// @title ABC302 C - Almost Equal
// @summary 長さ M の相異なる文字列 N 個を並べ替え、隣どうしがちょうど 1 文字違うようにできるか
// @summary N ≤ 8、M ≤ 5
// @difficulty 469
// @tags 順列全探索, 文字列
// @idea vector<string> を sort してから next_permutation で全部の並べ方を試す
// @author ai-assisted
// @date 2026-12-15
// @article https://niwatori-techlab.com/articles/algo-007-permutation/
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
