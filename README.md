# atcoder-solutions

AtCoder で解いた問題の解答集と、コンテストで使う道具（`kp`）です。自作ライブラリは別のリポジトリ [kyopro-library](https://github.com/ys-dirard/kyopro-library) にあります。

- 閲覧ページ: [docs/index.html](https://ys-dirard.github.io/atcoder-solutions/)（手元でも `kp open` で開けます。ネットにつながらなくても動きます）
- 一覧（テキスト）: [INDEX.md](INDEX.md)

## 生成 AI のルールとの関係

AtCoder の生成 AI 対策ルール（20261014 版）では、コンテスト中に生成 AI を使えません。コンテスト前に生成 AI と一緒に書いたコードは、開始前に Web で公開されていて、提出するソースに出典の URL を書けば使えます。そのため、次のようにしています。

- 提出までの道具（`kp`）は、生成 AI を使わない決まった処理だけのスクリプトです
- このフォルダを VS Code で開くと、AI の補完とチャットが切れる設定（`.vscode/settings.json`）が入っています
- 解答ファイルとライブラリには、誰が書いたか（`@author self` か `ai-assisted`）を書いています
- `kp copy` は、使ったライブラリの URL とコミットを提出コードの先頭に自動で書き込みます。ライブラリに push していない変更があるときは、コピーを止めます
- 閲覧ページで「AI と一緒」の解答を開くと、流用するときに書く URL をコピーできます

## 準備

2 つのリポジトリを同じフォルダに並べて置きます（`kp.json` の `library_path` が `../kyopro-library` を指しています）。

```sh
git clone https://github.com/ys-dirard/kyopro-library.git
git clone https://github.com/ys-dirard/atcoder-solutions.git
cd atcoder-solutions
ln -s "$PWD/kp" ~/.local/bin/kp   # どこからでも kp で呼べるようにする（~/.local/bin に PATH が通っていること）
kp doctor                           # コンパイラ、クリップボード、ライブラリの状態を確かめる
```

| 環境 | 必要なもの | クリップボード |
|---|---|---|
| WSL（Ubuntu） | `sudo apt install g++ python3` | `clip.exe`（Windows 側に入る） |
| macOS | `xcode-select --install`（`brew install gcc` で GCC が入ればそれを使う。入らなくても clang で動く） | `pbcopy` |
| Linux | `g++`、`python3` | `wl-copy` か `xclip` |

AC Library は使いません（自分で実装する方針）。

コンパイラは AtCoder のジャッジと同じ GCC を優先します（Homebrew の `g++-16` なども自動で見つけます）。GCC がない Mac などでは clang を使い、clang にない `bits/stdc++.h` はライブラリの `compat/` で補います。そのときは言語の版が C++20 になり、ごくまれに手元とジャッジで結果が違うことがあります。`kp doctor` でどちらを使っているかが分かります。

## VS Code で開く

解答集とライブラリを一緒に編集するときは、「ファイル > ファイルでワークスペースを開く」で `atcoder-solutions/kyopro.code-workspace` を開きます。片方だけなら、そのリポジトリのフォルダを開きます（親のフォルダを開くと、各リポジトリの `.vscode/` の設定が読まれず、`#include "util/..."` に赤線が出ます）。

- エディターがライブラリの場所を知るための設定は、各リポジトリの `.vscode/c_cpp_properties.json` にあります（C/C++ 拡張機能 ms-vscode.cpptools が使う）。WSL・Linux は g++、Mac と Windows は `bits/stdc++.h` の代わりに `../kyopro-library/compat` を見ます
- Windows では、WSL 拡張機能（ms-vscode-remote.remote-wsl）で開くのがおすすめです。コマンドパレットの「WSL: Connect to WSL」でつないでから、`/mnt/c/Users/…/atcoder-solutions/kyopro.code-workspace` を開きます。こうすると、エディターは WSL の g++ でコードを解析し、ターミナルやタスク（`./kp test` など）も WSL で動きます
- Windows のまま開くと、エディターは Windows 側のコンパイラで解析し、ターミナルも PowerShell になるので `./kp` は動きません

## clip.exe が動かないとき（WSL）

`/etc/wsl.conf` で `systemd=true` にしていると、WSL から Windows のプログラム（`clip.exe`、`explorer.exe` など）を起動する設定が systemd に消されることがあります（`kp copy` で `Exec format error` が出る）。WSL のターミナルで次を 1 回だけ実行すると直ります。

```sh
echo ':WSLInterop:M::MZ::/init:PF' | sudo tee /usr/lib/binfmt.d/WSLInterop.conf
sudo systemctl restart systemd-binfmt
```

直すまでの間も、`kp copy` は端末の機能（OSC 52）でコピーを試みます（Windows Terminal なら貼り付けられます）。それもできないときは、`bundled/` に書き出したファイルを開いてコピーしてください。

## コンテスト中の流れ

```sh
kp new abc400          # 全問題のファイル problems/abc400/abc400_a.cpp … とサンプルを作る
# VS Code で書く（AI の補完は切れている）
kp test                # 最後に保存したファイルをコンパイルしてサンプルで確かめる
kp copy                # ライブラリを展開してクリップボードへ。AtCoder の提出欄に貼る
```

VS Code では、コマンドパレットの「タスクの実行」から同じことができます（`.vscode/tasks.json`）。よく使うものは、ユーザー設定の `keybindings.json` にキーを割り当てておくと楽です。

```json
[
  { "key": "ctrl+alt+t", "command": "workbench.action.tasks.runTask", "args": "kp: サンプルで確かめる" },
  { "key": "ctrl+alt+c", "command": "workbench.action.tasks.runTask", "args": "kp: 展開してクリップボードにコピー（提出用）" }
]
```

## 試し書き（sandbox）

解答集に残さずに、好きな問題を試したり、書き方を確かめたりするためのファイルが `sandbox/main.cpp` です。`sandbox/` は git に入れず、索引・閲覧ページ・`bundled/` にも入りません。

```sh
kp sandbox                 # sandbox/main.cpp を作る（もうあればそのまま）
kp sandbox abc400_c        # その問題のサンプルを tests/sandbox/ に取る（URL でもよい。前のサンプルは消える）
kp test                    # 最後に保存したのが sandbox/main.cpp なら、それを tests/sandbox/ のサンプルで確かめる
kp copy                    # 提出用にコピー（ライブラリの公開チェックはするが、bundled/ には保存しない）
kp sandbox --reset         # sandbox/main.cpp を空のひな形に戻す
```

解いた結果を解答集に残したくなったら、`kp new abc400 c` で `problems/` にファイルを作り、コードを移してください。

`kp sandbox` と、1 問だけ指定した `kp new` は、作ったファイルを VS Code で開きます。ただし、Windows の VS Code のウインドウで WSL のターミナルを使っているときは、開くと WSL 接続の新しいウインドウが立ち上がってしまうので、開かずにファイルのパスだけを表示します（Ctrl+クリックで同じウインドウに開けます）。VS Code を WSL 接続で開いているときは、そのウインドウで開きます。

## 似た問題を探す

```sh
kp find 二分探索            # タグ（別名でもよい：lower_bound、binary search …）・問題名・要点から探す
kp find ソート 区間         # 空白で区切ると全部を含む問題
kp find -c stable_sort     # コードの中も探す
kp similar abc361_c        # タグが近い問題
kp open                    # 閲覧ページ（検索、色とタグで絞り込み、タグ×難易度の地図、似た問題、コード）
```

閲覧ページのタブ

- 問題: 検索、難易度の色・書いた人・タグでの絞り込み、似た問題、コード
- 地図: タグ×難易度の色ごとの問題数。数字を押すとその条件の一覧へ
- グラフ: 問題・タグ・ライブラリを点、関係を線にした図。点を押すとつながりだけを強調し、検索欄の言葉に合う問題を太く描く（ドラッグで移動、ホイール・ピンチで拡大）
- 分析: 週ごとに解いた数、難易度の推移と分布、「出るのに解いていないタグ」（目標の色の帯で ABC によく出るのに、自分が解いた数が少ないタグ）、ライブラリを使った回数
- ライブラリ: 自作ライブラリの使い方、確かめた問題、使っている解答

操作: `/` で検索欄、`↑` `↓`（または `j` `k`）で一覧を移動、`Esc` で閉じる。URL に検索条件が残るので、よく使う条件はブックマークできます。

「出るのに解いていないタグ」の元データ `data/abc_tag_stats.json` は、ABC300〜486 の問題を調べた結果（AtCoder Problems の難易度と、公式解説のキーワードから自動で付けたタグ）から `tools/make_tag_stats.py` で作っています。タグは目安です。

コンテスト中は、Web 検索の AI 要約を見ないよう、手元の `kp find` と閲覧ページで探すのがおすすめです。

## 解いた後の整理

解答ファイルの先頭のコメントを埋めてから `kp index` を実行すると、索引と閲覧ページが作り直されます。

```cpp
// @problem https://atcoder.jp/contests/abc361/tasks/abc361_c
// @title ABC361 C - Make Them Narrow
// @summary 長さ N の数列 A から、ちょうど K 個を消す      （問題の概要を自分の言葉で。何行でも）
// @summary 残った要素の（最大値）−（最小値）の最小値を答える
// @summary N ≤ 2×10^5、A_i ≤ 10^9
// @difficulty 342                         （空なら kp index --fetch-difficulty で AtCoder Problems から埋まる）
// @tags ソート, 全探索, 区間                （tags.txt にあるタグ名を , 区切りで）
// @idea 最大と最小は並び順によらないので並べ替えてよい   （何行でも）
// @idea 残すのは並べた後の連続した N-K 個。K+1 通りの区間の幅の最小
// @author self                             （生成 AI と一緒に書いたものは ai-assisted）
// @date 2026-12-11
// @article https://...                     （解説記事があれば）
```

- `@summary` は「何が与えられて、何を答えるか」と制約の大きさを、自分の言葉で書きます。問題文はリンクで読めるので、写さないでください（AtCoder の著作物です）。`@idea` は解き方の要点です
- 同じ問題を別の解き方（ライブラリ版など）でも残したいときは、`problems/<コンテスト>/<問題ID>.<名前>.cpp`（例: `abc479_c.lib.cpp`）に置き、先頭に `// @variant ライブラリ版` のように名前を書きます。`@problem`・`@title`・`@idea`・`@author`・`@date` も書けます（概要・難易度・タグは本体 `<問題ID>.cpp` のものを使い、別解のタグは足されます）。本体にも `// @variant ライブラリなし` のように名前を書いておくと、閲覧ページで見分けやすくなります。問題の数は 1 問として数え、閲覧ページでは本体の後ろに「コード 2：…」として並びます。`kp test` は別解でも `tests/<問題ID>/` のサンプルを使います
- タグは `tags.txt` で管理します。別名を足しておくと、その言葉でも検索で見つかります
- 使ったライブラリは `#include "..."` から自動で拾うので、書く必要はありません
- `tests/`（サンプル）、`.build/`、`sandbox/` は git に入れません
- `bundled/` には、ライブラリを展開した提出用のコードを残します。`kp copy` が提出したものを保存し、まだない問題の分は `kp index` がその時点のライブラリで作ります（`kp index --rebundle` で全部作り直し）。閲覧ページでは「展開済みのコード」として折りたたんで出すだけで、`kp find`・閲覧ページ・VS Code の検索には含めません

## ファイル

```
problems/<コンテスト>/<問題ID>.cpp   解答
templates/main.cpp                  kp new が使うひな形
templates/sandbox.cpp               kp sandbox が使うひな形
sandbox/main.cpp                    試し書き用（git の管理外。kp sandbox で作る）
tags.txt                            タグと別名の辞書
tools/kp.py                         kp 本体（Python の標準ライブラリだけ）
tools/indexer.py                    索引づくり
tools/viewer_template.html          閲覧ページのひな形
tools/make_tag_stats.py             ABC のタグの出現数（分析タブ用）を作る
data/abc_tag_stats.json             その結果
bundled/<コンテスト>/<問題ID>.cpp   ライブラリを展開した提出用のコード（念のための記録）
index.json / INDEX.md / docs/       kp index が作るもの
```
