// @problem https://atcoder.jp/contests/abc483/tasks/abc483_b
// @title ABC483 B - Flip Card Stack
// @summary 1〜N の番号のカードが表向きで上から順に積まれている
// @summary 「上から K 枚をまとめて裏返す（順序が逆になり、表裏も反転）」を Q 回行った後の並びと表裏を答える
// @summary N, Q ≤ 100
// @difficulty 75
// @tags シミュレーション, 配列
// @idea 上から K 枚を reverse してから符号を反転する（裏向きをマイナスで表す）
// @author ai-assisted
// @date 2026-12-09
// @article https://niwatori-techlab.com/articles/algo-003-simulation/
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int N, Q;
    cin >> N >> Q;
    vector<int> deck(N);  // deck[0] が一番上。裏向きはマイナスで表す
    for (int i = 0; i < N; i++) deck[i] = i + 1;

    for (int q = 0; q < Q; q++) {
        int K;
        cin >> K;
        reverse(deck.begin(), deck.begin() + K);           // 上から K 枚の順番を逆にする
        for (int i = 0; i < K; i++) deck[i] = -deck[i];    // 表裏を反転する
    }
    for (int i = 0; i < N; i++) cout << deck[i] << endl;
    return 0;
}
