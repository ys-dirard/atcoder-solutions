// @problem https://atcoder.jp/contests/tessoku-book/tasks/tessoku_book_b
// @title 鉄則本 A02 - Linear Search
// @difficulty
// @tags 全探索, 配列
// @idea 配列を前から順に見て、X と等しい要素が 1 つでもあるかを調べる
// @author ai-assisted
// @date 2026-12-07
// @article https://niwatori-techlab.com/articles/algo-001-cpp-basics/
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int N, X;
    cin >> N >> X;
    vector<int> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];

    bool found = false;  // X が見つかったら true にする
    for (int i = 0; i < N; i++) {
        if (A[i] == X) found = true;
    }

    if (found) cout << "Yes" << endl;
    else cout << "No" << endl;
    return 0;
}
