// @problem https://atcoder.jp/contests/abc479/tasks/abc479_b
// @title ABC479 B - Longest Rainy Streak
// @summary N 日間の天気が S（晴れ）と R（雨）の文字列で与えられる
// @summary 雨が連続した日数の最大値を答える（雨がなければ 0）
// @summary N ≤ 100
// @difficulty 33
// @tags 文字列, 連続
// @idea 今の連続日数 cur と、ここまでの最大 best を持ちながら 1 日ずつ更新する
// @idea 晴れたら cur を 0 に戻す
// @author ai-assisted
// @date 2026-12-07
// @article https://niwatori-techlab.com/articles/algo-001-cpp-basics/
#include <iostream>
#include <string>
using namespace std;

int main() {
    int N;
    string S;
    cin >> N >> S;
    int cur = 0;   // 今続いている雨の日数
    int best = 0;  // これまでの最大
    for (int i = 0; i < N; i++) {
        if (S[i] == 'R') {
            cur++;
            if (cur > best) best = cur;
        } else {
            cur = 0;  // 晴れたら数え直し
        }
    }
    cout << best << endl;
    return 0;
}
