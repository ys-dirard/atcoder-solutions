#include <iostream>
#include <string>
#include <vector>
using namespace std;

int H, W;
vector<string> c;
vector<vector<bool>> visited;
int sx, sy;          // 出発したマス
int best = -1;
const int dx[4] = {1, -1, 0, 0};
const int dy[4] = {0, 0, 1, -1};

// いま (x, y) にいて、ここまでに通ったマスは len 個
void walk(int x, int y, int len) {
    for (int d = 0; d < 4; d++) {
        int nx = x + dx[d], ny = y + dy[d];
        if (nx < 0 || nx >= H || ny < 0 || ny >= W) continue;   // マス目の外
        if (c[nx][ny] == '#') continue;                          // 山
        if (nx == sx && ny == sy && len >= 3) {                  // 出発したマスに戻れた
            if (len > best) best = len;
            continue;
        }
        if (visited[nx][ny]) continue;                           // もう通ったマス
        visited[nx][ny] = true;
        walk(nx, ny, len + 1);
        visited[nx][ny] = false;                                 // 戻るときに印を消す
    }
}

int main() {
    cin >> H >> W;
    c.resize(H);
    for (int i = 0; i < H; i++) cin >> c[i];
    visited.assign(H, vector<bool>(W, false));
    for (sx = 0; sx < H; sx++) {
        for (sy = 0; sy < W; sy++) {
            if (c[sx][sy] == '#') continue;
            visited[sx][sy] = true;
            walk(sx, sy, 1);
            visited[sx][sy] = false;
        }
    }
    cout << best << endl;
    return 0;
}
