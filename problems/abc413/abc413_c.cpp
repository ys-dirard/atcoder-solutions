// @problem https://atcoder.jp/contests/abc413/tasks/abc413_c
// @title ABC413 C - Large Queue
// @summary 空の列に「x を c 個末尾に追加」「先頭 k 個を削除して和を出力」の Q 個のクエリ
// @summary Q ≤ 2×10^5、c, x, k ≤ 10^9
// @difficulty 229
// @tags 連続, queue
// @idea (値, 個数) の組で持つ。先頭の組から min(k, 個数) ずつ取り、使い切ったら head を進める
// @idea 和は 10^18 まで。long long
// @author ai-assisted
// @date 2026-12-17
// @article https://niwatori-techlab.com/articles/algo-009-run-length/
#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;

int main() {
    int Q;
    cin >> Q;
    vector<pair<long long, long long>> blocks;   // (値 x, 個数 c) のかたまりを、入った順に並べる
    int head = 0;                                // まだ残っている先頭のかたまりの番号
    for (int q = 0; q < Q; q++) {
        int type;
        cin >> type;
        if (type == 1) {
            long long c, x;
            cin >> c >> x;
            blocks.push_back({x, c});            // x を c 個、1 つのかたまりとして足す
        } else {
            long long k;
            cin >> k;
            long long sum = 0;
            while (k > 0) {
                long long take = min(k, blocks[head].second);  // 先頭のかたまりから取る個数
                sum += take * blocks[head].first;
                blocks[head].second -= take;
                k -= take;
                if (blocks[head].second == 0) head++;          // 使い切ったら次のかたまりへ
            }
            cout << sum << '\n';
        }
    }
    return 0;
}
