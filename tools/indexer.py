"""解答ファイルの先頭コメント（// @key 値）から索引を作る。生成 AI は使わない、決まった処理だけのスクリプト。

作るもの
  index.json        検索用のデータ（kp find と閲覧ページが使う）
  INDEX.md          タグごと・難易度ごとの一覧（GitHub や grep で読む用）
  docs/index.html   閲覧ページ（ネットにつながらなくても開ける 1 ファイル）
"""
from __future__ import annotations

import datetime as dt
import json
import math
import re
import subprocess
import sys
import unicodedata
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CONFIG = json.loads((ROOT / "kp.json").read_text(encoding="utf-8"))
LIB_ROOT = (ROOT / CONFIG["library_path"]).resolve()
LIB_DIR = LIB_ROOT / "lib"
META = re.compile(r"^\s*//\s*@(\w+)\s?(.*)$")
INCLUDE_LOCAL = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.M)
COLORS = [(400, "灰"), (800, "茶"), (1200, "緑"), (1600, "水"), (2000, "青"), (2400, "黄"), (2800, "橙"), (10**9, "赤")]


def norm(s: str) -> str:
    """全角と半角、大文字と小文字の違いをなくす。"""
    return unicodedata.normalize("NFKC", s).lower()


def color_of(d) -> str:
    if d is None:
        return "?"
    return next(name for lim, name in COLORS if d < lim)


# ───────── タグの辞書 ─────────
def load_tags() -> dict:
    tags, category = {}, "その他"
    for raw in (ROOT / "tags.txt").read_text(encoding="utf-8").splitlines():
        line = raw.strip()
        if not line:
            continue
        if line.startswith("#"):
            head = line.lstrip("#").strip()
            if head and "「" not in head and "辞書" not in head and "検索" not in head:
                category = head
            continue
        name, _, rest = line.partition(":")
        aliases = [a.strip() for a in rest.split(",") if a.strip()]
        tags[name.strip()] = {"category": category, "aliases": aliases}
    return tags


# ───────── 解答ファイルを読む ─────────
def parse_solution(path: Path) -> dict:
    text = path.read_text(encoding="utf-8")
    meta: dict = {"idea": [], "summary": [], "tags": []}
    code_lines = []
    in_header = True
    for line in text.splitlines():
        m = META.match(line) if in_header else None
        if m:
            key, val = m.group(1), m.group(2).strip()
            if key in ("idea", "summary"):
                if val:
                    meta[key].append(val)
            elif key == "tags":
                meta["tags"] = [t.strip() for t in val.split(",") if t.strip()]
            else:
                meta[key] = val
            continue
        if line.strip():
            in_header = False
        code_lines.append(line)
    # 別解は <問題ID>.<名前>.cpp（例: abc479_c.lib.cpp）。問題 ID は最初の . より前
    task_id = path.stem.split(".")[0]
    contest = path.parent.name
    m = re.search(r"/contests/([^/]+)/tasks/([a-z0-9_]+)", meta.get("problem", ""))
    if m:
        contest, task_id = m.group(1), m.group(2)
    diff = meta.get("difficulty", "").strip()
    libs = []
    for inc in INCLUDE_LOCAL.findall(text):
        if (LIB_DIR / inc).exists():
            libs.append(inc)
    rel = path.relative_to(ROOT).as_posix()
    bpath = ROOT / "bundled" / path.relative_to(ROOT / "problems")
    brel = bpath.relative_to(ROOT).as_posix()
    return {
        "id": task_id,
        "contest": contest,
        "title": meta.get("title") or task_id,
        "url": meta.get("problem") or f"https://atcoder.jp/contests/{contest}/tasks/{task_id}",
        "difficulty": int(diff) if re.fullmatch(r"-?\d+", diff) else None,
        "tags": meta["tags"],
        "summary": meta["summary"],
        "idea": meta["idea"],
        "author": meta.get("author", ""),
        "date": meta.get("date", ""),
        "article": meta.get("article", ""),
        "libs": libs,
        "path": rel,
        "github": f"{CONFIG['solutions_url']}/blob/main/{rel}",
        "code": "\n".join(code_lines).strip("\n") + "\n",
        # 提出用に展開したもの。閲覧ページでは折りたたんで出すだけで、検索には使わない
        "bundled": bpath.read_text(encoding="utf-8") if bpath.exists() else "",
        "bundled_github": f"{CONFIG['solutions_url']}/blob/main/{brel}" if bpath.exists() else "",
        # 同じ問題の解き方が複数あるときの名前（@variant。例: ライブラリなし、ライブラリ版）
        "variant": meta.get("variant", ""),
        "is_variant": "." in path.stem,
    }


VARIANT_KEYS = ("variant", "path", "github", "code", "bundled", "bundled_github", "idea", "libs", "author", "date")


