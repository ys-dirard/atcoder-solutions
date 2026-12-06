#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int H, W, N;
    cin >> H >> W >> N;
    string T;
    cin >> T;
    vector<string> S(H);
    for (int i = 0; i < H; i++) cin >> S[i];

    int answer = 0;
    for (int si = 0; si < H; si++) {
        for (int sj = 0; sj < W; sj++) {
            if (S[si][sj] == '#') continue;  // 海には不時着しない
            int i = si, j = sj;
            bool ok = true;
            for (int k = 0; k < N; k++) {
                if (T[k] == 'L') j--;
                if (T[k] == 'R') j++;
                if (T[k] == 'U') i--;
                if (T[k] == 'D') i++;
                if (S[i][j] == '#') {  // 外周は海なので、はみ出す前に必ず止まる
                    ok = false;
                    break;
                }
            }
            if (ok) answer++;
        }
    }
    cout << answer << endl;
    return 0;
}
