// @problem https://atcoder.jp/contests/abc433/tasks/abc433_c
// @title ABC433 C - 1122 Substring 2
// @summary 数字の文字列 S の部分文字列で、前半が d の並び・後半が d+1 の並び（同じ長さ）のものの数（場所が違えば別）
// @summary |S| ≤ 10^6
// @difficulty 259
// @tags 連続, 文字列
// @idea 隣り合うかたまり (d, L1)、(d+1, L2) ごとに min(L1, L2) を足す
// @author ai-assisted
// @date 2026-12-17
// @article https://niwatori-techlab.com/articles/algo-009-run-length/
#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;

int main() {
    string S;
    cin >> S;
    int n = S.size();

    vector<pair<char, long long>> runs;   // (数字, 続いた長さ)
    int i = 0;
    while (i < n) {
        int j = i;
        while (j < n && S[j] == S[i]) j++;
        runs.push_back({S[i], j - i});
        i = j;
    }
    long long ans = 0;
    for (int k = 0; k + 1 < (int)runs.size(); k++) {
        if (runs[k].first + 1 == runs[k + 1].first) {        // 隣のかたまりの数字が 1 大きい
            ans += min(runs[k].second, runs[k + 1].second);  // 長さ 1, 2, ..., 短いほうまで作れる
        }
    }
    cout << ans << endl;
    return 0;
}
