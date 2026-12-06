// @problem https://atcoder.jp/contests/abc364/tasks/abc364_c
// @title ABC364 C - Minimum Glutton
// @summary 甘さ A_i・しょっぱさ B_i の料理 N 個を好きな順に食べる。甘さの合計が X を超えるか、しょっぱさの合計が Y を超えた時点でやめる
// @summary 食べる個数の最小値を答える
// @summary N ≤ 2×10^5、X, Y ≤ 2×10^14
// @difficulty 189
// @tags ソート, 貪欲
// @idea 甘さだけでやめさせるなら甘い順、しょっぱさだけならしょっぱい順が最善
// @idea それぞれで超える個数を求めて小さいほう
// @author ai-assisted
// @date 2026-12-10
// @article https://niwatori-techlab.com/articles/algo-004-sort/
#include <algorithm>
#include <functional>
#include <iostream>
#include <vector>
using namespace std;

// 値の大きい順に食べたとき、合計が limit を超えるのは何個目か（最後まで超えなければ N 個）
int countEat(vector<long long> v, long long limit) {
    sort(v.begin(), v.end(), greater<long long>());  // 大きい順に並べる
    long long sum = 0;
    for (int i = 0; i < (int)v.size(); i++) {
        sum += v[i];
        if (sum > limit) return i + 1;               // i + 1 個食べたところで超えた
    }
    return v.size();                                 // 全部食べても超えない
}

int main() {
    int N;
    long long X, Y;
    cin >> N >> X >> Y;
    vector<long long> A(N), B(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    for (int i = 0; i < N; i++) cin >> B[i];
    cout << min(countEat(A, X), countEat(B, Y)) << endl;
    return 0;
}
