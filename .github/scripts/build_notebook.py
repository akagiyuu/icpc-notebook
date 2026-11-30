import argparse
import os
import shutil
import subprocess
import sys
import tempfile

EXTS = {
    ".cc": "C++",
    ".cpp": "C++",
    ".hpp": "C++",
    ".c": "C",
    ".java": "Java",
    ".py": "Python",
    ".tex": "Tex",
    ".go": "Golang",
}
SECTIONS = ["\\section{", "\\subsection{", "\\subsubsection{"]

HEADER_TEMPLATE = r"""\documentclass[${fontSize},${paper},landscape,twoside]{extarticle}
\usepackage[utf8]{inputenc}
\usepackage[english]{babel}
\usepackage{listings}
\usepackage[usenames,dvipsnames]{color}
\usepackage{amsmath}
\usepackage{verbatim}
\usepackage{hyperref}
\usepackage{geometry}
\usepackage{multicol}
\usepackage{graphicx}
\usepackage{titlesec}
\geometry{verbose,landscape,${paper},tmargin=${tmargin},bmargin=${bmargin},lmargin=${lmargin},rmargin=${rmargin}}
\definecolor{dkgreen}{rgb}{0,0.6,0}
\definecolor{gray}{rgb}{0.5,0.5,0.5}
\definecolor{mauve}{rgb}{0.58,0,0.82}
\lstset{frame=tb,
  language=C++,
  aboveskip=${aboveskip},
  belowskip=${belowskip},
  showstringspaces=false,
  columns=flexible,
  basicstyle={${codeStyle}},
  numbers=none,
  numberstyle=\tiny\color{gray},
  keywordstyle=\color{blue},
  commentstyle=\color{dkgreen},
  stringstyle=\color{mauve},
  breaklines=true,
  breakatwhitespace=true,
  tabsize=2,
  keepspaces=true,
}
\setlength{\columnsep}{${columnsep}}
\setlength{\columnseprule}{1px}
\titlespacing*{\section}{0pt}{4pt}{2pt}
\titlespacing*{\subsection}{0pt}{3pt}{1pt}
\titlespacing*{\subsubsection}{0pt}{2pt}{1pt}
\usepackage{fancyhdr}
\pagestyle{fancy}
\fancyhf{}
\renewcommand{\headrulewidth}{0pt}
\fancyhead[R]{\thepage}
\fancyhead[L]{${initials}}
\begin{document}
\title{Team notebook}
\author{${author}}
\maketitle
\begin{multicols}{${columns}}
\tableofcontents
\lstloadlanguages{C++,Java}
"""


def escape_tex_title(name: str) -> str:
    return name.replace("_", "\\_")


def walk(path: str, depth: int) -> str:
    ans = ""
    d = min(depth, len(SECTIONS) - 1)
    for entry in sorted(os.listdir(path)):
        if entry.startswith("."):
            continue
        full = os.path.join(path, entry)
        if os.path.isdir(full):
            ans += "\n" + SECTIONS[d] + escape_tex_title(entry) + "}\n" + walk(full, depth + 1)
        else:
            ext = os.path.splitext(entry)[1]
            if ext in EXTS:
                title = os.path.splitext(entry)[0]
                ans += "\n" + SECTIONS[d] + escape_tex_title(title) + "}\n"
                with open(full, "r", encoding="utf-8", errors="replace") as fp:
                    content = fp.read()
                if ext != ".tex":
                    content_safe = content.replace("å", "a").replace("ö", "o")
                    if not content_safe.endswith("\n"):
                        content_safe += "\n"
                    ans += f"\\begin{{lstlisting}}[language={EXTS[ext]}]\n{content_safe}\\end{{lstlisting}}\n"
                else:
                    ans += content + "\n"
    return ans


