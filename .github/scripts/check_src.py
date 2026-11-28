import os
import subprocess
import sys
import tempfile

ROOT = os.path.abspath("src")

HEADER = """#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<int, int>;
using vi = vector<int>;
#define sz(x) (int)(x).size()
#define all(x) begin(x), end(x)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define REP(i, n) for (int i = 0; i < (n); ++i)
#define emb emplace_back
"""

STANDALONE_FILES = [
    "Algorithm/DequeMinMax.cpp",
    "Algorithm/Ternary Search.cpp",
    "Algorithm/gentest.cpp",
    "DataStructures/LazySegWalk.cpp",
    "DataStructures/LiChaoTree.cpp",
    "DataStructures/LinkCutTree.cpp",
    "DataStructures/OrderStaticsTree.cpp",
    "DataStructures/PersistentSeg.cpp",
    "DataStructures/SegTreeBeats.cpp",
    "DataStructures/Treap.cpp",
    "DataStructures/WaveletTree.cpp",
    "DataStructures/XorBasis.cpp",
    "DataStructures/dsu with undo.cpp",
    "DataStructures/hull optimization.cpp",
    "DataStructures/kdTree.cpp",
    "DataStructures/line container.cpp",
    "DataStructures/persistent trie.cpp",
    "DataStructures/presistentDSU.cpp",
    "DataStructures/trie.cpp",
    "DP/AliensTrick.cpp",
    "DP/DP Digit.cpp",
    "DP/DP SOS.cpp",
    "DP/DivideAndConquer.cpp",
    "DP/SlopeTrick.cpp",
    "Graph/AllAboutTarjan.cpp",
    "Graph/TwoSAT.cpp",
    "Graph/delete on dsu.cpp",
    "Graph/find_triangles.cpp",
    "Graph/Flow/Dinic.cpp",
    "Graph/Flow/GlobalMinCut.cpp",
    "Graph/Flow/MaxFlowFast.cpp",
    "Graph/Matching/BipartiteMatching.cpp",
    "Graph/Matching/GeneralMatching.cpp",
    "Graph/Matching/Hungarian.cpp",
    "Graph/Tree/DSUonTree.cpp",
    "Graph/Tree/HLD.cpp",
    "Graph/Tree/VirtualTree.cpp",
    "Magic/FastIO.cpp",
    "Magic/OEIS.cpp",
    "Magic/fast knapsack.cpp",
    "Magic/fragma.cpp",
    "String/Aho.cpp",
    "String/KMP.cpp",
    "String/PalindromicTree.cpp",
    "String/minimal string rotation.cc",
    "String/suffix automaton.cc",
]


def check_formatting() -> int:
    errors = 0
    total = 0
    for dp, _, fns in os.walk(ROOT):
        for f in sorted(fns):
            total += 1
            p = os.path.join(dp, f)
            rel = os.path.relpath(p, ROOT)
            with open(p, "r", encoding="utf-8", errors="replace") as fp:
                lines = fp.readlines()
            for idx, line in enumerate(lines, 1):
                if line.strip() == "":
                    print(f"FORMAT ERROR: {rel}:{idx} is blank", file=sys.stderr)
                    errors += 1
                if line.rstrip("\r\n") != line.rstrip():
                    print(f"FORMAT ERROR: {rel}:{idx} has trailing whitespace", file=sys.stderr)
                    errors += 1
    print(f"Checked {total} files in src/: {errors} formatting issues.")
    return 1 if errors else 0


def check_compile() -> int:
    cxx = os.environ.get("CXX", "g++")
    with tempfile.TemporaryDirectory() as td:
        for rel in STANDALONE_FILES:
            p = os.path.join(ROOT, rel)
            with open(p, "r", encoding="utf-8", errors="replace") as fp:
                code = fp.read()
            tp = os.path.join(td, "t.cpp")
            with open(tp, "w", encoding="utf-8") as fp:
                fp.write(HEADER + "\n" + code + "\n")
            res = subprocess.run([cxx, "-fsyntax-only", "-std=c++17", "-Wall", tp], capture_output=True, text=True)
            if res.returncode != 0:
                print(f"COMPILE ERROR in {rel}:\n{res.stderr}", file=sys.stderr)
                return 1

        # Combined DinicFlow + GomoryHu + FlowWithLowerBounds check
        combined = HEADER + "\n"
        for rel in ["Graph/Flow/Dinic.cpp", "Graph/Flow/GomoryHu.cpp", "Graph/Flow/FlowWithLowerBounds.cpp"]:
            with open(os.path.join(ROOT, rel), "r", encoding="utf-8", errors="replace") as fp:
                combined += fp.read() + "\n"
        tp = os.path.join(td, "flow_bundle.cpp")
        with open(tp, "w", encoding="utf-8") as fp:
            fp.write(combined)
        res = subprocess.run([cxx, "-fsyntax-only", "-std=c++17", "-Wall", tp], capture_output=True, text=True)
        if res.returncode != 0:
            print(f"COMPILE ERROR in Flow bundle:\n{res.stderr}", file=sys.stderr)
            return 1

    print(f"Compiled {len(STANDALONE_FILES) + 1} targets cleanly.")
    return 0


if __name__ == "__main__":
    rc = check_formatting()
    if rc == 0:
        rc = check_compile()
    raise SystemExit(rc)
