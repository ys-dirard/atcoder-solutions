// @problem https://atcoder.jp/contests/abc247/tasks/abc247_c
// @title ABC247 C - 1 2 1 3 1 2 1
// @summary S_1 = (1)、S_n = S_{n-1}, n, S_{n-1}。S_N を空白区切りで出力
// @summary N ≤ 16
// @difficulty
// @tags 再帰
// @idea write(n)：write(n-1)、n を追加、write(n-1)。n = 1 で 1 を追加して終わる
// @idea 長さは 2^N − 1
// @author ai-assisted
// @date 2026-12-16
// @article https://niwatori-techlab.com/articles/algo-008-recursion/
#include <iostream>
#include <vector>
using namespace std;

vector<int> out;   // 出力する数を順にためる

// S_n を out の後ろに書き足す
void write(int n) {
    if (n == 1) {          // S_1 は「1」だけ
        out.push_back(1);
        return;
    }
    write(n - 1);          // S_{n-1}
    out.push_back(n);      // n
    write(n - 1);          // S_{n-1}
}

int main() {
    int N;
    cin >> N;
    write(N);
    for (int i = 0; i < (int)out.size(); i++) {
        cout << out[i] << (i + 1 < (int)out.size() ? ' ' : '\n');
    }
    return 0;
}
