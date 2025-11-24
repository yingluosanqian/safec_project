#!/usr/bin/env python3

from __future__ import annotations

import argparse
import os
import shutil
import subprocess
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent

BSC_DEFAULT_ARGS = [
    "-I/opt/compiler/llvm-project/libcbs/src/string",
    "-I/opt/compiler/llvm-project/libcbs/src/hash",
    "-I/opt/compiler/llvm-project/libcbs/src/raw_vec",
    "-I/opt/compiler/llvm-project/libcbs/src/cell",
    "-I/opt/compiler/llvm-project/libcbs/src/raw_table",
    "-I/opt/compiler/llvm-project/libcbs/src/vec",
    "-I/opt/compiler/llvm-project/libcbs/src/map",
    "-I/opt/compiler/llvm-project/libcbs/src/rc",
    "-I/opt/compiler/llvm-project/libcbs/src/result",
    "-I/opt/compiler/llvm-project/libcbs/src/list",
    "-I/opt/compiler/llvm-project/libcbs/src/option",
    "-I/opt/compiler/llvm-project/libcbs/src/bishengc_safety",
    "-I/opt/compiler/llvm-project/libcbs/src/scheduler",
    "-L/opt/compiler/llvm-project/build/lib/",
    "-lstdcbs",
    "/opt/compiler/llvm-project/libcbs/src/hash/sip.cbs",
    "/opt/compiler/llvm-project/libcbs/src/string/string.cbs",
    "/opt/compiler/llvm-project/libcbs/src/raw_table/raw_table.cbs",
    "/opt/compiler/llvm-project/libcbs/src/bishengc_safety/bishengc_safety.cbs",
    "/opt/compiler/llvm-project/libcbs/src/scheduler/scheduler.cbs",
]


def find_unique_file(directory: Path, suffix: str) -> Path | None:
    files = sorted(directory.glob(f"*{suffix}"))
    if len(files) != 1:
        return None
    return files[0]


def run(cmd, *, cwd: Path | None = None, capture_output: bool = False):
    return subprocess.run(
        cmd,
        cwd=cwd,
        check=True,
        text=True,
        stdout=subprocess.PIPE if capture_output else None,
        stderr=subprocess.PIPE if capture_output else None,
    )


def build_binary(
    source: Path,
    output: Path,
    kind: str,
    *,
    c_compiler: str,
    cbs_compiler: str,
    cbs_extra: list[str],
):
    if kind == "c":
        cmd = [c_compiler, str(source), "-o", str(output)]
    elif kind == "cbs":
        cmd = [cbs_compiler, *cbs_extra, str(source), "-o", str(output)]
    else:
        raise ValueError(f"Unknown kind {kind}")
    run(cmd, cwd=source.parent)


