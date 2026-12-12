"""kp：AtCoder の解答を書いて、確かめて、提出用にまとめるための道具。

生成 AI は一切使わない、決まった処理だけのスクリプトです（Python の標準ライブラリだけで動きます）。
WSL（Ubuntu）、macOS、Linux で動きます。

  kp new abc400            コンテストの全問題のファイルとサンプルを作る
  kp new abc400 a c        A 問題と C 問題だけ
  kp new <問題の URL>       URL の問題だけ
  kp sandbox [問題]         試し書き用の sandbox/main.cpp を用意する（問題を渡すとサンプルも取る。解答集には残らない）
  kp test [ファイル]        コンパイルしてサンプルで確かめる（省略時は最後に保存したファイル）
  kp run [ファイル]         コンパイルして、入力を手で打って動かす
  kp copy [ファイル]        ライブラリを展開してクリップボードにコピーする（提出用）
  kp bundle [ファイル]      展開した結果を表示するだけ
  kp find 単語 ...          解いた問題を探す（-c でコードの中も探す）
  kp similar 問題ID         タグが近い問題を出す
  kp index                 索引（index.json、INDEX.md、docs/index.html）と、まだない展開済みのコード（bundled/）を作る
  kp open                  閲覧ページ（docs/index.html）をブラウザで開く
  kp doctor                コンパイラ、クリップボード、ライブラリの状態を確かめる
"""
from __future__ import annotations

import argparse
import datetime as dt
import html
import json
import os
import platform
import re
import shutil
import subprocess
import sys
import time
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CONFIG = json.loads((ROOT / "kp.json").read_text(encoding="utf-8"))
LIB_ROOT = (ROOT / CONFIG["library_path"]).resolve()
LIB_DIR = LIB_ROOT / "lib"
BUILD = ROOT / ".build"
TESTS = ROOT / "tests"
SANDBOX = ROOT / "sandbox"  # 試し書き用。git の管理外で、索引・閲覧ページ・bundled/ にも入らない
UA = {"User-Agent": "kp (personal AtCoder helper)"}

# 端末の色
def _c(code: str, s: str) -> str:
    return f"\033[{code}m{s}\033[0m" if sys.stdout.isatty() else s
GREEN = lambda s: _c("32", s)
RED = lambda s: _c("31", s)
YELLOW = lambda s: _c("33", s)
BOLD = lambda s: _c("1", s)
DIM = lambda s: _c("2", s)


def inside(path: Path, parent: Path) -> bool:
    """path が parent の中にあるか（Python 3.9 の Path.is_relative_to の代わり。3.7 でも動くように）"""
    try:
        path.relative_to(parent)
        return True
    except ValueError:
        return False


def die(msg: str) -> None:
    print(RED(msg), file=sys.stderr)
    sys.exit(1)


# ───────── 環境の違いを吸収する ─────────
def is_wsl() -> bool:
    return "microsoft" in platform.release().lower()


_CXX: dict = {}


def _version_text(path: str) -> str:
    try:
        return subprocess.run([path, "--version"], capture_output=True, text=True).stdout
    except OSError:
        return ""


def find_cxx() -> tuple:
    """C++ コンパイラを探して (パス, "gcc" か "clang") を返す。

    AtCoder のジャッジと同じ GCC を優先する。Mac の g++ は中身が clang なので、Homebrew などの g++-16 を先に探す。
    GCC がなければ clang を使う（bits/stdc++.h はライブラリの compat/ で補う）。
    """
    if "cxx" in _CXX:
        return _CXX["cxx"]
    env = os.environ.get("KP_CXX")
    if env:
        _CXX["cxx"] = (env, "gcc" if "Free Software Foundation" in _version_text(env) else "clang")
        return _CXX["cxx"]
    # PATH にある g++-数字（Homebrew の g++-16 など）を新しい順に試し、最後に g++ を試す
    versioned = set()
    for d in os.environ.get("PATH", "").split(os.pathsep):
        try:
            for name in os.listdir(d or "."):
                if re.fullmatch(r"g\+\+-\d+", name):
                    versioned.add(name)
        except OSError:
            pass
    for c in sorted(versioned, key=lambda n: -int(n.split("-")[1])) + ["g++"]:
        path = shutil.which(c)
        if path and "Free Software Foundation" in _version_text(path):
            _CXX["cxx"] = (path, "gcc")
            return _CXX["cxx"]
    for c in ["clang++", "c++", "g++"]:
        path = shutil.which(c)
        if path and "clang" in _version_text(path).lower():
            _CXX["cxx"] = (path, "clang")
            return _CXX["cxx"]
    die("C++ のコンパイラが見つかりません。Ubuntu/WSL は sudo apt install g++、Mac は xcode-select --install を実行してください。")
    return ("", "")


