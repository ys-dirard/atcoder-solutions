#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int N;
    cin >> N;
    vector<vector<int>> A(N, vector<int>(N));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) cin >> A[i][j];
    int M;
    cin >> M;
    vector<vector<bool>> bad(N, vector<bool>(N, false));   // bad[x][y]：x と y は仲が悪い
    for (int k = 0; k < M; k++) {
        int x, y;
        cin >> x >> y;
        x--; y--;
        bad[x][y] = bad[y][x] = true;
    }

    vector<int> p(N);                    // p[j]：第 j 区（0 から数える）を走る選手
    for (int j = 0; j < N; j++) p[j] = j;
    int best = -1;                       // まだゴールできる並べ方が見つかっていない
    do {
        bool ok = true;
        for (int j = 0; j + 1 < N; j++) {
            if (bad[p[j]][p[j + 1]]) ok = false;   // 隣の区の選手どうしが仲が悪い
        }
        if (!ok) continue;
        int total = 0;
        for (int j = 0; j < N; j++) total += A[p[j]][j];
        if (best == -1 || total < best) best = total;
    } while (next_permutation(p.begin(), p.end()));
    cout << best << endl;
    return 0;
}
