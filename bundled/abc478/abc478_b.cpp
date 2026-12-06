#include <iostream>
#include <vector>
using namespace std;

int main() {
    int N, V;
    cin >> N >> V;
    vector<int> W(N + 1);  // 価格 i のトッピングを W[i] に入れるため 1 から使う
    for (int i = 1; i <= N; i++) cin >> W[i];

    int best = 0;
    for (int i = 1; i <= N; i++) {
        for (int j = i + 1; j <= N; j++) {
            for (int k = j + 1; k <= N; k++) {
                if (i + j + k <= V) {
                    int s = W[i] + W[j] + W[k];
                    if (s > best) best = s;
                }
            }
        }
    }
    cout << best << endl;
    return 0;
}