def cxx_base() -> list:
    """コンパイルの先頭部分（コンパイラと言語の版。clang なら bits/stdc++.h の代わりのフォルダも）。"""
    path, kind = find_cxx()
    if kind == "gcc":
        return [path, f"-std={CONFIG['cxx_std']}"]
    if "std" not in _CXX:
        # 古い clang では c++20 が通らないことがあるので、通る中で一番新しいものを選ぶ
        _CXX["std"] = "c++17"
        for std in ["gnu++20", "gnu++2a", "gnu++17"]:
            r = subprocess.run([path, f"-std={std}", "-fsyntax-only", "-x", "c++", "-"], input="int main(){}\n", capture_output=True, text=True)
            if r.returncode == 0:
                _CXX["std"] = std
                break
    return [path, f"-std={_CXX['std']}", "-I", str(LIB_ROOT / "compat")]


def osc52_copy(text: str) -> bool:
    """端末の機能（OSC 52）でクリップボードに書く。Windows Terminal などが対応している。"""
    import base64  # noqa: PLC0415
    try:
        with open("/dev/tty", "w") as tty:
            tty.write("\033]52;c;" + base64.b64encode(text.encode("utf-8")).decode() + "\a")
        return True
    except OSError:
        return False


def copy_to_clipboard(text: str) -> str:
    if is_wsl():
        # clip.exe は UTF-16LE（BOM 付き）で渡すと日本語が化けない
        try:
            subprocess.run(["clip.exe"], input=("\ufeff" + text).encode("utf-16le"), check=True)
            return "clip.exe"
        except OSError:
            print(YELLOW("clip.exe を起動できませんでした（WSL から Windows のプログラムを動かす設定が切れています。README の「clip.exe が動かないとき」を参照）。"))
            if osc52_copy(text):
                return "端末の OSC 52（Windows Terminal なら貼り付けられます）"
            die("クリップボードにコピーできませんでした。.build/bundled/ のファイルを開いてコピーしてください。")
    if sys.platform == "darwin":
        subprocess.run(["pbcopy"], input=text.encode("utf-8"), check=True, env={**os.environ, "LANG": "en_US.UTF-8"})
        return "pbcopy"
    for cmd in (["wl-copy"], ["xclip", "-selection", "clipboard"], ["xsel", "--clipboard", "--input"]):
        if shutil.which(cmd[0]):
            subprocess.run(cmd, input=text.encode("utf-8"), check=True)
            return cmd[0]
    die("クリップボードにコピーする方法が見つかりません（wl-copy か xclip を入れてください）。")
    return ""


def open_in_browser(path: Path) -> None:
    if is_wsl():
        win = subprocess.run(["wslpath", "-w", str(path)], capture_output=True, text=True).stdout.strip()
        try:
            subprocess.run(["explorer.exe", win])
        except OSError:
            print(YELLOW("explorer.exe を起動できませんでした。Windows のブラウザで次のファイルを開いてください:"))
            print("  " + win)
    elif sys.platform == "darwin":
        subprocess.run(["open", str(path)])
    else:
        subprocess.run(["xdg-open", str(path)])


# ───────── AtCoder のページを読む ─────────
def http_get(url: str) -> str:
    with urllib.request.urlopen(urllib.request.Request(url, headers=UA), timeout=20) as r:
        return r.read().decode("utf-8")


def contest_of(task_id: str) -> str:
    return task_id.rsplit("_", 1)[0].replace("tessoku_book", "tessoku-book")


