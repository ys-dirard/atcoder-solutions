// @problem https://atcoder.jp/contests/typical90/tasks/typical90_af
// @title 典型90 032 - AtCoder Ekiden（★3）
// @summary N 人が第 1〜N 区を 1 区ずつ走る。選手 i が第 j 区を走ると A_{i,j}
// @summary 仲の悪い M 組は隣の区を走れない。合計時間の最小値、不可能なら -1
// @summary N ≤ 10
// @difficulty
// @tags 順列全探索
// @idea 区の順に並べた選手 p は順列。全部試し、隣どうしの仲の悪さを bad[x][y] で調べる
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
