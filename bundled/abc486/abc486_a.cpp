#include <iostream>
#include <string>
using namespace std;

int main() {
    int N;
    string S;
    cin >> N >> S;
    for (int i = 0; i < N; i++) {
        if (i > 0) cout << ' ';  // 2 つ目からは前に空白を入れる
        if (S[i] == 'A') cout << "Alpha";
        else if (S[i] == 'B') cout << "Bravo";
        else cout << "Charlie";
    }
    cout << endl;
    return 0;
}