def fetch_task(contest: str, task_id: str) -> tuple[str, list[tuple[str, str]]]:
    """問題名とサンプル（入力, 出力）の組を返す。"""
    page = http_get(f"https://atcoder.jp/contests/{contest}/tasks/{task_id}?lang=ja")
    title = html.unescape(re.search(r"<title>(.*?)</title>", page, re.S).group(1).strip())
    title = re.sub(r"\s*-\s*AtCoder.*$", "", title) if " - AtCoder" in title else title
    m = re.search(r'<span class="lang-ja">(.*?)</span>\s*<span class="lang-en">', page, re.S)
    body = m.group(1) if m else page
    ins, outs = {}, {}
    for kind, k, pre in re.findall(r"<h3>(入力例|出力例)\s*(\d+)</h3>.*?<pre[^>]*>(.*?)</pre>", body, re.S):
        (ins if kind == "入力例" else outs)[int(k)] = html.unescape(pre).lstrip("\n")
    samples = [(ins[k], outs[k]) for k in sorted(ins) if k in outs]
    return title, samples


def contest_tasks(contest: str) -> list[str]:
    page = http_get(f"https://atcoder.jp/contests/{contest}/tasks?lang=ja")
    ids = re.findall(rf'href="/contests/{re.escape(contest)}/tasks/([a-z0-9_]+)"', page)
    return list(dict.fromkeys(ids))


# ───────── ファイルの場所 ─────────
def solution_path(task_id: str) -> Path:
    return ROOT / "problems" / contest_of(task_id) / f"{task_id}.cpp"


def latest_solution() -> Path:
    files = list((ROOT / "problems").rglob("*.cpp")) + list(SANDBOX.glob("*.cpp"))
    if not files:
        die("problems/ にファイルがありません。kp new か kp sandbox で作ってください。")
    return max(files, key=lambda p: p.stat().st_mtime)


def tests_dir(src: Path) -> Path:
    """サンプルの置き場所。problems/ の解答は tests/<問題ID>/、sandbox/ のファイルは tests/sandbox/。
    別解 <問題ID>.<名前>.cpp も、同じ問題の tests/<問題ID>/ を使う"""
    return TESTS / "sandbox" if inside(src, SANDBOX) else TESTS / src.stem.split(".")[0]


def resolve_file(arg: str | None) -> Path:
    if not arg:
        return latest_solution()
    p = Path(arg)
    if p.exists():
        return p.resolve()
    if re.fullmatch(r"[a-z0-9_]+_[a-z0-9]+", arg) and solution_path(arg).exists():
        return solution_path(arg)
    die(f"ファイルが見つかりません: {arg}")
    return p


def open_in_editor(path: Path) -> None:
    """作ったファイルを VS Code で開く（開けなくても困らないので、失敗は黙って無視する）。

    WSL のターミナルで、VS Code に WSL 接続していない（Windows のウインドウで開いている）ときは、
    code を呼ぶと WSL 接続の新しいウインドウが立ち上がってしまう。そのときは開かずに、
    Ctrl+クリックで同じウインドウに開けるパスを表示するだけにする。
    WSL 接続のウインドウのターミナルには VSCODE_IPC_HOOK_CLI が入っていて、code は同じウインドウで開く。
    """
    try:
        shown = os.path.relpath(path)
    except ValueError:
        shown = str(path)
    if is_wsl() and not os.environ.get("VSCODE_IPC_HOOK_CLI"):
        print(DIM(f"開くときは Ctrl+クリック: {shown}"))
        return
    if not shutil.which("code"):
        return
    try:
        subprocess.run(["code", str(path)], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, timeout=10)
    except (OSError, subprocess.TimeoutExpired):
        pass


