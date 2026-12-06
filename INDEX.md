# 解いた問題の索引

20 問。`kp index` で作り直します（手で書き換えないでください）。まとめて見るなら [閲覧ページ](docs/index.html)（`kp open`）。

難易度: 灰 13　茶 2　不明 5

## タグごと

### 基本

**全探索**（9）

- [ABC485 B - Faucets and Drains](problems/abc485/abc485_b.cpp)〔灰 74〕 行がすべて x なら蛇口、列がすべて x なら排水管が詰まっている 行ごと・列ごとに全部見て調べる
- [ABC478 B - Topping](problems/abc478/abc478_b.cpp)〔灰 90〕 価格が i のトッピングは i 円。i<j<k の 3 つを全部試し、価格の合計が V 以下のものの嬉しさの最大
- [ABC456 B - 456](problems/abc456/abc456_b.cpp)〔灰 96〕 出方 216 通りを全部数える 3 つの目を並べ替えて (4,5,6) と比べると、順番を気にせず判定できる
- [ABC396 C - Buy Balls](problems/abc396/abc396_c.cpp)〔灰 291〕 黒の個数 k を全部試す 黒は大きい順に k 個、白は大きい順に k 個まで正のものだけ。k を増やすときは差だけ足す
- [ABC361 C - Make Them Narrow](problems/abc361/abc361_c.cpp)〔灰 342〕 最大と最小は並び順によらないので並べ替えてよい 残すのは並べた後の連続した N-K 個。K+1 通りの区間の幅の最小
- [ABC341 C - Takahashi Gets Lost](problems/abc341/abc341_c.cpp)〔茶 406〕 陸のマスすべてを出発点として試し、手順どおりに動かして一度も海に入らないものを数える 外周は海なので、はみ出す前に必ず止まる
- [鉄則本 A02 - Linear Search](problems/tessoku-book/tessoku_book_b.cpp)〔?〕 配列を前から順に見て、X と等しい要素が 1 つでもあるかを調べる
- [鉄則本 A05 - Three Cards](problems/tessoku-book/tessoku_book_e.cpp)〔?〕 赤と白を決めると青は K - 赤 - 白 で 1 通りに決まる 3 重ループを 2 重ループにして O(N^2) にする
- [典型90 016 - Minimum Coins（★3）](problems/typical90/typical90_p.cpp)〔?〕 A 円と B 円の枚数を決めると、残りを C 円で払えるかは割り切れるかで分かる 合計 9999 枚以下なので a + b <= 9999 の範囲だけ試す。残り

**シミュレーション**（4）

- [ABC478 A - Grapes](problems/abc478/abc478_a.cpp)〔灰 18〕 1 粒ずつ順番に配り、最後の人の次は最初の人に戻す i 粒目は (i mod N) 番目の人がもらう
- [ABC483 B - Flip Card Stack](problems/abc483/abc483_b.cpp)〔灰 75〕 上から K 枚を reverse してから符号を反転する（裏向きをマイナスで表す）
- [ABC368 C - Triple Attack](problems/abc368/abc368_c.cpp)〔灰 368〕 連続する 3 回の攻撃では T のうち 1 つが 3 の倍数なので合計 5 減る 体力 / 5 回分をまとめて進め、残り 4 以下は 1 回ずつ動かす
- [ABC341 C - Takahashi Gets Lost](problems/abc341/abc341_c.cpp)〔茶 406〕 陸のマスすべてを出発点として試し、手順どおりに動かして一度も海に入らないものを数える 外周は海なので、はみ出す前に必ず止まる

**文字列**（2）

- [ABC486 A - Phonetic Alphabet](problems/abc486/abc486_a.cpp)〔灰 21〕 1 文字ずつ対応する単語に置き換える 2 つ目以降の単語の前にだけ空白を出す
- [ABC479 B - Longest Rainy Streak](problems/abc479/abc479_b.cpp)〔灰 33〕 今の連続日数 cur と、ここまでの最大 best を持ちながら 1 日ずつ更新する 晴れたら cur を 0 に戻す

**ソート**（8）

- [ABC323 B - Round-Robin Tournament](problems/abc323/abc323_b.cpp)〔灰 75〕 勝ち数を数え、番号の配列を比較関数で並べる 勝ち数が違えば多いほうが前、同じなら番号の小さいほうが前
- [ABC456 B - 456](problems/abc456/abc456_b.cpp)〔灰 96〕 出方 216 通りを全部数える 3 つの目を並べ替えて (4,5,6) と比べると、順番を気にせず判定できる
- [ABC364 C - Minimum Glutton](problems/abc364/abc364_c.cpp)〔灰 189〕 甘さだけでやめさせるなら甘い順、しょっぱさだけならしょっぱい順が最善 それぞれで超える個数を求めて小さいほう
- [ABC448 C - Except and Min](problems/abc448/abc448_c.cpp)〔灰 262〕 ボールを値の小さい順に 1 回だけ並べておく 取り出すのは 5 個以下なので、先頭から 6 個以内に残っているボールがある
- [ABC396 C - Buy Balls](problems/abc396/abc396_c.cpp)〔灰 291〕 黒の個数 k を全部試す 黒は大きい順に k 個、白は大きい順に k 個まで正のものだけ。k を増やすときは差だけ足す
- [ABC361 C - Make Them Narrow](problems/abc361/abc361_c.cpp)〔灰 342〕 最大と最小は並び順によらないので並べ替えてよい 残すのは並べた後の連続した N-K 個。K+1 通りの区間の幅の最小
- [ABC308 C - Standings](problems/abc308/abc308_c.cpp)〔茶 605〕 成功率は double だと 19 桁目で区別できない A_x (A_y + B_y) と A_y (A_x + B_x) を long long で比べる（分
- [典型90 014 - We Used to Sing a Song Together（★3）](problems/typical90/typical90_n.cpp)〔?〕 家も学校も小さい順に並べ、同じ順位どうしを組にする 数直線の区間ごとに通る人数の下限（左側の家の数と学校の数の差）をちょうど達成するので最小

