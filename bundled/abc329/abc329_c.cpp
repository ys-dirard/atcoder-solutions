#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int N;
    string S;
    cin >> N >> S;

    vector<int> longest(26, 0);   // longest[c]：文字 c が続いた長さの最大
    int i = 0;
    while (i < N) {
        int j = i;
        while (j < N && S[j] == S[i]) j++;     // S[i] と同じ文字が続く間、j を進める
        int len = j - i;                       // 同じ文字が len 個続いた
        int c = S[i] - 'a';
        if (len > longest[c]) longest[c] = len;
        i = j;                                 // 次のかたまりの先頭へ
    }
    long long ans = 0;
    for (int c = 0; c < 26; c++) ans += longest[c];
    cout << ans << endl;
    return 0;
}