def group_variants(parsed: list) -> list:
    """同じ問題 ID の解答をまとめる。<問題ID>.cpp を本体にし、<問題ID>.<名前>.cpp は variants に入れる。

    問題の数・難易度・タグの集計は本体 1 つで数える。タグと使ったライブラリは別解の分も足す
    （ライブラリの「使っている解答」やグラフに別解も出るように）。
    """
    groups: dict = {}
    for s in parsed:
        groups.setdefault(s["id"], []).append(s)
    out = []
    for sols in groups.values():
        sols.sort(key=lambda s: (s["is_variant"], s["path"]))
        main = dict(sols[0])
        main["variants"] = []
        for v in sols[1:]:
            main["variants"].append({k: v[k] for k in VARIANT_KEYS})
            main["libs"] = main["libs"] + [x for x in v["libs"] if x not in main["libs"]]
            main["tags"] = main["tags"] + [x for x in v["tags"] if x not in main["tags"]]
        main.pop("is_variant", None)
        out.append(main)
    return out


def load_library() -> list:
    """ライブラリの索引を作り直してから読む（ライブラリのリポジトリが隣にあるとき）。"""
    builder = LIB_ROOT / "tools" / "build_index.py"
    if builder.exists():
        subprocess.run([sys.executable, str(builder)], capture_output=True)
    p = LIB_ROOT / "index.json"
    if not p.exists():
        return []
    items = json.loads(p.read_text(encoding="utf-8"))
    for it in items:
        it["github"] = f"{CONFIG['library_url']}/blob/main/lib/{it['path']}"
    return items


def load_abc_stats():
    """ABC のタグの出現数（tools/make_tag_stats.py で作る）。なければ分析タブの一部を出さない。"""
    p = ROOT / "data" / "abc_tag_stats.json"
    return json.loads(p.read_text(encoding="utf-8")) if p.exists() else None


# ───────── 難易度を AtCoder Problems から取る ─────────
def fetch_difficulties(problems: list) -> int:
    url = "https://kenkoooo.com/atcoder/resources/problem-models.json"
    cache = ROOT / ".build" / "problem-models.json"
    cache.parent.mkdir(exist_ok=True)
    if not cache.exists() or (dt.datetime.now().timestamp() - cache.stat().st_mtime) > 86400:
        req = urllib.request.Request(url, headers={"User-Agent": "kp (personal AtCoder helper)", "Accept-Encoding": "identity"})
        with urllib.request.urlopen(req, timeout=60) as r:
            cache.write_bytes(r.read())
    models = json.loads(cache.read_text(encoding="utf-8"))
    filled = 0
    for p in problems:
        if p["difficulty"] is not None:
            continue
        m = models.get(p["id"])
        if not m or m.get("difficulty") is None:
            continue
        d = m["difficulty"]
        if d < 400:  # AtCoder Problems と同じ補正（低い値を 0 より上に寄せる）
            d = 400 / math.exp(1.0 - d / 400)
        d = round(d)
        src = ROOT / p["path"]
        text = src.read_text(encoding="utf-8")
        new = re.sub(r"^(\s*//\s*@difficulty)[ \t]*$", lambda mm: f"{mm.group(1)} {d}", text, count=1, flags=re.M)
        if new != text:
            src.write_text(new, encoding="utf-8")
            p["difficulty"] = d
            filled += 1
    return filled


# ───────── 検索（kp find と閲覧ページで同じ考え方） ─────────
def tag_matches(token: str, tag: str, tags: dict) -> int:
    names = [tag] + tags.get(tag, {}).get("aliases", [])
    nn = [norm(x) for x in names]
    if token in nn:
        return 10
    if any(token in x for x in nn):
        return 6
    return 0


def search(index: dict, query: str, include_code: bool = False) -> list:
    tags = index["tags"]
    tokens = [norm(t) for t in query.split() if t.strip()]
    scored = []
    for e in index["problems"]:
        total = 0
        for t in tokens:
            s = 0
            if norm(e["id"]) == t or norm(e["contest"]) == t:
                s = max(s, 8)
            elif norm(e["id"]).startswith(t):
                s = max(s, 6)
            for tag in e["tags"]:
                s = max(s, tag_matches(t, tag, tags))
            if t in norm(e["title"]):
                s = max(s, 5)
            if any(t in norm(x) for x in e["summary"]):
                s = max(s, 4)
            ideas = e["idea"] + [x for v in e.get("variants", []) for x in v["idea"]]
            if any(t in norm(x) for x in ideas):
                s = max(s, 4)
            if any(t in norm(x) for x in e["libs"]):
                s = max(s, 4)
            if include_code and any(t in norm(c) for c in [e["code"]] + [v["code"] for v in e.get("variants", [])]):
                s = max(s, 1)
            if s == 0:
                break
            total += s
        else:
            if tokens:
                scored.append((total, e))
    scored.sort(key=lambda x: (-x[0], x[1]["difficulty"] if x[1]["difficulty"] is not None else 10**9))
    return [e for _, e in scored]


