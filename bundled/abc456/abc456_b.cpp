#include <algorithm>
#include <iomanip>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int A[3][6];
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 6; j++) cin >> A[i][j];

    int good = 0;                                   // 4, 5, 6 が 1 つずつ出る出方の数
    for (int a = 0; a < 6; a++) {                   // 1 個目のサイコロの面
        for (int b = 0; b < 6; b++) {               // 2 個目のサイコロの面
            for (int c = 0; c < 6; c++) {           // 3 個目のサイコロの面
                vector<int> v = {A[0][a], A[1][b], A[2][c]};
                sort(v.begin(), v.end());           // 小さい順にそろえる
                if (v[0] == 4 && v[1] == 5 && v[2] == 6) good++;
            }
        }
    }
    cout << fixed << setprecision(10) << good / 216.0 << endl;
    return 0;
}
