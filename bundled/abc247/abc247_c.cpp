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