**配列**（2）

- [ABC483 B - Flip Card Stack](problems/abc483/abc483_b.cpp)〔灰 75〕 上から K 枚を reverse してから符号を反転する（裏向きをマイナスで表す）
- [鉄則本 A02 - Linear Search](problems/tessoku-book/tessoku_book_b.cpp)〔?〕 配列を前から順に見て、X と等しい要素が 1 つでもあるかを調べる

**2 次元配列**（3）

- [ABC485 B - Faucets and Drains](problems/abc485/abc485_b.cpp)〔灰 74〕 行がすべて x なら蛇口、列がすべて x なら排水管が詰まっている 行ごと・列ごとに全部見て調べる
- [ABC341 C - Takahashi Gets Lost](problems/abc341/abc341_c.cpp)〔茶 406〕 陸のマスすべてを出発点として試し、手順どおりに動かして一度も海に入らないものを数える 外周は海なので、はみ出す前に必ず止まる
- [典型90 004 - Cross Sum（★2）](problems/typical90/typical90_d.cpp)〔?〕 行の合計と列の合計を先に作っておく 答えは 行の合計 + 列の合計 - 自分（2 回数えた分を引く）

**連続**（1）

- [ABC479 B - Longest Rainy Streak](problems/abc479/abc479_b.cpp)〔灰 33〕 今の連続日数 cur と、ここまでの最大 best を持ちながら 1 日ずつ更新する 晴れたら cur を 0 に戻す

**区間**（1）

- [ABC361 C - Make Them Narrow](problems/abc361/abc361_c.cpp)〔灰 342〕 最大と最小は並び順によらないので並べ替えてよい 残すのは並べた後の連続した N-K 個。K+1 通りの区間の幅の最小

**確率**（1）

- [ABC456 B - 456](problems/abc456/abc456_b.cpp)〔灰 96〕 出方 216 通りを全部数える 3 つの目を並べ替えて (4,5,6) と比べると、順番を気にせず判定できる

**貪欲**（3）

- [ABC364 C - Minimum Glutton](problems/abc364/abc364_c.cpp)〔灰 189〕 甘さだけでやめさせるなら甘い順、しょっぱさだけならしょっぱい順が最善 それぞれで超える個数を求めて小さいほう
- [ABC396 C - Buy Balls](problems/abc396/abc396_c.cpp)〔灰 291〕 黒の個数 k を全部試す 黒は大きい順に k 個、白は大きい順に k 個まで正のものだけ。k を増やすときは差だけ足す
- [典型90 014 - We Used to Sing a Song Together（★3）](problems/typical90/typical90_n.cpp)〔?〕 家も学校も小さい順に並べ、同じ順位どうしを組にする 数直線の区間ごとに通る人数の下限（左側の家の数と学校の数の差）をちょうど達成するので最小

**計算量**（4）

- [ABC448 C - Except and Min](problems/abc448/abc448_c.cpp)〔灰 262〕 ボールを値の小さい順に 1 回だけ並べておく 取り出すのは 5 個以下なので、先頭から 6 個以内に残っているボールがある
- [鉄則本 A05 - Three Cards](problems/tessoku-book/tessoku_book_e.cpp)〔?〕 赤と白を決めると青は K - 赤 - 白 で 1 通りに決まる 3 重ループを 2 重ループにして O(N^2) にする
- [典型90 004 - Cross Sum（★2）](problems/typical90/typical90_d.cpp)〔?〕 行の合計と列の合計を先に作っておく 答えは 行の合計 + 列の合計 - 自分（2 回数えた分を引く）
- [典型90 016 - Minimum Coins（★3）](problems/typical90/typical90_p.cpp)〔?〕 A 円と B 円の枚数を決めると、残りを C 円で払えるかは割り切れるかで分かる 合計 9999 枚以下なので a + b <= 9999 の範囲だけ試す。残り

**入出力**（1）

- [ABC448 C - Except and Min](problems/abc448/abc448_c.cpp)〔灰 262〕 ボールを値の小さい順に 1 回だけ並べておく 取り出すのは 5 個以下なので、先頭から 6 個以内に残っているボールがある

### 数学

**整数**（3）

- [ABC368 C - Triple Attack](problems/abc368/abc368_c.cpp)〔灰 368〕 連続する 3 回の攻撃では T のうち 1 つが 3 の倍数なので合計 5 減る 体力 / 5 回分をまとめて進め、残り 4 以下は 1 回ずつ動かす
- [ABC308 C - Standings](problems/abc308/abc308_c.cpp)〔茶 605〕 成功率は double だと 19 桁目で区別できない A_x (A_y + B_y) と A_y (A_x + B_x) を long long で比べる（分
- [典型90 016 - Minimum Coins（★3）](problems/typical90/typical90_p.cpp)〔?〕 A 円と B 円の枚数を決めると、残りを C 円で払えるかは割り切れるかで分かる 合計 9999 枚以下なので a + b <= 9999 の範囲だけ試す。残り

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
