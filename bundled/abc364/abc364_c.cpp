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
