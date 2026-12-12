// @problem https://atcoder.jp/contests/abc321/tasks/abc321_c
// @title ABC321 C - 321-like Searcher
// @variant ライブラリなし
// @summary 各けたが上から狭義単調減少の正の整数のうち、K 番目に小さいものを答える
// @summary K 番目は存在する
// @difficulty 591
// @tags bit 全探索, ソート
// @idea 使う数字の組（0〜9 の部分集合）と 1 対 1。2^10 通りを作り、0 だけの場合を除いて並べ替える
// @idea 最大 9876543210 なので long long
// @author ai-assisted
// @date 2026-12-14
// @article https://niwatori-techlab.com/articles/algo-006-bit-search/
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int K;
    cin >> K;
    vector<long long> nums;
    for (int mask = 1; mask < (1 << 10); mask++) {   // 0〜9 の数字のうち、どれを使うか
        long long x = 0;
        for (int d = 9; d >= 0; d--) {               // 大きい数字から順に並べる
            if (mask >> d & 1) x = x * 10 + d;
        }
        if (x > 0) nums.push_back(x);               // 0 だけを選んだときの 0 は正の整数ではない
    }
    sort(nums.begin(), nums.end());
    cout << nums[K - 1] << endl;                     // K 番目（0 から数えると K - 1 番目）
    return 0;
}