def main() -> int:
    parser = argparse.ArgumentParser(description="Build compact ICPC notebook PDF")
    parser.add_argument("src", nargs="?", default="src")
    parser.add_argument("-o", "--output", default="notebook.pdf")
    parser.add_argument("-a", "--author", default="FPTU-SRO")
    parser.add_argument("-i", "--initials", default="SRO")
    parser.add_argument("-s", "--size", default="9pt")
    parser.add_argument("-c", "--columns", type=int, default=4)
    parser.add_argument("-p", "--paper", default="a4paper")
    parser.add_argument("--max-pages", type=int, default=25)
    parser.add_argument("--watermark-image", action="append", default=[])
    parser.add_argument("--watermark-height", default="2.4cm")
    parser.add_argument("--watermark-opacity", default="0.10")
    args = parser.parse_args()

    watermark_block = ""
    logo_copies = []
    if args.watermark_image:
        gfx_parts = []
        for idx, img_arg in enumerate(args.watermark_image):
            src_logo = os.path.abspath(img_arg)
            if not os.path.exists(src_logo):
                print(f"ERROR: Watermark image not found: {src_logo}", file=sys.stderr)
                return 1
            ext = os.path.splitext(src_logo)[1] or ".png"
            logo_name = f"watermark_logo_{idx}{ext}"
            logo_copies.append((src_logo, logo_name))
            gfx_parts.append(
                f"\\raisebox{{-0.5\\height}}{{\\includegraphics[height={args.watermark_height}]{{{logo_name}}}}}"
            )
        joined_gfx = "\\hspace{0.8cm}".join(gfx_parts)
        watermark_block = (
            "\\usepackage{eso-pic,tikz}\n"
            "\\AddToShipoutPictureBG{%\n"
            "  \\begin{tikzpicture}[remember picture,overlay]\n"
            f"    \\node[opacity={args.watermark_opacity}] at (current page.center) {{{joined_gfx}}};\n"
            "  \\end{tikzpicture}%\n"
            "}\n"
        )

    hdr = (
        HEADER_TEMPLATE.replace("${author}", args.author)
        .replace("${initials}", args.initials)
        .replace("${fontSize}", args.size)
        .replace("${columns}", str(args.columns))
        .replace("${paper}", args.paper)
        .replace("${tmargin}", "1.3cm")
        .replace("${bmargin}", "1.3cm")
        .replace("${lmargin}", "0.9cm")
        .replace("${rmargin}", "0.9cm")
        .replace("${columnsep}", "0.2in")
        .replace("${aboveskip}", "1.5mm")
        .replace("${belowskip}", "1.5mm")
        .replace("${codeStyle}", r"\small\ttfamily")
        .replace("\\begin{document}", watermark_block + "\\begin{document}")
    )

    doc = hdr + walk(os.path.abspath(args.src), 0) + "\\end{multicols}\n\\end{document}\n"

    with tempfile.TemporaryDirectory() as tmpdir:
        for src_logo, logo_name in logo_copies:
            shutil.copy2(src_logo, os.path.join(tmpdir, logo_name))
        tex_path = os.path.join(tmpdir, "_notebook.tex")
        with open(tex_path, "w", encoding="utf-8") as fp:
            fp.write(doc)
        for _ in range(3):
            res = subprocess.run(
                ["pdflatex", "-interaction=nonstopmode", "_notebook.tex"],
                cwd=tmpdir,
                capture_output=True,
                text=True,
                errors="replace",
            )
        pdf_path = os.path.join(tmpdir, "_notebook.pdf")
        log_path = os.path.join(tmpdir, "_notebook.log")
        if not os.path.exists(pdf_path):
            print("ERROR: pdflatex failed to generate PDF", file=sys.stderr)
            if os.path.exists(log_path):
                with open(log_path, "r", encoding="utf-8", errors="replace") as fp:
                    print(fp.read()[-3000:], file=sys.stderr)
            return 1

        if os.path.exists(log_path):
            with open(log_path, "r", encoding="utf-8", errors="replace") as fp:
                errs = [l.strip() for l in fp if l.strip().startswith("!") or "Missing character" in l]
            if errs:
                print("ERROR: LaTeX reported errors/missing chars:", file=sys.stderr)
                for e in errs[:20]:
                    print(" ", e, file=sys.stderr)
                return 1

        info = subprocess.check_output(["pdfinfo", pdf_path], text=True)
        pages = -1
        for line in info.splitlines():
            if line.startswith("Pages:"):
                pages = int(line.split(":")[1].strip())
        print(f"Generated {args.output}: {pages} pages (max {args.max_pages})")
        shutil.copy2(pdf_path, args.output)
        if args.max_pages and pages > args.max_pages:
            print(f"ERROR: Page count {pages} exceeds limit {args.max_pages}", file=sys.stderr)
            return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
