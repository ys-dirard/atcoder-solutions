#include <iostream>
#include <string>
using namespace std;

int main() {
    int N;
    string S;
    cin >> N >> S;
    int cur = 0;   // 今続いている雨の日数
    int best = 0;  // これまでの最大
    for (int i = 0; i < N; i++) {
        if (S[i] == 'R') {
            cur++;
            if (cur > best) best = cur;
        } else {
            cur = 0;  // 晴れたら数え直し
        }
    }
    cout << best << endl;
    return 0;
}
