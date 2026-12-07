// @problem https://atcoder.jp/contests/abc363/tasks/abc363_c
// @title ABC363 C - Avoid K Palindrome 2
// @summary 長さ N の文字列 S を並べ替えた文字列（同じものは 1 回）のうち、長さ K の回文を含まないものの数
// @summary K ≤ N ≤ 10
// @difficulty 602
// @tags 順列全探索, 文字列
// @idea sort した文字列から next_permutation すると、同じ文字列は 1 回ずつしか作られない
// @idea 各開始位置で両端から比べて回文を判定
// @author ai-assisted
// @date 2026-12-15
// @article https://niwatori-techlab.com/articles/algo-007-permutation/
#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

int main() {
    int N, K;
    string S;
    cin >> N >> K >> S;

    sort(S.begin(), S.end());            // 小さい順から始めると、同じ並びを 1 回ずつ数えられる
    int count = 0;
    do {
        bool hasPal = false;             // 長さ K の回文を含むか
        for (int i = 0; i + K <= N && !hasPal; i++) {
            bool pal = true;             // S[i] 〜 S[i + K - 1] が回文か
            for (int j = 0; j < K / 2; j++) {
                if (S[i + j] != S[i + K - 1 - j]) { pal = false; break; }
            }
            if (pal) hasPal = true;
        }
        if (!hasPal) count++;
    } while (next_permutation(S.begin(), S.end()));
    cout << count << endl;
    return 0;
}
