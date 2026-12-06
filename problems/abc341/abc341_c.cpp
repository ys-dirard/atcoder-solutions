// @problem https://atcoder.jp/contests/abc341/tasks/abc341_c
// @title ABC341 C - Takahashi Gets Lost
// @summary 陸（.）と海（#）のグリッドで、外周はすべて海
// @summary L・R・U・D の移動手順 T をたどった経路がすべて陸だったとき、今いるマスとしてあり得るものの個数を答える
// @summary H, W, N ≤ 500
// @difficulty 406
// @tags シミュレーション, 全探索, 2 次元配列
// @idea 陸のマスすべてを出発点として試し、手順どおりに動かして一度も海に入らないものを数える
// @idea 外周は海なので、はみ出す前に必ず止まる
// @author ai-assisted
// @date 2026-12-09
// @article https://niwatori-techlab.com/articles/algo-003-simulation/
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int H, W, N;
    cin >> H >> W >> N;
    string T;
    cin >> T;
    vector<string> S(H);
    for (int i = 0; i < H; i++) cin >> S[i];

    int answer = 0;
    for (int si = 0; si < H; si++) {
        for (int sj = 0; sj < W; sj++) {
            if (S[si][sj] == '#') continue;  // 海には不時着しない
            int i = si, j = sj;
            bool ok = true;
            for (int k = 0; k < N; k++) {
                if (T[k] == 'L') j--;
                if (T[k] == 'R') j++;
                if (T[k] == 'U') i--;
                if (T[k] == 'D') i++;
                if (S[i][j] == '#') {  // 外周は海なので、はみ出す前に必ず止まる
                    ok = false;
                    break;
                }
            }
            if (ok) answer++;
        }
    }
    cout << answer << endl;
    return 0;
}
