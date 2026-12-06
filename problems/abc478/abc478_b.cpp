// @problem https://atcoder.jp/contests/abc478/tasks/abc478_b
// @title ABC478 B - Topping
// @summary 価格 i・嬉しさ W_i のトッピングが N 種類ある
// @summary 価格の合計が V 以下になるよう相異なる 3 種類を選ぶとき、嬉しさの合計の最大値を答える
// @summary N ≤ 100
// @difficulty 90
// @tags 全探索
// @idea 価格が i のトッピングは i 円。i<j<k の 3 つを全部試し、価格の合計が V 以下のものの嬉しさの最大
// @author ai-assisted
// @date 2026-12-08
// @article https://niwatori-techlab.com/articles/algo-002-brute-force/
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int N, V;
    cin >> N >> V;
    vector<int> W(N + 1);  // 価格 i のトッピングを W[i] に入れるため 1 から使う
    for (int i = 1; i <= N; i++) cin >> W[i];

    int best = 0;
    for (int i = 1; i <= N; i++) {
        for (int j = i + 1; j <= N; j++) {
            for (int k = j + 1; k <= N; k++) {
                if (i + j + k <= V) {
                    int s = W[i] + W[j] + W[k];
                    if (s > best) best = s;
                }
            }
        }
    }
    cout << best << endl;
    return 0;
}
