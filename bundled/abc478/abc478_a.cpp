#include <iostream>
#include <vector>
using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    vector<int> cnt(N, 0);
    int person = 0;  // 次に配る人（0 から数える）
    for (int t = 0; t < M; t++) {
        cnt[person]++;
        person++;
        if (person == N) person = 0;  // 最後の人の次は最初の人
    }
    for (int i = 0; i < N; i++) cout << cnt[i] << endl;
    return 0;
}
