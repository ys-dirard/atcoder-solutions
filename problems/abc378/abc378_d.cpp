// @problem https://atcoder.jp/contests/abc378/tasks/abc378_d
// @title ABC378 D - Count Simple Paths
// @summary H×W のマス目で、空きマスから上下左右に K 回移動し、障害物と同じマスを通らない方法の数
// @summary H, W ≤ 10、K ≤ 11
// @difficulty 587
// @tags 再帰, DFS, 2 次元配列
// @idea 全出発マスから DFS。steps == K で数え、visited を戻す
// @author ai-assisted
// @date 2026-12-18
// @article https://niwatori-techlab.com/articles/algo-010-recursive-search/
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int H, W, K;
vector<string> S;
vector<vector<bool>> visited;
long long cnt = 0;
const int dx[4] = {1, -1, 0, 0};
const int dy[4] = {0, 0, 1, -1};

// いま (x, y) にいて、ここまで steps 回移動した
void walk(int x, int y, int steps) {
    if (steps == K) {        // K 回移動し終わった
        cnt++;
        return;
    }
    for (int d = 0; d < 4; d++) {
        int nx = x + dx[d], ny = y + dy[d];
        if (nx < 0 || nx >= H || ny < 0 || ny >= W) continue;
        if (S[nx][ny] == '#' || visited[nx][ny]) continue;
        visited[nx][ny] = true;
        walk(nx, ny, steps + 1);
        visited[nx][ny] = false;
    }
}

int main() {
    cin >> H >> W >> K;
    S.resize(H);
    for (int i = 0; i < H; i++) cin >> S[i];
    visited.assign(H, vector<bool>(W, false));
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            if (S[i][j] == '#') continue;
            visited[i][j] = true;
            walk(i, j, 0);
            visited[i][j] = false;
        }
    }
    cout << cnt << endl;
    return 0;
}
