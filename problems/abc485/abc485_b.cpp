// @problem https://atcoder.jp/contests/abc485/tasks/abc485_b
// @title ABC485 B - Faucets and Drains
// @summary N 個の蛇口と M 個の排水管のうちちょうど 1 つが詰まっている
// @summary 「蛇口 i から入れた水が排水管 j から出るか」を o / x の表で与えられるので、詰まっているものを特定する
// @summary N, M ≤ 100
// @difficulty 74
// @tags 2 次元配列, 全探索
// @idea 行がすべて x なら蛇口、列がすべて x なら排水管が詰まっている
// @idea 行ごと・列ごとに全部見て調べる
// @author ai-assisted
// @date 2026-12-07
// @article https://niwatori-techlab.com/articles/algo-001-cpp-basics/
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
