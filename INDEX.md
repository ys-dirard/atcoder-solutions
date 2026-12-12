# 解いた問題の索引

38 問。`kp index` で作り直します（手で書き換えないでください）。まとめて見るなら [閲覧ページ](docs/index.html)（`kp open`）。

難易度: 灰 20　茶 7　緑 1　不明 10

## タグごと

### 基本

**全探索**（12）

- [ABC485 B - Faucets and Drains](problems/abc485/abc485_b.cpp)〔灰 74〕 N 個の蛇口と M 個の排水管のうちちょうど 1 つが詰まっている 「蛇口 i から入れた水が排水管 j から出るか」を o / x の表で与えられるので、詰まっているものを特定す
- [ABC425 B - Find Permutation 2](problems/abc425/abc425_b.cpp)〔灰 82〕 -1 か 1〜N の整数からなる長さ N の列 A A_i ≠ -1 の場所で P_i = A_i となる 1〜N の順列 P があれば 1 つ出力、なければ No N ≤ 10
- [ABC478 B - Topping](problems/abc478/abc478_b.cpp)〔灰 90〕 価格 i・嬉しさ W_i のトッピングが N 種類ある 価格の合計が V 以下になるよう相異なる 3 種類を選ぶとき、嬉しさの合計の最大値を答える N ≤ 100
- [ABC456 B - 456](problems/abc456/abc456_b.cpp)〔灰 96〕 各面に 1〜6 の数が書かれた 6 面のサイコロが 3 個ある（同じ数の面があってもよい） 3 個を振って 4, 5, 6 が 1 つずつ出る確率を答える
- [ABC479 C - Bento Packing](problems/abc479/abc479_c.cpp)（[ライブラリ版（util/bits.hpp）](problems/abc479/abc479_c.lib.cpp)）〔灰 276〕 N 個のおかず（おいしさ A_i、体積 B_i）から、体積の和が W 以下になるように選ぶ おいしさの和の最大値を答える（何も選ばなくてよい） N ≤ 20、W, A_i, B_i
- [ABC396 C - Buy Balls](problems/abc396/abc396_c.cpp)〔灰 291〕 価値 B_i の黒いボールが N 個、価値 W_j の白いボールが M 個ある（負もある） 黒の個数 ≥ 白の個数になるように選ぶとき、価値の合計の最大値を答える（0 個でもよい）
- [ABC361 C - Make Them Narrow](problems/abc361/abc361_c.cpp)〔灰 342〕 長さ N の数列 A から、ちょうど K 個を消す 残った要素の（最大値）−（最小値）の最小値を答える N ≤ 2×10^5、A_i ≤ 10^9
- [ABC341 C - Takahashi Gets Lost](problems/abc341/abc341_c.cpp)〔茶 406〕 陸（.）と海（#）のグリッドで、外周はすべて海 L・R・U・D の移動手順 T をたどった経路がすべて陸だったとき、今いるマスとしてあり得るものの個数を答える H, W, N ≤ 
- [ABC374 D - Laser Marking](problems/abc374/abc374_d.cpp)〔茶 694〕 (0, 0) から始め、N 本の線分を印字する。移動は速さ S、印字中は速さ T 全部印字する最小時間を答える（誤差 10^-6） N ≤ 6
- [鉄則本 A02 - Linear Search](problems/tessoku-book/tessoku_book_b.cpp)〔?〕 N 個の整数 A の中に整数 X があるかを判定し、Yes か No を出力する N ≤ 100、値は 100 以下
- [鉄則本 A05 - Three Cards](problems/tessoku-book/tessoku_book_e.cpp)〔?〕 赤・青・白の 3 枚のカードにそれぞれ 1 以上 N 以下の整数を書く 合計がちょうど K になる書き方の数を答える N ≤ 3000、K ≤ 9000
- [典型90 016 - Minimum Coins（★3）](problems/typical90/typical90_p.cpp)〔?〕 A 円・B 円・C 円の硬貨でちょうど N 円を払うとき、使う枚数の最小値を答える A, B, C, N ≤ 10^9。9999 枚以下で払えることが保証されている