# ───────── kp new ─────────
def cmd_new(args) -> None:
    targets: list[tuple[str, str]] = []
    first = args.target
    m = re.search(r"atcoder\.jp/contests/([^/]+)/tasks/([a-z0-9_]+)", first)
    if m:
        targets.append((m.group(1), m.group(2)))
    else:
        contest = first.lower()
        if args.letters:
            prefix = contest.replace("-", "_")
            targets = [(contest, f"{prefix}_{x.lower()}") for x in args.letters]
        else:
            try:
                targets = [(contest, t) for t in contest_tasks(contest)]
            except Exception as e:  # noqa: BLE001
                die(f"問題の一覧を読めませんでした（{e}）。kp new {contest} a b c のように問題を指定してください。")
            if not targets:
                die("問題が見つかりませんでした。コンテストが始まっているか確かめてください。")
    template = (ROOT / "templates" / "main.cpp").read_text(encoding="utf-8")
    today = dt.date.today().isoformat()
    for i, (contest, task_id) in enumerate(targets):
        if i:
            time.sleep(1)  # AtCoder に負担をかけないよう間を空ける
        url = f"https://atcoder.jp/contests/{contest}/tasks/{task_id}"
        try:
            title, samples = fetch_task(contest, task_id)
        except Exception as e:  # noqa: BLE001
            title, samples = task_id, []
            print(YELLOW(f"{task_id}: 問題ページを読めませんでした（{e}）。サンプルは tests/{task_id}/in1.txt などに貼ってください。"))
        tdir = TESTS / task_id
        tdir.mkdir(parents=True, exist_ok=True)
        for k, (si, so) in enumerate(samples, 1):
            (tdir / f"in{k}.txt").write_text(si, encoding="utf-8")
            (tdir / f"out{k}.txt").write_text(so, encoding="utf-8")
        path = solution_path(task_id)
        if path.exists():
            print(DIM(f"{path.relative_to(ROOT)} はもうあるので作らない（サンプル {len(samples)} 個は更新）"))
            continue
        if re.fullmatch(r"(abc|arc|agc|ahc)\d+", contest):
            title = f"{contest.upper()} {title}"
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(template.replace("{problem_url}", url).replace("{title}", title).replace("{date}", today), encoding="utf-8")
        print(GREEN(f"作成 {path.relative_to(ROOT)}") + f"  {title}  サンプル {len(samples)} 個")
    if len(targets) == 1:
        open_in_editor(solution_path(targets[0][1]))


# ───────── kp sandbox ─────────
def cmd_sandbox(args) -> None:
    """解答集に残さない試し書き用のファイル sandbox/main.cpp を用意する。問題を渡すとサンプルを tests/sandbox/ に取る。"""
    src = SANDBOX / "main.cpp"
    if args.target:
        m = re.search(r"atcoder\.jp/contests/([^/]+)/tasks/([a-z0-9_]+)", args.target)
        if m:
            contest, task_id = m.group(1), m.group(2)
        elif re.fullmatch(r"[a-z0-9_]+_[a-z0-9]+", args.target.lower()):
            task_id = args.target.lower()
            contest = contest_of(task_id)
        else:
            die("問題の URL か、abc400_c のような問題 ID を指定してください。")
        url = f"https://atcoder.jp/contests/{contest}/tasks/{task_id}"
        try:
            title, samples = fetch_task(contest, task_id)
        except Exception as e:  # noqa: BLE001
            die(f"問題ページを読めませんでした（{e}）。サンプルは tests/sandbox/in1.txt などに貼ってください。")
        tdir = TESTS / "sandbox"
        tdir.mkdir(parents=True, exist_ok=True)
        for old in list(tdir.glob("in*.txt")) + list(tdir.glob("out*.txt")):
            old.unlink()  # 前の問題のサンプルが混ざらないように消す
        for k, (si, so) in enumerate(samples, 1):
            (tdir / f"in{k}.txt").write_text(si, encoding="utf-8")
            (tdir / f"out{k}.txt").write_text(so, encoding="utf-8")
        print(GREEN(f"サンプル {len(samples)} 個を tests/sandbox/ に置きました") + f"  {title}")
        print(DIM(f"  {url}"))
    if src.exists() and not args.reset:
        print(DIM("sandbox/main.cpp はそのまま使います（空に戻すときは kp sandbox --reset）"))
    else:
        SANDBOX.mkdir(exist_ok=True)
        src.write_text((ROOT / "templates" / "sandbox.cpp").read_text(encoding="utf-8"), encoding="utf-8")
        print(GREEN("空に戻しました sandbox/main.cpp" if args.reset else "作成 sandbox/main.cpp"))
    open_in_editor(src)


# ───────── コンパイルとテスト ─────────
def compile_file(src: Path, local: bool = True) -> Path:
    BUILD.mkdir(exist_ok=True)
    exe = BUILD / src.stem
    cmd = cxx_base() + ["-O2", "-Wall", "-Wextra", "-I", str(LIB_DIR), "-o", str(exe), str(src)]
    if local:
        cmd.insert(1, "-DLOCAL")
    t0 = time.time()
    r = subprocess.run(cmd)
    if r.returncode != 0:
        die("コンパイルエラー")
    print(DIM(f"コンパイル {time.time() - t0:.1f} 秒"))
    return exe


