#include <iostream>
#include <vector>
using namespace std;

int main() {
    int N, X;
    cin >> N >> X;
    vector<int> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];

    bool found = false;  // X が見つかったら true にする
    for (int i = 0; i < N; i++) {
        if (A[i] == X) found = true;
    }

    if (found) cout << "Yes" << endl;
    else cout << "No" << endl;
    return 0;
}