**シミュレーション**（4）

- [ABC478 A - Grapes](problems/abc478/abc478_a.cpp)〔灰 18〕 M 粒のぶどうを、人 1, 2, …, N の順に 1 粒ずつ、なくなるまで繰り返し配る 各人がもらう粒数を答える N ≤ 100、M ≤ 10^4
- [ABC483 B - Flip Card Stack](problems/abc483/abc483_b.cpp)〔灰 75〕 1〜N の番号のカードが表向きで上から順に積まれている 「上から K 枚をまとめて裏返す（順序が逆になり、表裏も反転）」を Q 回行った後の並びと表裏を答える N, Q ≤ 100
- [ABC368 C - Triple Attack](problems/abc368/abc368_c.cpp)〔灰 368〕 体力 H_i の敵が N 人並んでいる。T を 1 増やして先頭の生きている敵を攻撃し、T が 3 の倍数なら 3、そうでなければ 1 減らす 全員の体力が 0 以下になったときの
- [ABC341 C - Takahashi Gets Lost](problems/abc341/abc341_c.cpp)〔茶 406〕 陸（.）と海（#）のグリッドで、外周はすべて海 L・R・U・D の移動手順 T をたどった経路がすべて陸だったとき、今いるマスとしてあり得るものの個数を答える H, W, N ≤ 

**文字列**（7）

- [ABC486 A - Phonetic Alphabet](problems/abc486/abc486_a.cpp)〔灰 21〕 A・B・C からなる長さ N の文字列 S の各文字を、Alpha・Bravo・Charlie に置き換えて空白区切りで出力する N ≤ 100
- [ABC479 B - Longest Rainy Streak](problems/abc479/abc479_b.cpp)〔灰 33〕 N 日間の天気が S（晴れ）と R（雨）の文字列で与えられる 雨が連続した日数の最大値を答える（雨がなければ 0） N ≤ 100
- [ABC329 C - Count xxx](problems/abc329/abc329_c.cpp)〔灰 205〕 文字列 S の部分文字列で、1 種類の文字だけのものの数（同じ文字列は 1 回） N ≤ 2×10^5
- [ABC433 C - 1122 Substring 2](problems/abc433/abc433_c.cpp)〔灰 259〕 数字の文字列 S の部分文字列で、前半が d の並び・後半が d+1 の並び（同じ長さ）のものの数（場所が違えば別） |S| ≤ 10^6
- [ABC302 C - Almost Equal](problems/abc302/abc302_c.cpp)〔茶 469〕 長さ M の相異なる文字列 N 個を並べ替え、隣どうしがちょうど 1 文字違うようにできるか N ≤ 8、M ≤ 5
- [ABC363 C - Avoid K Palindrome 2](problems/abc363/abc363_c.cpp)〔茶 602〕 長さ N の文字列 S を並べ替えた文字列（同じものは 1 回）のうち、長さ K の回文を含まないものの数 K ≤ N ≤ 10
- [典型90 002 - Encyclopedia of Parentheses（★3）](problems/typical90/typical90_b.cpp)（[ライブラリ版（util/bits.hpp、) の位置を N/2 個だけ選ぶ）](problems/typical90/typical90_b.lib.cpp)）〔?〕 長さ N の正しいカッコ列をすべて辞書順に出力（( が ) より前） N ≤ 20

**ソート**（9）