def same_output(got: str, exp: str) -> bool:
    a, b = got.split(), exp.split()
    if len(a) != len(b):
        return False
    for x, y in zip(a, b):
        if x == y:
            continue
        try:
            fx, fy = float(x), float(y)
        except ValueError:
            return False
        if not (("." in x or "e" in x.lower()) or ("." in y or "e" in y.lower())):
            return False  # 整数どうしは完全一致
        if abs(fx - fy) > 1e-6 * max(1.0, abs(fy)):
            return False
    return True


def cmd_test(args) -> None:
    src = resolve_file(args.file)
    tdir = tests_dir(src)
    ins = sorted(tdir.glob("in*.txt"), key=lambda p: int(re.sub(r"\D", "", p.stem) or 0)) if tdir.exists() else []
    print(BOLD(f"{src.relative_to(ROOT) if inside(src, ROOT) else src}"))
    exe = compile_file(src)
    if not ins:
        how = "kp sandbox <問題>" if inside(src, SANDBOX) else "kp new"
        print(YELLOW(f"サンプルがありません。tests/{tdir.name}/in1.txt と out1.txt を置くか、{how} で取ってきてください。"))
        return
    ok = 0
    for fin in ins:
        fout = fin.with_name(fin.name.replace("in", "out", 1))
        data = fin.read_text(encoding="utf-8")
        t0 = time.time()
        try:
            r = subprocess.run([str(exe)], input=data, capture_output=True, text=True, timeout=CONFIG["time_limit_sec"] * 2)
        except subprocess.TimeoutExpired:
            print(RED(f"  {fin.stem}: TLE（{CONFIG['time_limit_sec'] * 2:.0f} 秒を超えた）"))
            continue
        ms = (time.time() - t0) * 1000
        exp = fout.read_text(encoding="utf-8") if fout.exists() else None
        if r.returncode != 0:
            print(RED(f"  {fin.stem}: RE（終了コード {r.returncode}）{ms:.0f} ms"))
            if r.stderr:
                print(DIM(r.stderr.rstrip()))
            continue
        if exp is None:
            print(YELLOW(f"  {fin.stem}: 出力例なし {ms:.0f} ms"))
            print(r.stdout.rstrip())
            continue
        if same_output(r.stdout, exp):
            ok += 1
            print(GREEN(f"  {fin.stem}: AC") + DIM(f"  {ms:.0f} ms"))
        else:
            print(RED(f"  {fin.stem}: WA") + DIM(f"  {ms:.0f} ms"))
            print(DIM("    入力:   ") + data.strip().replace("\n", "\n            ")[:400])
            print(DIM("    期待:   ") + exp.strip().replace("\n", "\n            ")[:400])
            print(DIM("    出力:   ") + r.stdout.strip().replace("\n", "\n            ")[:400])
        if r.stderr:
            print(DIM("    （標準エラー）" + r.stderr.strip()[:400]))
    total = len(ins)
    msg = f"{ok}/{total} 通過"
    print(GREEN(BOLD(msg)) if ok == total else RED(BOLD(msg)))
    if ok == total:
        print(DIM("提出するときは kp copy"))


def cmd_run(args) -> None:
    src = resolve_file(args.file)
    exe = compile_file(src)
    print(DIM("入力を打ってください（Ctrl+D で終わり）"))
    subprocess.run([str(exe)])


# ───────── 展開（bundle） ─────────
META_LINE = re.compile(r"^\s*//\s*@\w+")
INCLUDE_LOCAL = re.compile(r'^\s*#\s*include\s*"([^"]+)"')
PRAGMA_ONCE = re.compile(r"^\s*#\s*pragma\s+once")


