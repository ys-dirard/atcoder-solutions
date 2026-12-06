// @problem https://atcoder.jp/contests/abc486/tasks/abc486_a
// @title ABC486 A - Phonetic Alphabet
// @summary A・B・C からなる長さ N の文字列 S の各文字を、Alpha・Bravo・Charlie に置き換えて空白区切りで出力する
// @summary N ≤ 100
// @difficulty 21
// @tags 文字列
// @idea 1 文字ずつ対応する単語に置き換える
// @idea 2 つ目以降の単語の前にだけ空白を出す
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
    for (int i = 0; i < N; i++) {
        if (i > 0) cout << ' ';  // 2 つ目からは前に空白を入れる
        if (S[i] == 'A') cout << "Alpha";
        else if (S[i] == 'B') cout << "Bravo";
        else cout << "Charlie";
    }
    cout << endl;
    return 0;
}