- [ABC323 B - Round-Robin Tournament](problems/abc323/abc323_b.cpp)〔灰 75〕 N 人の総当たり戦の結果が o / x の表で与えられる 勝ち数の多い順（同じなら番号の小さい順）に番号を出力する N ≤ 100
- [ABC456 B - 456](problems/abc456/abc456_b.cpp)〔灰 96〕 各面に 1〜6 の数が書かれた 6 面のサイコロが 3 個ある（同じ数の面があってもよい） 3 個を振って 4, 5, 6 が 1 つずつ出る確率を答える
- [ABC364 C - Minimum Glutton](problems/abc364/abc364_c.cpp)〔灰 189〕 甘さ A_i・しょっぱさ B_i の料理 N 個を好きな順に食べる。甘さの合計が X を超えるか、しょっぱさの合計が Y を超えた時点でやめる 食べる個数の最小値を答える N ≤ 
- [ABC448 C - Except and Min](problems/abc448/abc448_c.cpp)〔灰 262〕 整数 A_i が書かれた N 個のボールが袋にある。質問ごとに K 個（K ≤ 5）を取り出し、残ったボールの最小値を答えて戻す N ≤ 3×10^5、Q ≤ 2×10^5
- [ABC396 C - Buy Balls](problems/abc396/abc396_c.cpp)〔灰 291〕 価値 B_i の黒いボールが N 個、価値 W_j の白いボールが M 個ある（負もある） 黒の個数 ≥ 白の個数になるように選ぶとき、価値の合計の最大値を答える（0 個でもよい）
- [ABC361 C - Make Them Narrow](problems/abc361/abc361_c.cpp)〔灰 342〕 長さ N の数列 A から、ちょうど K 個を消す 残った要素の（最大値）−（最小値）の最小値を答える N ≤ 2×10^5、A_i ≤ 10^9
- [ABC321 C - 321-like Searcher](problems/abc321/abc321_c.cpp)（[ライブラリ版（util/bits.hpp）](problems/abc321/abc321_c.lib.cpp)）〔茶 591〕 各けたが上から狭義単調減少の正の整数のうち、K 番目に小さいものを答える K 番目は存在する
- [ABC308 C - Standings](problems/abc308/abc308_c.cpp)〔茶 605〕 N 人がコインを投げ、人 i は表 A_i 回・裏 B_i 回だった 成功率 A_i / (A_i + B_i) の高い順（同じなら番号の小さい順）に番号を出力する N ≤ 2×1
- [典型90 014 - We Used to Sing a Song Together（★3）](problems/typical90/typical90_n.cpp)〔?〕 数直線上に N 人の家と N 校の学校がある。全員が別々の学校に通うように組を決める 家から学校までの距離の合計の最小値を答える N ≤ 10^5、位置 ≤ 10^9

**配列**（2）

- [ABC483 B - Flip Card Stack](problems/abc483/abc483_b.cpp)〔灰 75〕 1〜N の番号のカードが表向きで上から順に積まれている 「上から K 枚をまとめて裏返す（順序が逆になり、表裏も反転）」を Q 回行った後の並びと表裏を答える N, Q ≤ 100
- [鉄則本 A02 - Linear Search](problems/tessoku-book/tessoku_book_b.cpp)〔?〕 N 個の整数 A の中に整数 X があるかを判定し、Yes か No を出力する N ≤ 100、値は 100 以下

**2 次元配列**（5）

- [ABC485 B - Faucets and Drains](problems/abc485/abc485_b.cpp)〔灰 74〕 N 個の蛇口と M 個の排水管のうちちょうど 1 つが詰まっている 「蛇口 i から入れた水が排水管 j から出るか」を o / x の表で与えられるので、詰まっているものを特定す
- [ABC341 C - Takahashi Gets Lost](problems/abc341/abc341_c.cpp)〔茶 406〕 陸（.）と海（#）のグリッドで、外周はすべて海 L・R・U・D の移動手順 T をたどった経路がすべて陸だったとき、今いるマスとしてあり得るものの個数を答える H, W, N ≤ 
- [ABC378 D - Count Simple Paths](problems/abc378/abc378_d.cpp)〔茶 587〕 H×W のマス目で、空きマスから上下左右に K 回移動し、障害物と同じマスを通らない方法の数 H, W ≤ 10、K ≤ 11
- [典型90 072 - Loop Railway Plan（★4）](problems/typical90/typical90_bt.cpp)〔?〕 H×W ≤ 16 のマス目（# は山）で、同じマスを通らずに出発マスへ戻る周回路（移動 3 回以上） 通るマスの数の最大値、なければ -1
- [典型90 004 - Cross Sum（★2）](problems/typical90/typical90_d.cpp)〔?〕 H × W のマス目の各マスについて、同じ行または同じ列にあるマス（自分を含む）の数の合計を答える H, W ≤ 2000

