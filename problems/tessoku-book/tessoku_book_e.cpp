// @problem https://atcoder.jp/contests/tessoku-book/tasks/tessoku_book_e
// @title 鉄則本 A05 - Three Cards
// @summary 赤・青・白の 3 枚のカードにそれぞれ 1 以上 N 以下の整数を書く
// @summary 合計がちょうど K になる書き方の数を答える
// @summary N ≤ 3000、K ≤ 9000
// @difficulty
// @tags 全探索, 計算量
// @idea 赤と白を決めると青は K - 赤 - 白 で 1 通りに決まる
// @idea 3 重ループを 2 重ループにして O(N^2) にする
// @author ai-assisted
// @date 2026-12-08
// @article https://niwatori-techlab.com/articles/algo-002-brute-force/
#include <iostream>
using namespace std;

int main() {
    int N, K;
    cin >> N >> K;
    long long count = 0;
    for (int r = 1; r <= N; r++) {
        for (int b = 1; b <= N; b++) {
            int w = K - r - b;           // 白は残りで決まる
            if (1 <= w && w <= N) count++;
        }
    }
    cout << count << endl;
    return 0;
}
