#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

int main() {
    int N, K;
    string S;
    cin >> N >> K >> S;

    sort(S.begin(), S.end());            // 小さい順から始めると、同じ並びを 1 回ずつ数えられる
    int count = 0;
    do {
        bool hasPal = false;             // 長さ K の回文を含むか
        for (int i = 0; i + K <= N && !hasPal; i++) {
            bool pal = true;             // S[i] 〜 S[i + K - 1] が回文か
            for (int j = 0; j < K / 2; j++) {
                if (S[i + j] != S[i + K - 1 - j]) { pal = false; break; }
            }
            if (pal) hasPal = true;
        }
        if (!hasPal) count++;
    } while (next_permutation(S.begin(), S.end()));
    cout << count << endl;
    return 0;
}
