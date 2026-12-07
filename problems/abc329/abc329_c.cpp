// @problem https://atcoder.jp/contests/abc329/tasks/abc329_c
// @title ABC329 C - Count xxx
// @summary 文字列 S の部分文字列で、1 種類の文字だけのものの数（同じ文字列は 1 回）
// @summary N ≤ 2×10^5
// @difficulty 205
// @tags 連続, 文字列
// @idea 文字ごとに、続いた長さの最大を足す（長さ L のかたまりから長さ 1〜L が取れる）
// @author ai-assisted
// @date 2026-12-17
// @article https://niwatori-techlab.com/articles/algo-009-run-length/
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int N;
    string S;
    cin >> N >> S;

    vector<int> longest(26, 0);   // longest[c]：文字 c が続いた長さの最大
    int i = 0;
    while (i < N) {
        int j = i;
        while (j < N && S[j] == S[i]) j++;     // S[i] と同じ文字が続く間、j を進める
        int len = j - i;                       // 同じ文字が len 個続いた
        int c = S[i] - 'a';
        if (len > longest[c]) longest[c] = len;
        i = j;                                 // 次のかたまりの先頭へ
    }
    long long ans = 0;
    for (int c = 0; c < 26; c++) ans += longest[c];
    cout << ans << endl;
    return 0;
}
