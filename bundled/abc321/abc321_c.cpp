#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int K;
    cin >> K;
    vector<long long> nums;
    for (int mask = 1; mask < (1 << 10); mask++) {   // 0〜9 の数字のうち、どれを使うか
        long long x = 0;
        for (int d = 9; d >= 0; d--) {               // 大きい数字から順に並べる
            if (mask >> d & 1) x = x * 10 + d;
        }
        if (x > 0) nums.push_back(x);               // 0 だけを選んだときの 0 は正の整数ではない
    }
    sort(nums.begin(), nums.end());
    cout << nums[K - 1] << endl;                     // K 番目（0 から数えると K - 1 番目）
    return 0;
}