**連続**（5）

- [ABC479 B - Longest Rainy Streak](problems/abc479/abc479_b.cpp)〔灰 33〕 N 日間の天気が S（晴れ）と R（雨）の文字列で与えられる 雨が連続した日数の最大値を答える（雨がなければ 0） N ≤ 100
- [ABC329 C - Count xxx](problems/abc329/abc329_c.cpp)〔灰 205〕 文字列 S の部分文字列で、1 種類の文字だけのものの数（同じ文字列は 1 回） N ≤ 2×10^5
- [ABC413 C - Large Queue](problems/abc413/abc413_c.cpp)〔灰 229〕 空の列に「x を c 個末尾に追加」「先頭 k 個を削除して和を出力」の Q 個のクエリ Q ≤ 2×10^5、c, x, k ≤ 10^9
- [ABC433 C - 1122 Substring 2](problems/abc433/abc433_c.cpp)〔灰 259〕 数字の文字列 S の部分文字列で、前半が d の並び・後半が d+1 の並び（同じ長さ）のものの数（場所が違えば別） |S| ≤ 10^6
- [ABC369 C - Count Arithmetic Subarrays](problems/abc369/abc369_c.cpp)〔灰 323〕 長さ N の数列で、等差数列になる区間 (l, r) の数（長さ 1 も含む） N ≤ 2×10^5

**辞書順**（3）

- [ABC367 C - Enumerate Sequences](problems/abc367/abc367_c.cpp)〔灰 234〕 i 番目が 1〜R_i で、総和が K の倍数の長さ N の数列を辞書順にすべて出力 N ≤ 8、K ≤ 10、R_i ≤ 5
- [ABC473 D - Coefficient Stair](problems/abc473/abc473_d.cpp)〔緑 838〕 Σ i×A_i = K を満たす長さ N の非負整数列 A を辞書順にすべて出力 N ≤ 10、K ≤ 2×10^5、答えは 3×10^5 個以下
- [典型90 002 - Encyclopedia of Parentheses（★3）](problems/typical90/typical90_b.cpp)（[ライブラリ版（util/bits.hpp、) の位置を N/2 個だけ選ぶ）](problems/typical90/typical90_b.lib.cpp)）〔?〕 長さ N の正しいカッコ列をすべて辞書順に出力（( が ) より前） N ≤ 20

**区間**（2）

- [ABC369 C - Count Arithmetic Subarrays](problems/abc369/abc369_c.cpp)〔灰 323〕 長さ N の数列で、等差数列になる区間 (l, r) の数（長さ 1 も含む） N ≤ 2×10^5
- [ABC361 C - Make Them Narrow](problems/abc361/abc361_c.cpp)〔灰 342〕 長さ N の数列 A から、ちょうど K 個を消す 残った要素の（最大値）−（最小値）の最小値を答える N ≤ 2×10^5、A_i ≤ 10^9

**確率**（1）

- [ABC456 B - 456](problems/abc456/abc456_b.cpp)〔灰 96〕 各面に 1〜6 の数が書かれた 6 面のサイコロが 3 個ある（同じ数の面があってもよい） 3 個を振って 4, 5, 6 が 1 つずつ出る確率を答える

**貪欲**（3）