def bundle(src: Path) -> tuple[str, list[str]]:
    seen: set[Path] = set()
    used: list[str] = []

    def expand(path: Path, is_lib: bool) -> list[str]:
        out: list[str] = []
        for line in path.read_text(encoding="utf-8").splitlines():
            m = INCLUDE_LOCAL.match(line)
            if m:
                inc = m.group(1)
                cand = [path.parent / inc, LIB_DIR / inc]
                target = next((c.resolve() for c in cand if c.exists()), None)
                if target is None:
                    die(f'#include "{inc}" が見つかりません（{path}）。ライブラリの場所 {LIB_DIR} を確かめてください。')
                if target in seen:
                    continue
                seen.add(target)
                rel = target.relative_to(LIB_ROOT).as_posix() if inside(target, LIB_ROOT) else target.name
                if inside(target, LIB_DIR):
                    used.append(rel)
                out.append(f"// ---- {rel} ----")
                out.extend(expand(target, True))
                out.append(f"// ---- ここまで {rel} ----")
                continue
            if META_LINE.match(line):
                continue  # 索引用のメモは提出に要らない
            if is_lib and PRAGMA_ONCE.match(line):
                continue
            out.append(line)
        return out

    body = expand(src, False)
    while body and not body[0].strip():
        body.pop(0)
    head: list[str] = []
    if used:
        commit = git(LIB_ROOT, "rev-parse", "HEAD") or "unknown"
        head = [
            "// 自作ライブラリを kp で展開したコードです（展開は生成 AI を使わないスクリプトで行っています）。",
            f"// ライブラリ: {CONFIG['library_url']}",
            f"// このコードで使ったファイル（コミット {commit[:12]}）:",
        ] + [f"//   {CONFIG['library_url']}/blob/{commit}/{u}" for u in used] + [""]
    return "\n".join(head + body) + "\n", used


def git(repo: Path, *args: str) -> str | None:
    r = subprocess.run(["git", "-C", str(repo), *args], capture_output=True, text=True)
    return r.stdout.strip() if r.returncode == 0 else None


def library_publish_problems(used: list[str]) -> list[str]:
    """使ったライブラリが、まだ公開（push）されていない変更を含んでいないか調べる。"""
    problems = []
    if not (LIB_ROOT / ".git").exists():
        return [f"{LIB_ROOT} が git リポジトリではありません"]
    dirty = git(LIB_ROOT, "status", "--porcelain", "--", *used)
    if dirty:
        problems.append("コミットしていない変更があります:\n    " + dirty.replace("\n", "\n    "))
    upstream = git(LIB_ROOT, "rev-parse", "--abbrev-ref", "@{u}")
    if not upstream:
        problems.append("リモートの追跡ブランチがありません（git push -u origin main をしていますか）")
    else:
        unpushed = git(LIB_ROOT, "log", "--oneline", "@{u}..HEAD", "--", *used)
        if unpushed:
            problems.append("push していないコミットがあります:\n    " + unpushed.replace("\n", "\n    "))
    return problems


def check_bundled_compiles(code: str) -> None:
    """展開したコードだけで（ライブラリのフォルダなしで）コンパイルできるかを確かめる。"""
    r = subprocess.run(cxx_base() + ["-fsyntax-only", "-x", "c++", "-"],
                       input=code, capture_output=True, text=True)
    if r.returncode != 0:
        print(r.stderr)
        die("展開したコードがコンパイルできません。")


def cmd_bundle(args) -> None:
    src = resolve_file(args.file)
    code, _ = bundle(src)
    sys.stdout.write(code)


def bundled_path(src: Path) -> Path:
    """展開済みのコードを解答集に残す場所。problems/abc361/abc361_c.cpp → bundled/abc361/abc361_c.cpp"""
    probs = ROOT / "problems"
    if inside(src, probs):
        return ROOT / "bundled" / src.relative_to(probs)
    return ROOT / "bundled" / "other" / src.name


def ensure_bundled(rebundle: bool = False) -> int:
    """展開済みのコードがまだない解答について、今のライブラリで展開して bundled/ に置く。"""
    made = 0
    for src in sorted((ROOT / "problems").rglob("*.cpp")):
        out = bundled_path(src)
        if out.exists() and not rebundle:
            continue  # kp copy で提出したときのものは上書きしない
        try:
            code, _ = bundle(src)
        except SystemExit:
            print(YELLOW(f"{src.relative_to(ROOT)} は展開できなかったので飛ばしました"))
            continue
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text(code, encoding="utf-8")
        made += 1
    return made


