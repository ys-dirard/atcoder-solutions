#include <iostream>
using namespace std;

int main() {
    int N;
    cin >> N;
    for (int i = 9; i >= 0; i--) {   // 2^9 の位から 2^0 の位へ、上のけたから順に出す
        cout << (N >> i & 1);        // N の i けた目（0 か 1）
    }
    cout << endl;
    return 0;
}