- [ABC364 C - Minimum Glutton](problems/abc364/abc364_c.cpp)〔灰 189〕 甘さ A_i・しょっぱさ B_i の料理 N 個を好きな順に食べる。甘さの合計が X を超えるか、しょっぱさの合計が Y を超えた時点でやめる 食べる個数の最小値を答える N ≤ 
- [ABC396 C - Buy Balls](problems/abc396/abc396_c.cpp)〔灰 291〕 価値 B_i の黒いボールが N 個、価値 W_j の白いボールが M 個ある（負もある） 黒の個数 ≥ 白の個数になるように選ぶとき、価値の合計の最大値を答える（0 個でもよい）
- [典型90 014 - We Used to Sing a Song Together（★3）](problems/typical90/typical90_n.cpp)〔?〕 数直線上に N 人の家と N 校の学校がある。全員が別々の学校に通うように組を決める 家から学校までの距離の合計の最小値を答える N ≤ 10^5、位置 ≤ 10^9

**計算量**（4）

- [ABC448 C - Except and Min](problems/abc448/abc448_c.cpp)〔灰 262〕 整数 A_i が書かれた N 個のボールが袋にある。質問ごとに K 個（K ≤ 5）を取り出し、残ったボールの最小値を答えて戻す N ≤ 3×10^5、Q ≤ 2×10^5
- [鉄則本 A05 - Three Cards](problems/tessoku-book/tessoku_book_e.cpp)〔?〕 赤・青・白の 3 枚のカードにそれぞれ 1 以上 N 以下の整数を書く 合計がちょうど K になる書き方の数を答える N ≤ 3000、K ≤ 9000
- [典型90 004 - Cross Sum（★2）](problems/typical90/typical90_d.cpp)〔?〕 H × W のマス目の各マスについて、同じ行または同じ列にあるマス（自分を含む）の数の合計を答える H, W ≤ 2000
- [典型90 016 - Minimum Coins（★3）](problems/typical90/typical90_p.cpp)〔?〕 A 円・B 円・C 円の硬貨でちょうど N 円を払うとき、使う枚数の最小値を答える A, B, C, N ≤ 10^9。9999 枚以下で払えることが保証されている

**入出力**（1）

- [ABC448 C - Except and Min](problems/abc448/abc448_c.cpp)〔灰 262〕 整数 A_i が書かれた N 個のボールが袋にある。質問ごとに K 個（K ≤ 5）を取り出し、残ったボールの最小値を答えて戻す N ≤ 3×10^5、Q ≤ 2×10^5

### 探索

**bit 全探索**（4）

- [ABC479 C - Bento Packing](problems/abc479/abc479_c.cpp)（[ライブラリ版（util/bits.hpp）](problems/abc479/abc479_c.lib.cpp)）〔灰 276〕 N 個のおかず（おいしさ A_i、体積 B_i）から、体積の和が W 以下になるように選ぶ おいしさの和の最大値を答える（何も選ばなくてよい） N ≤ 20、W, A_i, B_i
- [ABC321 C - 321-like Searcher](problems/abc321/abc321_c.cpp)（[ライブラリ版（util/bits.hpp）](problems/abc321/abc321_c.lib.cpp)）〔茶 591〕 各けたが上から狭義単調減少の正の整数のうち、K 番目に小さいものを答える K 番目は存在する
- [鉄則本 A04 - Binary Representation 1](problems/tessoku-book/tessoku_book_d.cpp)〔?〕 1 ≤ N ≤ 1000 を 2 進数で書き、10 けたになるよう左を 0 で埋めて出力
- [典型90 002 - Encyclopedia of Parentheses（★3）](problems/typical90/typical90_b.cpp)（[ライブラリ版（util/bits.hpp、) の位置を N/2 個だけ選ぶ）](problems/typical90/typical90_b.lib.cpp)）〔?〕 長さ N の正しいカッコ列をすべて辞書順に出力（( が ) より前） N ≤ 20

**順列全探索**（5）

