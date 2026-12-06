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