def similar(index: dict, base: dict) -> list:
    res = []
    bt, bl = set(base["tags"]), set(base["libs"])
    for e in index["problems"]:
        if e["id"] == base["id"]:
            continue
        et = set(e["tags"])
        if not (bt or et):
            continue
        j = len(bt & et) / len(bt | et) if (bt | et) else 0
        if bl & set(e["libs"]) - {"util/base.hpp", "util/debug.hpp"}:
            j += 0.2
        if j > 0:
            res.append((e, round(j, 2)))
    res.sort(key=lambda x: -x[1])
    return res


# ───────── 書き出し ─────────
def write_markdown(index: dict) -> None:
    probs = index["problems"]
    lines = ["# 解いた問題の索引", "",
             f"{len(probs)} 問。`kp index` で作り直します（手で書き換えないでください）。まとめて見るなら [閲覧ページ](docs/index.html)（`kp open`）。", ""]
    counts = {}
    for p in probs:
        counts[color_of(p["difficulty"])] = counts.get(color_of(p["difficulty"]), 0) + 1
    lines.append("難易度: " + "　".join(f"{c} {counts[c]}" for _, c in COLORS if c in counts) + (f"　不明 {counts['?']}" if "?" in counts else ""))
    lines += ["", "## タグごと", ""]
    by_cat: dict = {}
    for name, info in index["tags"].items():
        by_cat.setdefault(info["category"], []).append(name)
    for cat, names in by_cat.items():
        used = [n for n in names if any(n in p["tags"] for p in probs)]
        if not used:
            continue
        lines += [f"### {cat}", ""]
        for n in used:
            ps = sorted((p for p in probs if n in p["tags"]), key=lambda p: (p["difficulty"] is None, p["difficulty"] or 0))
            lines.append(f"**{n}**（{len(ps)}）")
            lines.append("")
            for p in ps:
                d = "" if p["difficulty"] is None else f" {p['difficulty']}"
                alt = "".join(f"（[{v['variant'] or '別解'}]({v['path']})）" for v in p.get("variants", []))
                lines.append(f"- [{p['title']}]({p['path']}){alt}〔{color_of(p['difficulty'])}{d}〕 {' '.join(p['summary'] or p['idea'])[:90]}")
            lines.append("")
    lines += ["## コンテストごと", ""]
    for contest in sorted({p["contest"] for p in probs}):
        ps = sorted((p for p in probs if p["contest"] == contest), key=lambda p: p["id"])
        lines.append(f"- **{contest}**: " + "、".join(f"[{p['id'].rsplit('_', 1)[-1].upper()}]({p['path']})" for p in ps))
    (ROOT / "INDEX.md").write_text("\n".join(lines) + "\n", encoding="utf-8")


def write_viewer(index: dict) -> None:
    template = (ROOT / "tools" / "viewer_template.html").read_text(encoding="utf-8")
    data = json.dumps(index, ensure_ascii=False).replace("</", "<\\/")
    out = template.replace("/*__INDEX_DATA__*/null", data)
    (ROOT / "docs").mkdir(exist_ok=True)
    (ROOT / "docs" / "index.html").write_text(out, encoding="utf-8")


def build(fetch_difficulty: bool = False, quiet: bool = False) -> dict:
    tags = load_tags()
    problems = group_variants([parse_solution(p) for p in sorted((ROOT / "problems").rglob("*.cpp"))])
    if fetch_difficulty:
        n = fetch_difficulties(problems)
        if not quiet:
            print(f"難易度を {n} 問ぶん埋めました")
    unknown = sorted({t for p in problems for t in p["tags"] if t not in tags})
    for t in unknown:
        tags[t] = {"category": "その他", "aliases": []}
    index = {
        "generated": dt.datetime.now().isoformat(timespec="seconds"),
        "solutions_url": CONFIG["solutions_url"],
        "library_url": CONFIG["library_url"],
        "tags": tags,
        "problems": problems,
        "library": load_library(),
        "abc_stats": load_abc_stats(),
    }
    (ROOT / "index.json").write_text(json.dumps(index, ensure_ascii=False, indent=1), encoding="utf-8")
    write_markdown(index)
    write_viewer(index)
    if not quiet:
        print(f"{len(problems)} 問、ライブラリ {len(index['library'])} 件で索引を作りました（index.json、INDEX.md、docs/index.html）")
        if unknown:
            print("tags.txt にないタグ（「その他」に入れました）: " + "、".join(unknown))
        missing = [p["id"] for p in problems if not p["tags"]]
        if missing:
            print("タグが空の問題: " + "、".join(missing))
        nosum = [p["id"] for p in problems if not p["summary"]]
        if nosum:
            print("概要（@summary）が空の問題: " + "、".join(nosum))
    return index


if __name__ == "__main__":
    build(fetch_difficulty="--fetch-difficulty" in sys.argv)