- [ABC425 B - Find Permutation 2](problems/abc425/abc425_b.cpp)〔灰 82〕 -1 か 1〜N の整数からなる長さ N の列 A A_i ≠ -1 の場所で P_i = A_i となる 1〜N の順列 P があれば 1 つ出力、なければ No N ≤ 10
- [ABC302 C - Almost Equal](problems/abc302/abc302_c.cpp)〔茶 469〕 長さ M の相異なる文字列 N 個を並べ替え、隣どうしがちょうど 1 文字違うようにできるか N ≤ 8、M ≤ 5
- [ABC363 C - Avoid K Palindrome 2](problems/abc363/abc363_c.cpp)〔茶 602〕 長さ N の文字列 S を並べ替えた文字列（同じものは 1 回）のうち、長さ K の回文を含まないものの数 K ≤ N ≤ 10
- [ABC374 D - Laser Marking](problems/abc374/abc374_d.cpp)〔茶 694〕 (0, 0) から始め、N 本の線分を印字する。移動は速さ S、印字中は速さ T 全部印字する最小時間を答える（誤差 10^-6） N ≤ 6
- [典型90 032 - AtCoder Ekiden（★3）](problems/typical90/typical90_af.cpp)〔?〕 N 人が第 1〜N 区を 1 区ずつ走る。選手 i が第 j 区を走ると A_{i,j} 仲の悪い M 組は隣の区を走れない。合計時間の最小値、不可能なら -1 N ≤ 10

**再帰**（6）

- [ABC367 C - Enumerate Sequences](problems/abc367/abc367_c.cpp)〔灰 234〕 i 番目が 1〜R_i で、総和が K の倍数の長さ N の数列を辞書順にすべて出力 N ≤ 8、K ≤ 10、R_i ≤ 5
- [ABC378 D - Count Simple Paths](problems/abc378/abc378_d.cpp)〔茶 587〕 H×W のマス目で、空きマスから上下左右に K 回移動し、障害物と同じマスを通らない方法の数 H, W ≤ 10、K ≤ 11
- [ABC374 D - Laser Marking](problems/abc374/abc374_d.cpp)〔茶 694〕 (0, 0) から始め、N 本の線分を印字する。移動は速さ S、印字中は速さ T 全部印字する最小時間を答える（誤差 10^-6） N ≤ 6
- [ABC473 D - Coefficient Stair](problems/abc473/abc473_d.cpp)〔緑 838〕 Σ i×A_i = K を満たす長さ N の非負整数列 A を辞書順にすべて出力 N ≤ 10、K ≤ 2×10^5、答えは 3×10^5 個以下
- [ABC247 C - 1 2 1 3 1 2 1](problems/abc247/abc247_c.cpp)〔?〕 S_1 = (1)、S_n = S_{n-1}, n, S_{n-1}。S_N を空白区切りで出力 N ≤ 16
- [典型90 072 - Loop Railway Plan（★4）](problems/typical90/typical90_bt.cpp)〔?〕 H×W ≤ 16 のマス目（# は山）で、同じマスを通らずに出発マスへ戻る周回路（移動 3 回以上） 通るマスの数の最大値、なければ -1

**DFS**（4）

- [ABC367 C - Enumerate Sequences](problems/abc367/abc367_c.cpp)〔灰 234〕 i 番目が 1〜R_i で、総和が K の倍数の長さ N の数列を辞書順にすべて出力 N ≤ 8、K ≤ 10、R_i ≤ 5
- [ABC378 D - Count Simple Paths](problems/abc378/abc378_d.cpp)〔茶 587〕 H×W のマス目で、空きマスから上下左右に K 回移動し、障害物と同じマスを通らない方法の数 H, W ≤ 10、K ≤ 11
- [ABC473 D - Coefficient Stair](problems/abc473/abc473_d.cpp)〔緑 838〕 Σ i×A_i = K を満たす長さ N の非負整数列 A を辞書順にすべて出力 N ≤ 10、K ≤ 2×10^5、答えは 3×10^5 個以下
- [典型90 072 - Loop Railway Plan（★4）](problems/typical90/typical90_bt.cpp)〔?〕 H×W ≤ 16 のマス目（# は山）で、同じマスを通らずに出発マスへ戻る周回路（移動 3 回以上） 通るマスの数の最大値、なければ -1

