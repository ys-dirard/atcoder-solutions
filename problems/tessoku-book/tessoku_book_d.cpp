// @problem https://atcoder.jp/contests/tessoku-book/tasks/tessoku_book_d
// @title 鉄則本 A04 - Binary Representation 1
// @summary 1 ≤ N ≤ 1000 を 2 進数で書き、10 けたになるよう左を 0 で埋めて出力
// @difficulty
// @tags bit 全探索
// @idea i = 9 から 0 へ N >> i & 1 を出力する
// @author ai-assisted
// @date 2026-12-14
// @article https://niwatori-techlab.com/articles/algo-006-bit-search/
#include <iostream>
using namespace std;

int main() {
    int N;
    cin >> N;
    for (int i = 9; i >= 0; i--) {   // 2^9 の位から 2^0 の位へ、上のけたから順に出す
        cout << (N >> i & 1);        // N の i けた目（0 か 1）
    }
    cout << endl;
    return 0;
}
