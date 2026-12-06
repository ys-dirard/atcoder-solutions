// @problem https://atcoder.jp/contests/abc456/tasks/abc456_b
// @title ABC456 B - 456
// @summary 各面に 1〜6 の数が書かれた 6 面のサイコロが 3 個ある（同じ数の面があってもよい）
// @summary 3 個を振って 4, 5, 6 が 1 つずつ出る確率を答える
// @difficulty 96
// @tags 全探索, ソート, 確率
// @idea 出方 216 通りを全部数える
// @idea 3 つの目を並べ替えて (4,5,6) と比べると、順番を気にせず判定できる
// @author ai-assisted
// @date 2026-12-11
// @article https://niwatori-techlab.com/articles/algo-005-brute-force-sort/
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int A[3][6];
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 6; j++) cin >> A[i][j];

    int good = 0;                                   // 4, 5, 6 が 1 つずつ出る出方の数
    for (int a = 0; a < 6; a++) {                   // 1 個目のサイコロの面
        for (int b = 0; b < 6; b++) {               // 2 個目のサイコロの面
            for (int c = 0; c < 6; c++) {           // 3 個目のサイコロの面
                vector<int> v = {A[0][a], A[1][b], A[2][c]};
                sort(v.begin(), v.end());           // 小さい順にそろえる
                if (v[0] == 4 && v[1] == 5 && v[2] == 6) good++;
            }
        }
    }
    cout << fixed << setprecision(10) << good / 216.0 << endl;
    return 0;
}