### 累積・データ構造

**queue**（1）

- [ABC413 C - Large Queue](problems/abc413/abc413_c.cpp)〔灰 229〕 空の列に「x を c 個末尾に追加」「先頭 k 個を削除して和を出力」の Q 個のクエリ Q ≤ 2×10^5、c, x, k ≤ 10^9

### 数学

**整数**（3）

- [ABC368 C - Triple Attack](problems/abc368/abc368_c.cpp)〔灰 368〕 体力 H_i の敵が N 人並んでいる。T を 1 増やして先頭の生きている敵を攻撃し、T が 3 の倍数なら 3、そうでなければ 1 減らす 全員の体力が 0 以下になったときの
- [ABC308 C - Standings](problems/abc308/abc308_c.cpp)〔茶 605〕 N 人がコインを投げ、人 i は表 A_i 回・裏 B_i 回だった 成功率 A_i / (A_i + B_i) の高い順（同じなら番号の小さい順）に番号を出力する N ≤ 2×1
- [典型90 016 - Minimum Coins（★3）](problems/typical90/typical90_p.cpp)〔?〕 A 円・B 円・C 円の硬貨でちょうど N 円を払うとき、使う枚数の最小値を答える A, B, C, N ≤ 10^9。9999 枚以下で払えることが保証されている

## コンテストごと

- **abc247**: [C](problems/abc247/abc247_c.cpp)
- **abc302**: [C](problems/abc302/abc302_c.cpp)
- **abc308**: [C](problems/abc308/abc308_c.cpp)
- **abc321**: [C](problems/abc321/abc321_c.cpp)
- **abc323**: [B](problems/abc323/abc323_b.cpp)
- **abc329**: [C](problems/abc329/abc329_c.cpp)
- **abc341**: [C](problems/abc341/abc341_c.cpp)
- **abc361**: [C](problems/abc361/abc361_c.cpp)
- **abc363**: [C](problems/abc363/abc363_c.cpp)
- **abc364**: [C](problems/abc364/abc364_c.cpp)
- **abc367**: [C](problems/abc367/abc367_c.cpp)
- **abc368**: [C](problems/abc368/abc368_c.cpp)
- **abc369**: [C](problems/abc369/abc369_c.cpp)
- **abc374**: [D](problems/abc374/abc374_d.cpp)
- **abc378**: [D](problems/abc378/abc378_d.cpp)
- **abc396**: [C](problems/abc396/abc396_c.cpp)
- **abc413**: [C](problems/abc413/abc413_c.cpp)
- **abc425**: [B](problems/abc425/abc425_b.cpp)
- **abc433**: [C](problems/abc433/abc433_c.cpp)
- **abc448**: [C](problems/abc448/abc448_c.cpp)
- **abc456**: [B](problems/abc456/abc456_b.cpp)
- **abc473**: [D](problems/abc473/abc473_d.cpp)
- **abc478**: [A](problems/abc478/abc478_a.cpp)、[B](problems/abc478/abc478_b.cpp)
- **abc479**: [B](problems/abc479/abc479_b.cpp)、[C](problems/abc479/abc479_c.cpp)
- **abc483**: [B](problems/abc483/abc483_b.cpp)
- **abc485**: [B](problems/abc485/abc485_b.cpp)
- **abc486**: [A](problems/abc486/abc486_a.cpp)
- **tessoku-book**: [B](problems/tessoku-book/tessoku_book_b.cpp)、[D](problems/tessoku-book/tessoku_book_d.cpp)、[E](problems/tessoku-book/tessoku_book_e.cpp)
- **typical90**: [AF](problems/typical90/typical90_af.cpp)、[B](problems/typical90/typical90_b.cpp)、[BT](problems/typical90/typical90_bt.cpp)、[D](problems/typical90/typical90_d.cpp)、[N](problems/typical90/typical90_n.cpp)、[P](problems/typical90/typical90_p.cpp)
