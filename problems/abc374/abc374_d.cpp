// @problem https://atcoder.jp/contests/abc374/tasks/abc374_d
// @title ABC374 D - Laser Marking
// @summary (0, 0) から始め、N 本の線分を印字する。移動は速さ S、印字中は速さ T
// @summary 全部印字する最小時間を答える（誤差 10^-6）
// @summary N ≤ 6
// @difficulty 694
// @tags 再帰, 順列全探索, 全探索
// @idea 再帰で次の線分と向きを選ぶ。N!×2^N 通り
// @idea used を付けて呼び、戻ったら外す
// @author ai-assisted
// @date 2026-12-16
// @article https://niwatori-techlab.com/articles/algo-008-recursion/
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>
using namespace std;

int N;
double S, T;
vector<double> A, B, C, D;
vector<bool> used;
double best = 1e18;

double dist(double x1, double y1, double x2, double y2) {
    return sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
}

// いまレーザーが (x, y) にあり、ここまで time 秒かかった。done 本を印字済み
void solve(int done, double x, double y, double time) {
    if (done == N) {                       // 全部印字した
        if (time < best) best = time;
        return;
    }
    for (int i = 0; i < N; i++) {
        if (used[i]) continue;
        double len = dist(A[i], B[i], C[i], D[i]);   // 線分 i の長さ
        used[i] = true;
        // (A, B) から始めて (C, D) で終わる
        solve(done + 1, C[i], D[i], time + dist(x, y, A[i], B[i]) / S + len / T);
        // (C, D) から始めて (A, B) で終わる
        solve(done + 1, A[i], B[i], time + dist(x, y, C[i], D[i]) / S + len / T);
        used[i] = false;                   // 試し終わったので、使っていない状態に戻す
    }
}

int main() {
    cin >> N >> S >> T;
    A.resize(N); B.resize(N); C.resize(N); D.resize(N);
    for (int i = 0; i < N; i++) cin >> A[i] >> B[i] >> C[i] >> D[i];
    used.assign(N, false);
    solve(0, 0, 0, 0);
    cout << fixed << setprecision(10) << best << endl;
    return 0;
}
