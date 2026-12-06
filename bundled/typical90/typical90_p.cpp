#include <iostream>
using namespace std;

int main() {
    long long N, A, B, C;
    cin >> N >> A >> B >> C;
    long long best = 9999;  // 9999 枚以下で払えることが保証されている
    for (long long a = 0; a <= 9999; a++) {
        for (long long b = 0; a + b <= 9999; b++) {
            long long rest = N - a * A - b * B;  // C 円硬貨で払う残り
            if (rest < 0) break;                 // b を増やすと rest は減る一方
            if (rest % C == 0) {
                long long total = a + b + rest / C;
                if (total < best) best = total;
            }
        }
    }
    cout << best << endl;
    return 0;
}
