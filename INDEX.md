# 解いた問題の索引

20 問。`kp index` で作り直します（手で書き換えないでください）。まとめて見るなら [閲覧ページ](docs/index.html)（`kp open`）。

難易度: 灰 13　茶 2　不明 5

## タグごと

### 基本

**全探索**（9）

- [ABC485 B - Faucets and Drains](problems/abc485/abc485_b.cpp)〔灰 74〕 N 個の蛇口と M 個の排水管のうちちょうど 1 つが詰まっている 「蛇口 i から入れた水が排水管 j から出るか」を o / x の表で与えられるので、詰まっているものを特定す
- [ABC478 B - Topping](problems/abc478/abc478_b.cpp)〔灰 90〕 価格 i・嬉しさ W_i のトッピングが N 種類ある 価格の合計が V 以下になるよう相異なる 3 種類を選ぶとき、嬉しさの合計の最大値を答える N ≤ 100
- [ABC456 B - 456](problems/abc456/abc456_b.cpp)〔灰 96〕 各面に 1〜6 の数が書かれた 6 面のサイコロが 3 個ある（同じ数の面があってもよい） 3 個を振って 4, 5, 6 が 1 つずつ出る確率を答える
- [ABC396 C - Buy Balls](problems/abc396/abc396_c.cpp)〔灰 291〕 価値 B_i の黒いボールが N 個、価値 W_j の白いボールが M 個ある（負もある） 黒の個数 ≥ 白の個数になるように選ぶとき、価値の合計の最大値を答える（0 個でもよい）
- [ABC361 C - Make Them Narrow](problems/abc361/abc361_c.cpp)〔灰 342〕 長さ N の数列 A から、ちょうど K 個を消す 残った要素の（最大値）−（最小値）の最小値を答える N ≤ 2×10^5、A_i ≤ 10^9
- [ABC341 C - Takahashi Gets Lost](problems/abc341/abc341_c.cpp)〔茶 406〕 陸（.）と海（#）のグリッドで、外周はすべて海 L・R・U・D の移動手順 T をたどった経路がすべて陸だったとき、今いるマスとしてあり得るものの個数を答える H, W, N ≤ 
- [鉄則本 A02 - Linear Search](problems/tessoku-book/tessoku_book_b.cpp)〔?〕 N 個の整数 A の中に整数 X があるかを判定し、Yes か No を出力する N ≤ 100、値は 100 以下
- [鉄則本 A05 - Three Cards](problems/tessoku-book/tessoku_book_e.cpp)〔?〕 赤・青・白の 3 枚のカードにそれぞれ 1 以上 N 以下の整数を書く 合計がちょうど K になる書き方の数を答える N ≤ 3000、K ≤ 9000
- [典型90 016 - Minimum Coins（★3）](problems/typical90/typical90_p.cpp)〔?〕 A 円・B 円・C 円の硬貨でちょうど N 円を払うとき、使う枚数の最小値を答える A, B, C, N ≤ 10^9。9999 枚以下で払えることが保証されている

**シミュレーション**（4）

- [ABC478 A - Grapes](problems/abc478/abc478_a.cpp)〔灰 18〕 M 粒のぶどうを、人 1, 2, …, N の順に 1 粒ずつ、なくなるまで繰り返し配る 各人がもらう粒数を答える N ≤ 100、M ≤ 10^4
- [ABC483 B - Flip Card Stack](problems/abc483/abc483_b.cpp)〔灰 75〕 1〜N の番号のカードが表向きで上から順に積まれている 「上から K 枚をまとめて裏返す（順序が逆になり、表裏も反転）」を Q 回行った後の並びと表裏を答える N, Q ≤ 100
- [ABC368 C - Triple Attack](problems/abc368/abc368_c.cpp)〔灰 368〕 体力 H_i の敵が N 人並んでいる。T を 1 増やして先頭の生きている敵を攻撃し、T が 3 の倍数なら 3、そうでなければ 1 減らす 全員の体力が 0 以下になったときの
- [ABC341 C - Takahashi Gets Lost](problems/abc341/abc341_c.cpp)〔茶 406〕 陸（.）と海（#）のグリッドで、外周はすべて海 L・R・U・D の移動手順 T をたどった経路がすべて陸だったとき、今いるマスとしてあり得るものの個数を答える H, W, N ≤ 

**文字列**（2）

- [ABC486 A - Phonetic Alphabet](problems/abc486/abc486_a.cpp)〔灰 21〕 A・B・C からなる長さ N の文字列 S の各文字を、Alpha・Bravo・Charlie に置き換えて空白区切りで出力する N ≤ 100
- [ABC479 B - Longest Rainy Streak](problems/abc479/abc479_b.cpp)〔灰 33〕 N 日間の天気が S（晴れ）と R（雨）の文字列で与えられる 雨が連続した日数の最大値を答える（雨がなければ 0） N ≤ 100

**ソート**（8）

