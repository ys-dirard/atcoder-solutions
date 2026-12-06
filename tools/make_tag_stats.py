"""ABC のタグの出現数（色の帯ごと）を作る。分析タブの「出るのに解いていないタグ」が使う。

材料は atcoder-daily の調査結果 analysis/out/problems.csv（ABC300 以降、AtCoder Problems の difficulty と、
公式解説のキーワードから付けたタグ）。キーワードからの自動判定なので、タグは目安。
使い方: python3 tools/make_tag_stats.py <problems.csv のパス>
"""
import csv
import json
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

# 調査のタグ名 → tags.txt のタグ名（None は集計しない）
MAP = {
    "DP": "DP", "DAG上のDP": "DP", "LIS": "DP", "Alien DP": "DP", "Monge": "DP", "挿入DP": "DP",
    "木DP": "木 DP", "全方位木DP": "木 DP", "bitDP": "bit DP", "桁DP": "桁 DP",
    "ソート": "ソート", "二分探索": "二分探索", "答えの決め打ち": "二分探索", "全探索": "全探索",
    "bit全探索": "bit 全探索", "順列全探索": "順列全探索", "半分全列挙": "半分全列挙", "再帰": "再帰", "メモ化再帰": "再帰",
    "尺取り法": "尺取り法", "分割統治": "分割統治", "ダブリング": "ダブリング", "シミュレーション": "シミュレーション",
    "累積和": "累積和", "いもす法": "いもす法", "座標圧縮": "座標圧縮",
    "順序付き集合": "set", "区間をsetで管理": "set", "連想配列": "map", "優先度付きキュー": "priority_queue",
    "スタック": "stack", "単調スタック": "stack", "両端キュー": "deque", "スライド最小値": "deque",
    "Union-Find": "Union-Find", "重み付きUnion-Find": "Union-Find", "セグメント木": "セグメント木", "遅延セグメント木": "セグメント木",
    "BIT": "BIT", "mod・逆元": "mod", "二項係数": "組み合わせ", "確率": "確率", "期待値": "期待値",
    "最大公約数": "GCD", "素数・素因数分解": "素数", "オイラー関数": "整数", "調和級数": "約数", "繰り返し二乗法": "繰り返し二乗法",
    "行列累乗": "繰り返し二乗法", "偶奇・不変量": "偶奇", "XOR": "XOR", "包除原理": "包除原理", "畳み込み": "畳み込み",
    "形式的冪級数": "畳み込み", "転倒数": "転倒数", "線形代数": "線形代数", "ゲーム": "ゲーム", "Grundy数": "ゲーム",
    "幾何": "幾何", "凸包": "幾何", "CHT": "幾何", "BFS": "BFS", "0-1BFS": "BFS", "多始点BFS": "BFS", "DFS": "DFS",
    "ダイクストラ法": "ダイクストラ", "拡張ダイクストラ": "ダイクストラ", "ワーシャル–フロイド法": "最短経路", "ベルマン–フォード法": "最短経路",
    "トポロジカルソート": "トポロジカルソート", "最小全域木": "最小全域木", "二部グラフ": "二部グラフ", "マッチング": "マッチング",
    "最大流・最小カット": "フロー", "最小費用流": "フロー", "最小頂点被覆・Dilworth": "フロー",
    "LCA": "木", "木の直径": "木", "木の重心": "木", "オイラーツアー": "木", "HLD": "木",
    "強連結成分分解": "グラフ", "lowlink": "グラフ", "オイラー路": "グラフ",
    "辞書順": "辞書順", "ランレングス圧縮": "連続", "ハッシュ": "ハッシュ", "Trie": "文字列アルゴリズム",
    "文字列アルゴリズム": "文字列アルゴリズム", "Suffix Array": "文字列アルゴリズム", "Manacher": "文字列アルゴリズム",
    "貪欲法": "貪欲", "区間スケジューリング": "貪欲", "構築": "構築",
    "逆から考える": "逆から考える", "寄与・主客転倒": "寄与", "周期・サイクル": "周期",
}
BANDS = ["灰", "茶", "緑", "水", "青", "黄", "橙", "赤"]


def main(csv_path: str) -> None:
    rows = [r for r in csv.DictReader(open(csv_path, encoding="utf-8-sig")) if r["id"].startswith("abc") and r["band"] in BANDS]
    totals = {b: 0 for b in BANDS}
    counts: dict = defaultdict(lambda: {b: 0 for b in BANDS})
    unmapped = defaultdict(int)
    for r in rows:
        totals[r["band"]] += 1
        mine = set()
        for t in (x.strip() for x in r["tags"].split("/")):
            if not t:
                continue
            if t in MAP:
                mine.add(MAP[t])
            else:
                unmapped[t] += 1
        for t in mine:
            counts[t][r["band"]] += 1
    contests = sorted({r["contest"] for r in rows})
    out = {
        "source": f"ABC（{contests[0].upper()}〜{contests[-1].upper()}、{len(rows)} 問）。難易度は AtCoder Problems、タグは公式解説のキーワードから自動で付けた目安",
        "bands": BANDS,
        "totals": totals,
        "tags": dict(sorted(counts.items(), key=lambda kv: -sum(kv[1].values()))),
    }
    (ROOT / "data").mkdir(exist_ok=True)
    (ROOT / "data" / "abc_tag_stats.json").write_text(json.dumps(out, ensure_ascii=False, indent=1), encoding="utf-8")
    print(f"{len(rows)} 問、{len(counts)} タグを data/abc_tag_stats.json に書いた")
    if unmapped:
        print("対応づけていないタグ: " + "、".join(f"{k}({v})" for k, v in sorted(unmapped.items(), key=lambda x: -x[1])))


if __name__ == "__main__":
    main(sys.argv[1])