def cmd_copy(args) -> None:
    src = resolve_file(args.file)
    code, used = bundle(src)
    if used:
        issues = library_publish_problems(used)
        if issues:
            print(RED(BOLD("使ったライブラリに、まだ公開していない変更があります。")))
            for s in issues:
                print(RED("  - " + s))
            print(YELLOW("生成 AI と一緒に書いたコードは、コンテスト開始前に公開されている必要があります（AtCoder 生成 AI 対策ルール）。"))
            if not args.force:
                die("コピーを止めました。自分で書いたコードだけの変更で問題がないと確かめたときは --force を付けてください。")
            print(YELLOW("--force が付いているので続けます。"))
    check_bundled_compiles(code)
    out = None
    if not inside(src, SANDBOX):  # 提出したものを解答集にも残す（閲覧ページでは折りたたんで表示、検索の対象外）
        out = bundled_path(src)
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text(code, encoding="utf-8")
    tool = copy_to_clipboard(code)
    print(GREEN(BOLD(f"クリップボードにコピーしました（{tool}、{code.count(chr(10))} 行）")))
    print(f"  ライブラリ: {', '.join(used) if used else 'なし'}")
    if out:
        print(DIM(f"  解答集にも保存: {out.relative_to(ROOT)}"))
    else:
        print(DIM("  sandbox のファイルなので解答集には保存しません（残したいときは kp new で problems/ に作ってそちらへ）"))
    print("  AtCoder の提出欄に貼り付けてください。")


# ───────── 索引と検索 ─────────
def load_indexer():
    sys.path.insert(0, str(ROOT / "tools"))
    import indexer  # noqa: PLC0415
    return indexer


def load_index() -> dict:
    p = ROOT / "index.json"
    if not p.exists():
        load_indexer().build(fetch_difficulty=False, quiet=True)
    return json.loads(p.read_text(encoding="utf-8"))


def color_name(d) -> str:
    if d is None:
        return "?"
    for lim, name in [(400, "灰"), (800, "茶"), (1200, "緑"), (1600, "水"), (2000, "青"), (2400, "黄"), (2800, "橙")]:
        if d < lim:
            return name
    return "赤"


def print_entry(e: dict) -> None:
    diff = e.get("difficulty")
    print(BOLD(f"{e['id']}  {e['title']}") + DIM(f"  [{color_name(diff)}{'' if diff is None else ' ' + str(diff)}]"))
    if e["tags"]:
        print("    " + YELLOW(" / ".join(e["tags"])))
    for line in e.get("summary", []):
        print("    " + DIM("概要 ") + line)
    for line in e["idea"]:
        print("    " + DIM("要点 ") + line)
    print(DIM(f"    {e['path']}") + (DIM(f"（{e['variant']}）") if e.get("variants") and e.get("variant") else ""))
    for v in e.get("variants", []):  # 同じ問題の別解（<問題ID>.<名前>.cpp）
        print(DIM(f"    {v['path']}（{v['variant'] or '別解'}）"))


def cmd_find(args) -> None:
    indexer = load_indexer()
    idx = load_index()
    hits = indexer.search(idx, " ".join(args.words), include_code=args.code)
    if not hits:
        print("見つかりませんでした。タグの一覧は INDEX.md、まとめて見るなら kp open")
        return
    for e in hits[: args.limit]:
        print_entry(e)
    if len(hits) > args.limit:
        print(DIM(f"ほかに {len(hits) - args.limit} 件（-n で増やせます）"))


def cmd_similar(args) -> None:
    indexer = load_indexer()
    idx = load_index()
    base = next((e for e in idx["problems"] if e["id"] == args.id), None)
    if not base:
        die(f"{args.id} は索引にありません（kp index で作り直してください）")
    print_entry(base)
    print(DIM("── タグが近い問題 ──"))
    for e, score in indexer.similar(idx, base)[: args.limit]:
        print(DIM(f"[{score:.2f}] "), end="")
        print_entry(e)


def cmd_index(args) -> None:
    made = ensure_bundled(rebundle=args.rebundle)
    if made:
        print(f"展開済みのコードを {made} 問ぶん bundled/ に作りました")
    load_indexer().build(fetch_difficulty=args.fetch_difficulty, quiet=False)


def cmd_open(args) -> None:
    page = ROOT / "docs" / "index.html"
    if not page.exists():
        load_indexer().build(fetch_difficulty=False, quiet=True)
    open_in_browser(page)