- [ABC323 B - Round-Robin Tournament](problems/abc323/abc323_b.cpp)〔灰 75〕 N 人の総当たり戦の結果が o / x の表で与えられる 勝ち数の多い順（同じなら番号の小さい順）に番号を出力する N ≤ 100
- [ABC456 B - 456](problems/abc456/abc456_b.cpp)〔灰 96〕 各面に 1〜6 の数が書かれた 6 面のサイコロが 3 個ある（同じ数の面があってもよい） 3 個を振って 4, 5, 6 が 1 つずつ出る確率を答える
- [ABC364 C - Minimum Glutton](problems/abc364/abc364_c.cpp)〔灰 189〕 甘さ A_i・しょっぱさ B_i の料理 N 個を好きな順に食べる。甘さの合計が X を超えるか、しょっぱさの合計が Y を超えた時点でやめる 食べる個数の最小値を答える N ≤ 
- [ABC448 C - Except and Min](problems/abc448/abc448_c.cpp)〔灰 262〕 整数 A_i が書かれた N 個のボールが袋にある。質問ごとに K 個（K ≤ 5）を取り出し、残ったボールの最小値を答えて戻す N ≤ 3×10^5、Q ≤ 2×10^5
- [ABC396 C - Buy Balls](problems/abc396/abc396_c.cpp)〔灰 291〕 価値 B_i の黒いボールが N 個、価値 W_j の白いボールが M 個ある（負もある） 黒の個数 ≥ 白の個数になるように選ぶとき、価値の合計の最大値を答える（0 個でもよい）
- [ABC361 C - Make Them Narrow](problems/abc361/abc361_c.cpp)〔灰 342〕 長さ N の数列 A から、ちょうど K 個を消す 残った要素の（最大値）−（最小値）の最小値を答える N ≤ 2×10^5、A_i ≤ 10^9
- [ABC308 C - Standings](problems/abc308/abc308_c.cpp)〔茶 605〕 N 人がコインを投げ、人 i は表 A_i 回・裏 B_i 回だった 成功率 A_i / (A_i + B_i) の高い順（同じなら番号の小さい順）に番号を出力する N ≤ 2×1
- [典型90 014 - We Used to Sing a Song Together（★3）](problems/typical90/typical90_n.cpp)〔?〕 数直線上に N 人の家と N 校の学校がある。全員が別々の学校に通うように組を決める 家から学校までの距離の合計の最小値を答える N ≤ 10^5、位置 ≤ 10^9

**配列**（2）

- [ABC483 B - Flip Card Stack](problems/abc483/abc483_b.cpp)〔灰 75〕 1〜N の番号のカードが表向きで上から順に積まれている 「上から K 枚をまとめて裏返す（順序が逆になり、表裏も反転）」を Q 回行った後の並びと表裏を答える N, Q ≤ 100
- [鉄則本 A02 - Linear Search](problems/tessoku-book/tessoku_book_b.cpp)〔?〕 N 個の整数 A の中に整数 X があるかを判定し、Yes か No を出力する N ≤ 100、値は 100 以下

**2 次元配列**（3）

- [ABC485 B - Faucets and Drains](problems/abc485/abc485_b.cpp)〔灰 74〕 N 個の蛇口と M 個の排水管のうちちょうど 1 つが詰まっている 「蛇口 i から入れた水が排水管 j から出るか」を o / x の表で与えられるので、詰まっているものを特定す
- [ABC341 C - Takahashi Gets Lost](problems/abc341/abc341_c.cpp)〔茶 406〕 陸（.）と海（#）のグリッドで、外周はすべて海 L・R・U・D の移動手順 T をたどった経路がすべて陸だったとき、今いるマスとしてあり得るものの個数を答える H, W, N ≤ 
- [典型90 004 - Cross Sum（★2）](problems/typical90/typical90_d.cpp)〔?〕 H × W のマス目の各マスについて、同じ行または同じ列にあるマス（自分を含む）の数の合計を答える H, W ≤ 2000

**連続**（1）

- [ABC479 B - Longest Rainy Streak](problems/abc479/abc479_b.cpp)〔灰 33〕 N 日間の天気が S（晴れ）と R（雨）の文字列で与えられる 雨が連続した日数の最大値を答える（雨がなければ 0） N ≤ 100

**区間**（1）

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

### 数学

**整数**（3）

- [ABC368 C - Triple Attack](problems/abc368/abc368_c.cpp)〔灰 368〕 体力 H_i の敵が N 人並んでいる。T を 1 増やして先頭の生きている敵を攻撃し、T が 3 の倍数なら 3、そうでなければ 1 減らす 全員の体力が 0 以下になったときの
- [ABC308 C - Standings](problems/abc308/abc308_c.cpp)〔茶 605〕 N 人がコインを投げ、人 i は表 A_i 回・裏 B_i 回だった 成功率 A_i / (A_i + B_i) の高い順（同じなら番号の小さい順）に番号を出力する N ≤ 2×1
- [典型90 016 - Minimum Coins（★3）](problems/typical90/typical90_p.cpp)〔?〕 A 円・B 円・C 円の硬貨でちょうど N 円を払うとき、使う枚数の最小値を答える A, B, C, N ≤ 10^9。9999 枚以下で払えることが保証されている

## コンテストごと

- **abc308**: [C](problems/abc308/abc308_c.cpp)
- **abc323**: [B](problems/abc323/abc323_b.cpp)
- **abc341**: [C](problems/abc341/abc341_c.cpp)
- **abc361**: [C](problems/abc361/abc361_c.cpp)
- **abc364**: [C](problems/abc364/abc364_c.cpp)
- **abc368**: [C](problems/abc368/abc368_c.cpp)
- **abc396**: [C](problems/abc396/abc396_c.cpp)
- **abc448**: [C](problems/abc448/abc448_c.cpp)
- **abc456**: [B](problems/abc456/abc456_b.cpp)
- **abc478**: [A](problems/abc478/abc478_a.cpp)、[B](problems/abc478/abc478_b.cpp)
- **abc479**: [B](problems/abc479/abc479_b.cpp)
- **abc483**: [B](problems/abc483/abc483_b.cpp)
- **abc485**: [B](problems/abc485/abc485_b.cpp)
- **abc486**: [A](problems/abc486/abc486_a.cpp)
- **tessoku-book**: [B](problems/tessoku-book/tessoku_book_b.cpp)、[E](problems/tessoku-book/tessoku_book_e.cpp)
- **typical90**: [D](problems/typical90/typical90_d.cpp)、[N](problems/typical90/typical90_n.cpp)、[P](problems/typical90/typical90_p.cpp)
