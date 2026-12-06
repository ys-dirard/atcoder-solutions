#include <iostream>
#include <vector>
using namespace std;

int main() {
    int N;
    cin >> N;
    vector<long long> H(N);
    for (int i = 0; i < N; i++) cin >> H[i];

    long long T = 0;
    for (int i = 0; i < N; i++) {
        long long h = H[i];
        // 3 回続けて攻撃すると、T の 3 つの値のうちちょうど 1 つが 3 の倍数なので、合計 5 減る
        long long k = h / 5;
        T += 3 * k;
        h -= 5 * k;
        // 残り（4 以下）は 1 回ずつ動かす
        while (h > 0) {
            T++;
            if (T % 3 == 0) h -= 3;
            else h -= 1;
        }
    }
    cout << T << endl;
    return 0;
}
