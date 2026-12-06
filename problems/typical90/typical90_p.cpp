// @problem https://atcoder.jp/contests/typical90/tasks/typical90_p
// @title 典型90 016 - Minimum Coins（★3）
// @summary A 円・B 円・C 円の硬貨でちょうど N 円を払うとき、使う枚数の最小値を答える
// @summary A, B, C, N ≤ 10^9。9999 枚以下で払えることが保証されている
// @difficulty
// @tags 全探索, 計算量, 整数
// @idea A 円と B 円の枚数を決めると、残りを C 円で払えるかは割り切れるかで分かる
// @idea 合計 9999 枚以下なので a + b <= 9999 の範囲だけ試す。残りが負になったら break
// @author ai-assisted
// @date 2026-12-08
// @article https://niwatori-techlab.com/articles/algo-002-brute-force/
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
