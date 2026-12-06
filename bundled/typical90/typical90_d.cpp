#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int H, W;
    cin >> H >> W;
    vector<vector<int>> A(H, vector<int>(W));
    for (int i = 0; i < H; i++)
        for (int j = 0; j < W; j++) cin >> A[i][j];

    vector<int> row(H, 0), col(W, 0);  // 行の合計と列の合計を先に作る
    for (int i = 0; i < H; i++)
        for (int j = 0; j < W; j++) {
            row[i] += A[i][j];
            col[j] += A[i][j];
        }

    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            if (j > 0) cout << ' ';
            cout << row[i] + col[j] - A[i][j];  // 自分は 2 回数えたので 1 回引く
        }
        cout << '\n';
    }
    return 0;
}