def run_time(time_bin: str, binary: Path) -> float:
    cmd = [time_bin, "-f", "%e", str(binary)]
    completed = run(cmd, cwd=binary.parent, capture_output=True)
    stderr_lines = completed.stderr.strip().splitlines()
    if not stderr_lines:
        raise RuntimeError(f"Missing timing output for {binary}")
    value = stderr_lines[-1]
    try:
        return float(value)
    except ValueError as exc:  # noqa: BLE001
        raise RuntimeError(
            f"Cannot parse time output '{value}' for {binary}") from exc


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--time",
        default="/usr/bin/time",
        help="time binary to invoke (default: %(default)s)",
    )
    parser.add_argument(
        "--c-compiler",
        default=os.environ.get("gcc", "gcc"),
        help="C compiler to invoke (default: %(default)s)",
    )
    parser.add_argument(
        "--cbs-compiler",
        default=os.environ.get("BSC_CLANG", "clang"),
        help="BiShengC compiler binary (default: env BSC_CLANG or %(default)s)",
    )
    parser.add_argument(
        "--cbs-extra",
        action="append",
        metavar="ARG",
        help="extra argument to pass to the BiShengC compiler (repeatable)",
    )
    parser.add_argument(
        "--limit",
        type=int,
        metavar="N",
        help="only measure the first N workloads (default: all)",
    )
    args = parser.parse_args()

    if shutil.which(args.time) is None:
        print(f"error: cannot find time binary '{args.time}'", file=sys.stderr)
        return 1
    if shutil.which(args.c_compiler) is None:
        print(
            f"error: cannot find C compiler '{args.c_compiler}'",
            file=sys.stderr,
        )
        return 1
    if shutil.which(args.cbs_compiler) is None:
        print(
            f"error: cannot find BiShengC compiler '{args.cbs_compiler}'",
            file=sys.stderr,
        )
        print(
            "hint: pass --cbs-compiler or export BSC_CLANG with full path",
            file=sys.stderr,
        )
        return 1
    cbs_extra = args.cbs_extra if args.cbs_extra is not None else BSC_DEFAULT_ARGS

    rows: list[tuple[str, float | None, float | None]] = []

    processed = 0
    for sub in sorted(REPO_ROOT.iterdir()):
        if not sub.is_dir():
            continue
        cbs = find_unique_file(sub, ".cbs")
        c_src = find_unique_file(sub, ".c")
        if not cbs or not c_src:
            continue

        cbs_bin = sub / ".perf_cbs_bin"
        c_bin = sub / ".perf_c_bin"

        try:
            build_binary(
                cbs,
                cbs_bin,
                "cbs",
                c_compiler=args.c_compiler,
                cbs_compiler=args.cbs_compiler,
                cbs_extra=cbs_extra,
            )
            build_binary(
                c_src,
                c_bin,
                "c",
                c_compiler=args.c_compiler,
                cbs_compiler=args.cbs_compiler,
                cbs_extra=cbs_extra,
            )
            cbs_time = run_time(args.time, cbs_bin)
            c_time = run_time(args.time, c_bin)
        except subprocess.CalledProcessError as exc:
            print(
                f"[{sub.name}] command failed: {' '.join(exc.cmd)}",
                file=sys.stderr,
            )
            cbs_time = c_time = None
        except Exception as exc:  # noqa: BLE001
            print(f"[{sub.name}] {exc}", file=sys.stderr)
            cbs_time = c_time = None
        finally:
            for artifact in (cbs_bin, c_bin):
                if artifact.exists():
                    artifact.unlink()

        rows.append((sub.name, c_time, cbs_time))
        processed += 1
        if args.limit is not None and processed >= args.limit:
            break

    header = f"{'workload':25} {'C (s)':>12} {'BiShengC (s)':>16} {'C/CBS':>10}"
    print(header)
    print("-" * len(header))
    ratios: list[float] = []
    for name, c_time, cbs_time in rows:
        if c_time is None or cbs_time is None:
            ratio = "n/a"
            c_val = c_time if c_time is not None else float("nan")
            cbs_val = cbs_time if cbs_time is not None else float("nan")
            c_str = f"{c_val:.3f}" if c_time is not None else "fail"
            cbs_str = f"{cbs_val:.3f}" if cbs_time is not None else "fail"
        else:
            if c_time == 0 and cbs_time == 0:
                ratio_val = 1.0
            elif cbs_time:
                ratio_val = c_time / cbs_time
            else:
                ratio_val = float("inf")
            c_str = f"{c_time:.3f}"
            cbs_str = f"{cbs_time:.3f}"
            ratio = f"{ratio_val:.3f}" if ratio_val != float("inf") else "inf"
            if cbs_time > 0:
                ratios.append(ratio_val)
        print(f"{name:25} {c_str:>12} {cbs_str:>16} {ratio:>10}")

    total = len(rows)
    print(f"\nTotal workloads compared: {total}")
    if ratios:
        avg_ratio = sum(ratios) / len(ratios)
        print(f"Average C/CBS ratio: {avg_ratio:.3f}")
    else:
        print("Average C/CBS ratio: n/a (no successful pairs)")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
