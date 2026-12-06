// @problem https://atcoder.jp/contests/abc478/tasks/abc478_a
// @title ABC478 A - Grapes
// @summary M 粒のぶどうを、人 1, 2, …, N の順に 1 粒ずつ、なくなるまで繰り返し配る
// @summary 各人がもらう粒数を答える
// @summary N ≤ 100、M ≤ 10^4
// @difficulty 18
// @tags シミュレーション
// @idea 1 粒ずつ順番に配り、最後の人の次は最初の人に戻す
// @idea i 粒目は (i mod N) 番目の人がもらう
// @author ai-assisted
// @date 2026-12-09
// @article https://niwatori-techlab.com/articles/algo-003-simulation/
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
