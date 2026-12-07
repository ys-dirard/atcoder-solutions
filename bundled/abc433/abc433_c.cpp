#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;

int main() {
    string S;
    cin >> S;
    int n = S.size();

    vector<pair<char, long long>> runs;   // (数字, 続いた長さ)
    int i = 0;
    while (i < n) {
        int j = i;
        while (j < n && S[j] == S[i]) j++;
        runs.push_back({S[i], j - i});
        i = j;
    }
    long long ans = 0;
    for (int k = 0; k + 1 < (int)runs.size(); k++) {
        if (runs[k].first + 1 == runs[k + 1].first) {        // 隣のかたまりの数字が 1 大きい
            ans += min(runs[k].second, runs[k + 1].second);  // 長さ 1, 2, ..., 短いほうまで作れる
        }
    }
    cout << ans << endl;
    return 0;
}
