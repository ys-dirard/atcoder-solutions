#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    vector<string> S(N);
    for (int i = 0; i < N; i++) cin >> S[i];

    // 行 i がすべて x なら、蛇口 i が詰まっている
    for (int i = 0; i < N; i++) {
        bool allX = true;
        for (int j = 0; j < M; j++) {
            if (S[i][j] == 'o') allX = false;
        }
        if (allX) {
            cout << "Faucet " << i + 1 << endl;
            return 0;
        }
    }
    // 列 j がすべて x なら、排水管 j が詰まっている
    for (int j = 0; j < M; j++) {
        bool allX = true;
        for (int i = 0; i < N; i++) {
            if (S[i][j] == 'o') allX = false;
        }
        if (allX) {
            cout << "Drain " << j + 1 << endl;
            return 0;
        }
    }
    return 0;
}