def cmd_doctor(args) -> None:
    print(BOLD("kp の環境"))
    print(f"  OS: {'WSL' if is_wsl() else sys.platform}")
    cxx, kind = find_cxx()
    ver = (_version_text(cxx).splitlines() or [""])[0]
    std = cxx_base()[1].replace("-std=", "")
    print(f"  コンパイラ: {cxx}（{ver}）、{std}")
    if kind == "clang":
        print(YELLOW("    GCC が見つからないので clang を使っています（bits/stdc++.h はライブラリの compat/ で補います）。"))
        print(YELLOW("    AtCoder のジャッジは GCC なので、ごくまれに手元と結果が違うことがあります。"))
        if not (LIB_ROOT / "compat" / "bits" / "stdc++.h").exists():
            print(RED("    ライブラリに compat/bits/stdc++.h がありません。kyopro-library を git pull してください。"))
    tool = "clip.exe" if is_wsl() else ("pbcopy" if sys.platform == "darwin" else next((c for c in ["wl-copy", "xclip", "xsel"] if shutil.which(c)), "なし"))
    print(f"  クリップボード: {tool}")
    print(f"  ライブラリ: {LIB_ROOT} {'あり' if LIB_DIR.exists() else RED('見つかりません')}")
    if LIB_DIR.exists():
        files = [p.relative_to(LIB_ROOT).as_posix() for p in LIB_DIR.rglob("*.hpp")]
        issues = library_publish_problems(files)
        print("  ライブラリの公開状態: " + (GREEN("すべて push 済み") if not issues else RED("未公開の変更あり")))
        for s in issues:
            print(RED("    - " + s))
    vscode = ROOT / ".vscode" / "settings.json"
    if vscode.exists() and '"github.copilot.enable"' in vscode.read_text(encoding="utf-8"):
        print("  VS Code: このフォルダでは AI の補完をオフにする設定が入っています")


def main() -> None:
    ap = argparse.ArgumentParser(prog="kp", description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("new", help="問題のファイルとサンプルを作る")
    p.add_argument("target", help="コンテスト ID（abc400 など）か問題の URL")
    p.add_argument("letters", nargs="*", help="問題の記号（a b c）。省略するとコンテストの全問題")
    p.set_defaults(func=cmd_new)
    p = sub.add_parser("sandbox", help="試し書き用の sandbox/main.cpp を用意する（解答集には残らない）")
    p.add_argument("target", nargs="?", help="問題の URL か問題 ID（abc400_c など）。渡すとサンプルを tests/sandbox/ に取る")
    p.add_argument("--reset", action="store_true", help="sandbox/main.cpp を空のひな形に戻す")
    p.set_defaults(func=cmd_sandbox)
    for name, fn, h in [("test", cmd_test, "サンプルで確かめる"), ("run", cmd_run, "手で入力して動かす"),
                        ("bundle", cmd_bundle, "展開した結果を表示する")]:
        p = sub.add_parser(name, help=h)
        p.add_argument("file", nargs="?")
        p.set_defaults(func=fn)
    p = sub.add_parser("copy", help="展開してクリップボードにコピーする（提出用）")
    p.add_argument("file", nargs="?")
    p.add_argument("--force", action="store_true", help="ライブラリに未公開の変更があってもコピーする")
    p.set_defaults(func=cmd_copy)
    p = sub.add_parser("find", help="解いた問題を探す")
    p.add_argument("words", nargs="+")
    p.add_argument("-c", "--code", action="store_true", help="コードの中も探す")
    p.add_argument("-n", "--limit", type=int, default=10)
    p.set_defaults(func=cmd_find)
    p = sub.add_parser("similar", help="タグが近い問題を出す")
    p.add_argument("id")
    p.add_argument("-n", "--limit", type=int, default=5)
    p.set_defaults(func=cmd_similar)
    p = sub.add_parser("index", help="索引と閲覧ページを作り直す")
    p.add_argument("--fetch-difficulty", action="store_true", help="AtCoder Problems から難易度を取ってきて空欄を埋める")
    p.add_argument("--rebundle", action="store_true", help="展開済みのコードを今のライブラリで全部作り直す（提出したものも上書きする）")
    p.set_defaults(func=cmd_index)
    sub.add_parser("open", help="閲覧ページをブラウザで開く").set_defaults(func=cmd_open)
    sub.add_parser("doctor", help="環境を確かめる").set_defaults(func=cmd_doctor)
    args = ap.parse_args()
    args.func(args)


if __name__ == "__main__":
    main()
