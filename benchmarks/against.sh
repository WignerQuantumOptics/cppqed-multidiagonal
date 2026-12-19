#!/usr/bin/env bash
# Part of the cppqed-multidiagonal benchmark suite. BSL-1.0.
# Measures this checkout against another revision of the library, e.g. a branch against main before it is
# merged: sets up a build of the other revision beside an existing build of this one, and runs the two in
# one session of benchmarks/run.sh, where their processes alternate.
#
# usage: benchmarks/against.sh [options of run.sh] OUTDIR BUILDDIR REVISION
#
#   OUTDIR     where the results go, as for run.sh: must not exist yet or be empty
#   BUILDDIR   a Release build directory of this checkout, configured as the header of run.sh says. The other
#              revision is built like it: with its generator, compiler, flags and -march setting, and with the
#              packages (Boost, Eigen, …) from where this build found them.
#   REVISION   what to measure against: a branch (origin/main), a tag (v0.6.0) or a commit
#
# The options are those of run.sh and go to it unchanged: --core C or --no-pin, --rounds N, --suites LIST,
# --pages LIST, --smoke.
#
# The other revision is checked out as a git worktree in BUILDDIR-LABEL-src and built in BUILDDIR-LABEL. LABEL
# is REVISION without its remote (origin/main: main); this checkout's label is its branch, or its abbreviated
# commit where no branch is checked out. Both directories are kept, and the next session against the same
# revision uses them again. To remove them: git worktree remove BUILDDIR-LABEL-src, and delete BUILDDIR-LABEL.
#
# Network: the build of this checkout fetches what its CMakeLists.txt declares and BUILDDIR doesn't hold yet
# (the Kokkos mdspan, at the first configure step after it became a dependency). Nothing is fetched for the
# other revision: it is built without the tests, and is pointed at BUILDDIR's copy of mdspan.
#
# After the session:
#   OUTDIR/REPORT.md      every value of both builds (reduce.py report)
#   OUTDIR/AGAINST.md     this checkout's times over those of the other revision (reduce.py builds), whose
#                         summary is also printed
set -euo pipefail

die() { echo "against.sh: $*" >&2; exit 2; }

here=$(cd "$(dirname "$0")" && pwd)
repo=$(git -C "$here" rev-parse --show-toplevel 2>/dev/null) || die "$here is not in a git checkout"
repo=$(cd "$repo" && pwd -P)

options=()
while [[ $# -gt 0 && $1 == --* ]]; do
  case $1 in
    --core|--rounds|--suites|--pages) [[ $# -ge 2 ]] || die "$1 needs a value"; options+=("$1" "$2"); shift 2;;
    --no-pin|--smoke) options+=("$1"); shift;;
    *) die "unknown option $1";;
  esac
done
[[ $# -eq 3 ]] || die "usage: against.sh [options of run.sh] OUTDIR BUILDDIR REVISION"
out=$1; builddir=$2; revision=$3

cache=$builddir/CMakeCache.txt
[[ -f $cache ]] || die "$builddir is not a CMake build directory"
builddir=$(cd "$builddir" && pwd); cache=$builddir/CMakeCache.txt
cacheValue() { sed -n "s/^$1:[A-Z]*=//p" "$cache" | head -1; }

[[ $(cd "$(cacheValue CMAKE_HOME_DIRECTORY)" 2>/dev/null && pwd -P) == "$repo" ]] \
  || die "$builddir is a build of $(cacheValue CMAKE_HOME_DIRECTORY), not of this checkout ($repo)"
[[ $(cacheValue CMAKE_BUILD_TYPE) == Release ]] \
  || echo "against.sh: note: $builddir is a '$(cacheValue CMAKE_BUILD_TYPE)' build, not Release" >&2
if [[ -e $out ]]; then
  [[ -d $out && -z $(ls -A "$out") ]] || die "$out exists and is not empty: results are never overwritten"
fi

sha=$(git -C "$repo" rev-parse --verify --quiet "$revision^{commit}") || die "no such revision in $repo: $revision (fetch it first?)"
sanitized() { printf %s "$1" | tr -c 'A-Za-z0-9._-' '-'; }
thisLabel=$(sanitized "$(git -C "$repo" symbolic-ref --short -q HEAD || git -C "$repo" rev-parse --short HEAD)")
otherLabel=$(sanitized "${revision##*/}")
[[ $otherLabel != "$thisLabel" ]] || otherLabel+=-${sha:0:7}

# ── the other revision: its source as a worktree, its build configured like BUILDDIR ───────────────────────

src=$builddir-$otherLabel-src; other=$builddir-$otherLabel
if [[ -e $src ]]; then
  [[ $(git -C "$src" rev-parse --show-toplevel 2>/dev/null) == "$src" ]] || die "$src exists and is not a git worktree"
  [[ -z $(git -C "$src" status --porcelain) ]] || die "$src has uncommitted changes"
  git -C "$src" checkout --quiet --detach "$sha"
else
  git -C "$repo" worktree add --quiet --detach "$src" "$sha"
fi

arguments=(-G "$(cacheValue CMAKE_GENERATOR)" -DBUILD_TESTING=OFF)
for name in CMAKE_BUILD_TYPE CMAKE_CXX_COMPILER CMAKE_CXX_FLAGS CMAKE_CXX_FLAGS_RELEASE CMAKE_EXE_LINKER_FLAGS \
            CMAKE_BUILD_RPATH CMAKE_PREFIX_PATH MULTIDIAGONAL_BENCHMARK_NATIVE FETCHCONTENT_FULLY_DISCONNECTED; do
  value=$(cacheValue "$name"); [[ -z $value ]] || arguments+=("-D$name=$value")
done
# where BUILDDIR found its packages: the <package>_DIR entries of type PATH (those of fetched packages are of
# another type, and point into BUILDDIR)
while IFS= read -r entry; do
  [[ ${entry#*=} == *-NOTFOUND || ${entry#*=} == "$builddir"/* ]] || arguments+=("-D$entry")
done < <(grep -E '^[A-Za-z0-9_.+-]+_DIR:PATH=.' "$cache" | grep -v '^FETCHCONTENT_' || true)
mdspan=$(cacheValue mdspan_SOURCE_DIR)
[[ -z $mdspan || ! -d $mdspan ]] || arguments+=("-DFETCHCONTENT_SOURCE_DIR_MDSPAN=$mdspan")

mkdir -p "$other"
echo "against.sh: $otherLabel (${sha:0:7}) in $other, configured like $builddir" >&2
cmake -S "$src" -B "$other" "${arguments[@]}" > "$other/configure.log" 2>&1 \
  || die "configuring $otherLabel failed, see $other/configure.log"

# ── the session, and what it says ─────────────────────────────────────────────────────────────────────

"$here/run.sh" "${options[@]}" "$out" "$otherLabel=$other" "$thisLabel=$builddir"

"$here/reduce.py" report "$out" > "$out/REPORT.md"
"$here/reduce.py" builds "$out" "$otherLabel" "$thisLabel" > "$out/AGAINST.md"
sed -n '/^## Summary/,/^## `/p' "$out/AGAINST.md" | sed '$d'
echo "against.sh: all figures in $out/AGAINST.md" >&2
