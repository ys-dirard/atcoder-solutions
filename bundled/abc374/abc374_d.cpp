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
