# CLAUDE.md — cppqed-multidiagonal

Header-only C++23 library for operators on tensor-product Hilbert spaces that are
**multidiagonal**: every nonzero matrix element moves a fixed number of quanta per axis.
Extracted from C++QED v3 (github.com/WignerQuantumOptics/cppqed), which consumes it through
FetchContent pinned to a commit SHA (or an installed 0.6.x). A change here reaches
C++QED only when its pin is bumped; its jc_qjmc regression test must still pass then.
It is being prepared for standalone publication, so API stability, honest documentation
and test coverage matter more than feature growth.

Released as v0.6.0. No DOI yet. License: BSL-1.0.

**This is the branch `mdspan`: the migration of the views to `std::mdspan` (#19), with a pull request to `main`.**
Decided by András on 2026-12-30, reversing #14:
- **Paper 1 describes this version.** `main` and the releases up to v0.6.0 have the library's own `MultiArrayView`.
- **C++26 is not required.** The library stays a C++23 library. `mdspan` is the Kokkos reference implementation's
  unless the standard library has it together with `submdspan`.
- **Static dimensions are a possibility, not a feature.** An `mdspan` can carry the extent of an axis in its type, and
  the library accepts such views (tested). The paper mentions that much, with the caveat that it is not expected to
  change the kernels. No kernel that uses static extents, and no dimensions in the type of `MultiDiagonal`.

The branch breaks the API that C++QED uses, so C++QED cannot pin it before its own side is ported (cppqed#76–#78).
What is open before the merge is listed under "Open items", point 2. Don't merge or release before András says so.

## Layout

```
include/multidiagonal/
  Traits.h            FWD, Hana/JSON setup, passByValue_v, ReferenceMF/ConstReferenceMF
  Mdspan.h            the namespace alias mds: std where it has mdspan and submdspan, otherwise Kokkos
  MultiArray.h        MultiArray (owning, move-only); the views are aliases of mds::mdspan:
                      MultiArrayView (layout_stride), MultiArrayContiguousView (layout_left)
  MultiArrayComplex.h dcomp specializations, textbookProduct, directProduct, twoTimesRealPartOf…, Eigen interop
  MultiDiagonal.h     the operator algebra, including identity() and composition
tests/                Catch2 v3 suites: testMultiArray, testMultiArrayComplex, testMultiDiagonal
  consumer/           downstream CMake project for the CI consumer job; consumer.cc starts with
                      the README's usage example
benchmarks/           benchmarkMultiDiagonal.cc, plot.py; kernels.cc (loop experiments);
                      run.sh (the driver of a measuring session), against.sh (a session of this checkout
                      against another revision), reduce.py (its results as tables),
                      tables.py (the tables of performance.md, generated from results/),
                      results/ (raw results and REPORT.md per session);
                      performance.md (measurements and outlook, a Doxygen page)
cmake/                package config template
Doxyfile              API docs; README.md is the main page, read through doxygen-math.sed
                      (Doxygen 1.9 does not understand GitHub's $…$ math)
```

- Consumers include the headers as `<multidiagonal/X.h>`, and they install there (#2).
  The prefix keeps `Traits.h` from colliding with C++QED's own. Within the library the
  headers include each other with quotes, which resolve to the sibling file first.
- There is no `SliceIterator.h` here. It exists only in C++QED (`CPPQEDutils/`), and
  where it should live is an open decision (cppqed C-04). The doc comment of `incrementMultiIndex`
  in `MultiArray.h` still refers to it.

The library is header-only and exposed as an INTERFACE target `cppqed::multidiagonal`.
Do not add translation units. Everything defined at namespace scope in a header must be
`inline` or a template, otherwise there will be ODR violations in consumers.

## Build and test

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

- A Debug build enables the bounds checks and the dimension checks of application, and the tests exercise them.
  The algebra (`+=` and what goes through it, `*`, reading JSON) checks dimensions in every build (#31): it runs
  at setup time, so don't put such a check under `NDEBUG`.
  CI runs Debug×Release × GCC/Clang with `CMAKE_COMPILE_WARNING_AS_ERROR=ON`, so code
  must compile warning-free under `-Wall -Wextra -Wpedantic` on both compilers. CI builds
  the benchmarks with `MULTIDIAGONAL_BENCHMARK_NATIVE=OFF`: the runners' processors vary, and
  Clang 18 with `-march=native` warns about AVX10 on some of them.
- CI also runs an ASan+UBSan job (Clang Debug, tests and benchmark smoke) and a consumer
  job: `tests/consumer` is a separate CMake project that uses the library via
  `find_package` after install and via FetchContent at the pushed SHA. Runners are pinned
  to `ubuntu-24.04` and actions to commit SHAs.
- C++23 is required (`0uz` literals, `std::ranges::fold_left`, the multidimensional subscript `m[i,j]`), which
  means roughly GCC ≥ 13 or Clang ≥ 17.
- mdspan: `Mdspan.h` takes the standard library's only where it has `std::submdspan` too (C++26), and the Kokkos
  reference implementation otherwise (kokkos/mdspan, Apache-2.0 WITH LLVM-exception, header-only). No compiler here or
  in CI has `std::submdspan` (GCC 13 and 14, Clang 18 with libstdc++), so **only the Kokkos branch of `Mdspan.h` has
  ever been compiled**. CMake makes the Kokkos headers available in any case: pinned to the commit of release 5.3.0,
  an installed mdspan ≥ 5.3 preferred (`FIND_PACKAGE_ARGS`), target `mdspan::mdspan`. A fetched mdspan is installed
  along with the library (its own install rules), and the package config calls `find_dependency(mdspan)`.
  Offline: `FETCHCONTENT_SOURCE_DIR_MDSPAN`. Bumping the pin: update the SHA and its version comment.
  The standard is 23 unless `-DCMAKE_CXX_STANDARD` asks for a later one. A top-level configure step reports which
  mdspan its translation units get (`MULTIDIAGONAL_STD_MDSPAN`).
- Catch2 (tests only) is pinned to a full commit SHA, and an installed Catch2 3 is used when found (#11).
  Otherwise the configure step downloads it through FetchContent; see the working rules at the end of
  this file. Offline: `FETCHCONTENT_FULLY_DISCONNECTED=ON` plus `FETCHCONTENT_SOURCE_DIR_CATCH2`.
- Options: `MULTIDIAGONAL_BUILD_BENCHMARKS` (default ON), `MULTIDIAGONAL_BENCHMARK_NATIVE` (ON),
  `MULTIDIAGONAL_INSTALL` (ON only in a top-level build). Tests and benchmarks are built only at top
  level. The INTERFACE target carries `cxx_std_23`; minimum Boost 1.80 and Eigen 3.4 (Eigen found without
  a version and checked afterwards, so that Eigen 5 is accepted), repeated in the package config (#9).
- Clang 23 warns about Catch2's `__COUNTER__` under `-Wpedantic` (`-Wc2y-extensions`); the test target
  turns that warning off where the compiler has it (#24). CI's Clang 18 doesn't, so CI doesn't cover it.

## Core representation (MultiDiagonal.h)

- `MultiDiagonal<RANK>` stores `std::map<std::array<ptrdiff_t,RANK>, Diagonal>`, where
  `Diagonal = MultiArray<dcomp,RANK>`.
  - The key is the **signed offset per axis**, i.e. the quanta moved. Positive means
    upper, negative means lower, and 0 means main.
  - A diagonal at offset d on an axis of dimension N has length N−|d| along that axis.
- The map is ordered deliberately, because it makes accumulation order deterministic and
  results reproducible. Do not switch it to `unordered_map`.
- Composition `A * B` (AB) follows the rule that offsets add.
  - It runs over all pairs of diagonals, with per-axis window arithmetic.
  - Colliding offset pairs must accumulate into the same output diagonal (finding F1b).
  - Composition is rank-general.
- Direct product `A % B` (A⊗B) concatenates the offset arrays and takes the `directProduct` of
  the diagonals. The spelling is #30 (decided 2026-11-10, v0.6.0), replacing `|` for composition and `*`
  for the direct product: `*` and `%` share multiplicative precedence, so neither binds silently around
  a `+` (`|` binds more loosely than `+`); a misparse of a mixed expression typically fails to compile
  for mismatched ranks. Scalar multiplication stays `c * A`.
- Hermitian conjugation negates the key **and** conjugates the values. (Not to be confused
  with F4, which concerned the dense `hermitianConjugateSelf`.) The value conjugation is
  covered by complex-valued tests against the dense adjoint (#4); keep at least one
  conjugated operator in the suite genuinely complex.
- Application `y += A ψ` has accumulate semantics. Callers in C++QED apply H/i; the
  library does not care about that convention.
  - `operator()(t,psi,dpsidt)` takes the views for whole states. `applyToSlice(psi,dpsidt,stateSize)` is for slices of
    a state of `stateSize` amplitudes: the choice of the loop shape depends on that size (#27), and an `mdspan` doesn't
    know it.
- **No frequency or interaction-picture information lives here.** This is a decided
  design boundary, recorded for the paper. Phase tabulation, i.e. a `(coefficients,
  frequencies)` pair of MultiDiagonals, belongs to C++QED proper. Do not add it to this
  repo.
- Construction (#15, decided 2026-11-07): `multidiagonal::diagonal(offset, values)` gives the rank-1
  operator with one diagonal (dimension `values.size()+|offset|`), and operators are built from these
  with `+`, `*` and `%` (spelling #30). Only a diagonal whose coefficients don't factorize over the axes is emplaced
  into `diagonals` directly. The README's usage example is the first part of
  `tests/consumer/consumer.cc`; keep the two in sync.
- Rank-1 construction from raw storage goes through `multiarray::fromStorage`. The vector
  constructor was removed to fix an ambiguity (finding F9).

## MultiArray and mdspan facts that are easy to get wrong

- Memory layout:
  - Owning arrays are stored first index fastest: `layout_left`, which `calculateStrides` reproduces (axis 0 has
    stride 1). Don't change it: the layout underpins the leading-dimension performance argument.
  - `incrementMultiIndex` iterates in the opposite order, last index fastest. Both
    docstrings say so (#13).
- The views are `mds::mdspan`s with dynamic extents of index type `size_t` and the default accessor, used through
  aliases, with no wrapper class:
  - `MultiArrayView<T,RANK>` (`layout_stride`) is the parameter type of everything that takes a view of a state.
    `MultiArrayConstView<T,RANK>` is `MultiArrayView<const T,RANK>`.
  - `MultiArrayContiguousView<T,RANK>` (`layout_left`) is what `MultiArray::view()` gives. It converts implicitly to
    `MultiArrayView`, and so does every result of `mds::submdspan`; not the other way round.
  - They are passed by value. `MultiArray` owns its data and is move-only. `passByValue_v<T>` encodes this split.
- **`RANK` cannot be deduced from `MultiArrayView<T,RANK>`**: `mds::dextents<size_t,RANK>` is an alias through a nested
  type, a non-deduced context, in Kokkos, libstdc++ and libc++ alike.
  - A function template over views of any rank takes `multi_array_view auto` (any `mdspan`), or `mds::mdspan<T,E,L>`
    with `E` and `L` deduced; the rank is `E::rank()`. `extentsOf` and `stridesOf` give `Extents<RANK>` arrays.
  - Such a template doesn't take an owning array (no conversion during deduction): pass `ma.view()`.
  - Where the rank comes from elsewhere (a class template's parameter, as in `MultiDiagonal<RANK>::operator()`, or
    another argument), the alias works as a parameter type, and arguments convert.
- A view holds a pointer to its element of all-zero indices (`data_handle()`), its extents and its strides. It has
  **no offset and no span of the whole storage**:
  - `applyToSlice` therefore takes the size of the state as an argument (see "Core representation").
  - `checkContiguous` can only compare the strides with those of `layout_left`. A contiguous block of a larger array
    passes, which it didn't with the own views; that is correct for what the callers do.
- `hermitianConjugateSelf` and `twoTimesRealPartOfSelf` take views, because C++QED's
  master equation has its ODE derivative only as a view. They address the elements through `data_handle()`,
  so the view must be contiguous, first index fastest. A `layout_left` view is by its type; for any other,
  `checkContiguous` enforces it in Debug (#8).
- Bounds: `MultiArray::operator[]` checks in Debug and throws `std::range_error`, as before. A view's `v[i,j]` is the
  `mdspan`'s own and is **not checked** (Kokkos 5.3 doesn't check it in any build); `v.at(i,j)` checks in every
  build and throws `std::out_of_range`. An accessor policy cannot give the per-axis check: it sees only the flat
  offset.
- `MultiArray` holds no view of itself; `view()` makes one per call. So nothing needs re-seating after a move or a
  `load()` (finding F3 can't recur), and a view dangles when the storage is reallocated, like any pointer into a
  `std::vector`.
- `layout_stride` requires positive strides. An owning array with a zero extent on an axis before the last has
  `layout_left` strides of zero after it; converting its view to `MultiArrayView` is formally outside the
  precondition. Kokkos 5.3 carries the zero strides over without complaint, a hardened standard library may not.
  The library itself never converts a diagonal (the only arrays that can be empty) to a strided view.
- Slices come from `mds::submdspan` at any rank. The rank-2 `Placeholder` is gone.
- Extents may be partly static: `mds::mdspan<T, mds::extents<size_t,2,mds::dynamic_extent>, L>` for a qubit on axis 0.
  - Static to dynamic converts implicitly, so such a view goes wherever the all-dynamic aliases are taken (the
    operator's entry points, the helpers, `assignTo`); dynamic to static is an explicit conversion, with the extent
    as its precondition.
  - `submdspan` keeps the static extent of every axis it retains, on any axis. So the restriction to leading axes in
    C++QED's developer guide (§10, written for the library's own views; cppqed#65) is not needed with `mdspan`.
  - **The library makes no use of static extents, and the kernels are not expected to gain from them.** The length of
    a diagonal is the dimension minus its offset, and offsets are run-time keys, so an operator is dynamic also on a
    state whose dimensions are all static; and a short axis 0 is unrolled already, through a switch per diagonal.
    What a static extent saves is 8 bytes of a view (16 instead of 24 for a strided view of rank 1); no measurement
    says whether that matters. Don't add static-aware kernels unasked.

## Testing conventions

- Catch2 v3. Every behavioral change or new feature gets a test.
- **Dense oracle:** `densify()` probes an operator with unit vectors to build a dense
  matrix. Algebraic identities are checked against it, for example:
  - `(A*B)*C == A*(B*C)`
  - `(A%B)† == A†%B†`
  - distributivity
- **Truncation:** operators are truncated, so `[a, a†] == 1` is *false*. Compare against
  the dense truncated oracle, never against untruncated textbook identities.
- **Tags:**
  - `[contract]` marks acceptance tests for documented findings. Never weaken one to make
    it pass.
  - `[!mayfail]` is temporary scaffolding only. Before declaring a fix done, run once with
    tags ignored and remove the `[!mayfail]` whose fix landed.
- **Findings ledger (closed):** bugs found by tests before issues moved to GitHub carry
  F-numbers. The prefix avoids GitHub auto-linking `#N` to unrelated issues. All are resolved:
  - F1 composition extents; F1b colliding offset pairs must accumulate; F2 JSON
    serialization of MultiDiagonal; F3 dangling `dataView` after `load()`; F4 missing
    conjugation of the diagonal in `hermitianConjugateSelf`; F5 quadrupled diagonal in
    `twoTimesRealPartOfSelf`; F6 NaN from `relativeDeviation(0,0)`; F7 JSON complex read
    path; F8 missing serialization include; F9 rank-1 constructor ambiguity; F10 narrowing
    at the Eigen::Map boundary; F11 sign-compare in `checkBounds`.
  - Do not extend the F-series. A new finding gets a GitHub issue; cite its number in the
    test name and the commit message (`#N` in this repo, `WignerQuantumOptics/cppqed-multidiagonal#N`
    from elsewhere).

## Benchmarks

- `benchmarkMultiDiagonal` compares MultiDiagonal against Eigen sparse and Eigen dense.
  - Benchmarks: `apply1`, `compose1`, `construct1`, `applyJC_{qbitfast,modefast}`,
    `composeJC`, `constructJC` (also checked against a dense matrix up to N = 256), `picture1`
    (library: update, then `operator()`; hand-written fused loops labelled `handwritten_*` and
    `csr_pernnz`; Eigen's product after a per-nonzero update; the "sandwich"), and `slices3`
    (a term on axis 0 or 2 of an n³ state, slice by slice in memory order, against term CSR
    through strided Maps, plus the picture updated and applied there).
  - Every configuration cross-validates against Eigen **before** timing and exits 1 on a
    mismatch.
- `kernels.cc` holds the application-loop experiments (cases A–F: rank 1, Jaynes–Cummings,
  an operator on one axis of a rank-4 state, the same applied slice by slice, a short
  axis 0, and the crossover of the two loop shapes, which sets `operator()`'s choice). It
  times the library as `operator()` chooses and with each shape forced. Case G, the
  placement scan of #25 (psi at every 16-byte offset of a page relative to dpsidt, both
  shapes), takes minutes and runs only when named, or in `--smoke`. So does case H, the
  distance between psi and dpsidt in one buffer, on huge pages and on 4 KB pages (it
  calls `madvise` under `__linux__` and reads `AnonHugePages` from `/proc`), and case I, the
  crossover of the two shapes for contiguous slices over 15 placements, in states of
  2¹²…2²⁰ amplitudes on 4 KB pages (median and worst per configuration to stderr). It is built
  twice: `cppqed-multidiagonal-kernels` and `cppqed-multidiagonal-kernels-cxlr`
  (`-fcx-limited-range`; Clang 18 also needs `-Wno-overriding-option`). It validates
  before timing too.
- Output is CSV on stdout. `plot.py` draws the main suite's figures from a session directory
  (`plot.py SESSION[/LABEL][:PAGES] OUTDIR`, medians over the processes; it takes the layout from
  `reduce.py`), or from `benchmarkMultiDiagonal`'s CSV (`benchmark,impl,N,d,time_per_op_ns`); keep
  the columns in sync. It needs matplotlib; CI renders the figures of two sessions as an artifact.
- Use `doNotOptimize` to prevent elision.
- `--smoke` (both executables) shrinks the sizes. It is a CI correctness check only, and
  its timings are meaningless. CI runs all three binaries with it.
- Measure with `benchmarks/run.sh` (#37), not by hand: it builds the executables, runs them in
  separate processes with the builds interleaved, pinned (`--core`), on huge and on 4 KB pages, and
  keeps every process's CSV with `machine.txt`, `builds.txt` and a per-process `log` (duration,
  steal time). Its header is the reference. It never overwrites a result directory.
- A change of the library is measured against the revision before it with
  `benchmarks/against.sh [options of run.sh] OUTDIR BUILDDIR REVISION`: it checks REVISION out as a git worktree
  beside BUILDDIR (a Release build of the checkout), builds it with BUILDDIR's compiler, flags and packages, and
  runs both in one session of `run.sh`. CI runs it in `--smoke` against `HEAD`.
- Tables come from `benchmarks/reduce.py`, not from hand transcription (#37): `report SESSION` writes
  every value as the median over the processes (kept as `REPORT.md` in the session's directory;
  regenerate it when the script changes), `ratios NAME=SESSION[:PAGES] …` puts sessions side by side,
  `builds SESSION BASE NEW` gives one build's times over another's (kept as `AGAINST.md` by `against.sh`).
  Read the library's figures there against those of the implementations that don't go through the library
  (Eigen, the hand-written loops): where the benchmark programs didn't change, they show what the session resolves.
  A session quoted on the page goes into `benchmarks/results/` with its `REPORT.md`.
- The tables of `performance.md` stand between `<!-- table NAME -->` and `<!-- end table -->` and are
  generated by `benchmarks/tables.py` (one function per table: session, values, format). Never edit
  such a table by hand: change its function, or add one and its markers, then `tables.py --write`.
  `tables.py --check` runs in CI. Figures in the running text are still transcribed: when a table's
  values change, grep the page, README.md and this file for the old ones.
- **`benchmarks/performance.md` is the record of results and diagnosis**, and a page of the
  Doxygen site (linked from the README and from `operator()`). When numbers or the
  diagnosis change, update it rather than this file. In brief (2026-11-04):
  - A second machine since 2026-11-23 (performance.md "A second machine"): a virtual machine on an
    AMD EPYC (Zen 2) host. Same picture in cache (up to 4.0× over Eigen) and out of cache, except
    that slices with a stride of a multiple of 4 KB (n = 16, 32, 64 on a strided axis) are slower
    than the term CSR there, or at parity (#39; cause not established). Name it as on the page,
    without where it is hosted.
  - The reference machine is a quiet i7-7700 desktop (Kaby Lake; GCC 16, Eigen 5.0.1;
    turbo and SMT off, pinned to a core without device interrupts). Every figure is a median
    over five separate processes. Speed-ups over Eigen depend on the processor, so give them
    per machine; the earlier laptop figures are in the page's history.
  - Instruction set (2026-11-05, performance.md "Instruction set"): all figures are for
    `-march=native` (AVX2 + FMA on bench). On the x86-64 baseline (no `-march`) the library is
    typically 1.4–1.7× slower, Eigen 1.25–1.3×, so the in-cache advantage over Eigen drops from
    2.6–3.4× to 1.5–2.0×. `x86-64-v3` equals `native` on bench. C++QED builds for `x86-64-v3` by
    default (cppqed#93); `jc_qjmc` gains 1.12–1.38× per derivative call from it over the baseline.
  - Default `std::complex` multiplication (Annex G NaN checks, `__muldc3`) used to halve the
    library's speed. Since #23 the kernel multiplies with `textbookProduct`, so the default
    build is as fast as `-fcx-limited-range`. That flag makes Eigen 10–17% faster (term CSR
    on slices 1.1–1.4×). Composition and construction don't care.
  - Application has two loop shapes, both compile-time loop nests with axis 0 innermost from
    addresses computed once, and both public so that tests and `kernels.cc` can force each:
    - `applyByDiagonals` (since 2026-11-01, #1): one diagonal at a time. This fixed the
      per-element addressing, which had made the loop 3.4–4.5× slower than Eigen at rank 2
      and 18× slower at rank 4. An axis 0 of up to four elements (qubit first, as in
      `jc_qjmc`) is unrolled at compile time, so the loop over axis 1 is innermost (#23,
      `kernels.cc` case E).
    - `applyByRows` (since 2026-11-04, #1, #25): the diagonals with entries in a row are
      listed along the outer axes and summed along axis 0 before one store, up to six per
      store (eight spill registers). The rows at either end of axis 0 are summed one by
      one, a fixed cost per row of axis 0.
    - `applyToSlice` takes `applyByDiagonals` for an axis 0 of up to four, and for views
      contiguous along axis 0 that are small (≤ 128 amplitudes), or fit in the last-level
      cache (≤ 2¹⁸) with an axis 0 shorter than 32, or (since 2026-11-07, #27) are slices of
      ≤ 512 amplitudes of a state (its `stateSize` argument) of ≥ 2¹⁸ amplitudes;
      `applyByRows` otherwise. `operator()` is `applyToSlice` with the view's own size, for which the
      last clause never holds. The bounds are the measured crossovers (cases F and I, the
      latter as medians over 15 placements within a page); re-measure before changing them.
      Out of cache the row shape on contiguous slices of a few hundred amplitudes depends on
      the placement within a page by up to 2.6× (prefetch coverage); one diagonal at a time
      doesn't. A test (`#27`) checks the choice bitwise: onto a nonzero dpsidt the shapes round
      differently.
  - In cache the library is 2.7–3.6× faster than Eigen at rank 1 and with the mode first
    (1.8–2.0× at dimension 16), 1.5–2.2× with the qubit first (session of 2026-11-23, 134ddcf,
    as all ratios of the page's summary and assessment; the sections between keep the figures
    of their own, earlier sessions). In cache, ratios to Eigen move
    by up to 20% between builds, because Eigen's own speed depends on the code layout; the
    library's speed-up over its earlier versions doesn't.
  - Keep everything the application loops read local or by value (the diagonal pointer is
    passed and returned, bounds and strides are copied). Clang doesn't vectorize through
    captured references once it stops inlining the lambda.
  - `applyByDiagonals` stores once per diagonal and element. That makes its speed depend on
    where `psi` lies relative to `dpsidt` within a page (4K aliasing, #25): typically 6%, up
    to 1.2×, and occasionally 2× for a whole process. `applyByRows` stores once per element
    and varies by at most 1.10×. Compare as medians over processes. Code layout matters too:
    the same per-diagonal loop measured 0.78 and 0.89 ns per nonzero in two binaries.
  - Out of cache, on transparent huge pages (`always` on bench, `madvise` on the laptop), the
    *distance* between `psi` and `dpsidt` matters (`kernels.cc` case H, 2026-11-04): when they
    nearly coincide modulo 1 MiB (`dpsidt` from 16 bytes short to 64 beyond), one diagonal at a
    time is up to 3.4× slower and the row shape up to 1.7×; on 4 KB pages nothing changes.
    Two arrays of a multiple of 1 MiB allocated back to back lie exactly there (2²⁴ + 16 for
    16 MiB). This, not the slice length, made case F's power-of-two slices slow. The mechanism
    (which structure conflicts) is not established. Measure out of cache with `--no-thp`
    (both executables: `prctl(PR_SET_THP_DISABLE)`), where the distance doesn't matter, or
    control the distance. Re-measured that way on 2026-11-04: 76 of 289 configurations had
    moved by more than 8% on huge pages, almost all of them the library's or the hand-written
    loops' (Eigen's in four, by 1.09–1.32×); scattered access
    (the old `SliceIterator` order) is instead 1.1–1.3× faster on huge pages (TLB).
  - Out of cache, on 4 KB pages: 1.8–2.0× faster than Eigen, with the qubit first 0.85–1.05×
    (still one diagonal at a time; 0.85× at N = 2²⁰; at c346b8a the session of 2026-11-04 gave
    2.0–2.3 and 0.9–1.1, difference not examined, #38). On huge pages these were 1.4–2.5× and
    0.6–0.8×. Once both are bandwidth bound, a format gains at most about 20%; single-threaded
    on the reference machine Eigen isn't.
  - In C++QED's slice-by-slice setting, the honest competitor is a CSR matrix of the term's
    own space on the same slices. On 4 KB pages MultiDiagonal is 2.3–2.5× faster on contiguous
    slices (n = 30 and 32) and 1.6–1.8× on strided ones on the reference machine; 1.4–1.9×
    against term CSR with `-fcx-limited-range` (session of 2026-11-23). Strides that are a
    multiple of 4 KB cost both methods there, and on Zen 2 the library more (#39). The earlier parity at n = 32 contiguous was the slow
    distance. C++QED's `SliceIterator` used to produce the slices last
    dummy axis fastest, which cost every method 1.1–2.3× more; it takes them in memory order
    since 2026-11-04 (cppqed#90).
  - Composition wins up to 7× at rank 1 (0.9–1.8× for Jaynes–Cummings), but it happens at
    setup time, not in the time-stepping loop.
  - Interaction picture (2026-11-05): C++QED's hot loop updates `(coefficients, frequencies)`
    and applies; it never transforms the state around a static product, so don't present that
    "sandwich" as the reference. Slice by slice (`slices3`) the update costs almost nothing:
    (update + apply) ÷ apply is 0.99–1.02 for the library, 0.98–1.10 for term CSR per nonzero;
    the format's advantage there is the application (term CSR 1.6–2.9× slower, except axis 2 at
    n = 16, 1.09). For an operator as large as the state (`picture1`) the update costs 1.5–3× an
    application with one exp per diagonal; one exp per nonzero is 5–11× slower still. An earlier
    "0.95–1.01×" compared two hand-written loops and is withdrawn.

## Open items (roughly in priority order)

Recommended next (2026-11-07): the performance work is done and released as v0.4.2; v0.5.0 adds
the packaging and API items for the paper (below), v0.6.0 (2026-11-10) the operator spelling `*` and `%`
(#30). What remains of the performance work is the qubit-first loop shape (#1, worth at most about 1.1×). Settled: #27 (the 1 MiB window
of #26, and the placement-dependent row shape, handled by the new rule), the benchmark defects of #5, the slow distance on huge pages (#26: jemalloc, linked by
C++QED when installed; `StorageType` unchanged), the out-of-cache re-measurement (`--no-thp`), the
power-of-two investigation (case H), cppqed#90 and the placement regression check (case G). Outside performance: the
`std::mdspan` question is decided (#14, below); the construction API (#15) with the README usage
example, CMake packaging (#9, #16), the Catch2 pin (#11), the Clang 23 warning (#24) and reading JSON
back (#18) are done (2026-11-07).

1. Application performance (#1; see `benchmarks/performance.md`, next steps): A short
   axis 0 of a state larger than cache (qubit first) is still applied one diagonal at a time, at
   0.85–1.05× of Eigen on 4 KB pages. The slow distance on huge pages is settled (#26): jemalloc
   avoids it, and `StorageType` stays a plain `std::vector`; don't add an allocator unasked. (The hoisted loop,
   the multiplication in real arithmetic, the short axis 0, the row shape for long operands and
   strided views, the placement scan, the power-of-two investigation and the out-of-cache
   re-measurement are done.)
2. `std::mdspan`: #14 (2026-11-07) had the paper describe the library's own views, with `std::mdspan` as a prospect.
   **András reversed that on 2026-12-30** (the three decisions at the top of this file), after the draft (#19) had
   shown what the migration costs: the views are `mdspan`s, the tests and benchmarks are ported, and everything
   passes (GCC 13 and 14, Clang 18, Debug and Release, ASan+UBSan, both ways of consuming the library).
   C++QED's epic (cppqed#20, #75–#78) follows from it. Open before the merge:
   - C++QED's side (cppqed#76–#78): `SliceIterator`, `Broadcaster`, `StateVector`, `DensityOperator` and the
     subsystems use `.extents`, `.strides`, `.offset`, `.dataView` and `operator()`. Nothing there is ported, so
     its pin must stay on `main`.
   - The size of the state for slices (#27): `applyToSlice(psi,dpsidt,stateSize)` is the draft's answer. C++QED's
     Hamiltonians are called as `(t,psi,dpsidt)`, so its `Broadcaster` would have to know that it holds a
     `MultiDiagonal`, or the rule would have to move. Undecided.
   - Debug bounds checks on views: gone (`v[i,j]` is unchecked). cppqed#76 planned a checking accessor policy, which
     can check the flat offset only. A checked subscript in Debug would be a free function calling `v.at(...)`, or
     every Debug build defines a hardening macro of the implementation. Undecided.
   - Names: `mds` for the namespace alias (cppqed#75 said `cppqed::mdspan`, which collides with the class template
     under two `using namespace`s), `extentsOf`/`stridesOf`, `MultiArrayContiguousView`, `view()` next to
     `constView()` and `mutableView()`, `applyToSlice`.
   - The standard-library branch of `Mdspan.h` is uncompiled. GCC 16.2 has what it needs, in C++26 mode only: on
     the Zen 2 virtual machine's toolchain `-std=c++26` defines `__cpp_lib_mdspan` as 202406L and
     `__cpp_lib_submdspan` as 202603L (András, 2026-12-19). Configure with `-DCMAKE_CXX_STANDARD=26`: the configure
     step says which mdspan the build gets, and a test asserts that the header took the same, so a suite that
     passes there has compiled that branch. Built there on 2026-12-19 at 5dbbc6a: the configure step reported the
     standard library's mdspan, and the whole suite compiled and linked. **Its run has not been seen:** the shell
     lacked the toolchain's library path, and no result came back after that. CI has no such compiler (GCC 14 and
     Clang 18, on libstdc++ 13 or 14); with Clang 18 here the C++26 build passes on the Kokkos branch.
     libstdc++ 16.2's `<mdspan>`, read against what the library and the tests use: the padded layouts that
     `submdspan` gives for a `layout_left` view convert implicitly to `layout_stride`; `at()` is there from C++26;
     `v[i,j]` asserts per axis under `_GLIBCXX_ASSERTIONS` only; and the slice with a stride is `extent_slice` or
     `range_slice`, not Kokkos 5.3's `strided_slice`, so don't use either through `mds::`.
   - Performance: measured on 2026-12-19 on the Zen 2 virtual machine, the reference machine being switched off
     (`benchmarks/results/2026-12-19-zen2-vm-mdspan`: the branch at 5dbbc6a against `main` at 6a89f4f with
     `against.sh`, GCC 16.2, 4 KB pages, five processes; every figure in its `AGAINST.md`, branch time over `main`
     time). The implementations that don't go through the library have a median of 1.000 there, nine in ten of them
     within 3% of it in the main suite and within 7% in `kernels`. Against that, the library's:
     - whole states are unchanged: `apply1` from N = 256, `applyJC_modefast`, cases A and B, the grid of case F
       (medians 0.99–1.01);
     - an axis 0 of 2, 3 or 4, which is unrolled, is 10%, 24% and 22% faster (case E, both builds of `kernels`), and
       `applyJC_qbitfast` 4–12% faster in cache;
     - contiguous slices are 4–26% faster: case D on axis 0, `slices3` on axis 0 (most at n = 16), case F one diagonal
       at a time up to n = 96; so are the smallest whole arrays (`apply1`: 26% at N = 16, 12% at 64);
     - strided slices are unchanged within what the session resolves (`slices3` on axis 2: 1.00–1.04, Eigen's term
       CSR there 1.00–1.03; case D on axis 2 in memory order: 0.96–1.03);
     - composition at rank 2 is a third faster (`composeJC` 0.62–0.66; rank 1 and construction unchanged);
     - two things are slower: `picture1`'s `multidiagonal_scalarfreq` by 4–12% from N = 64 on, whose time is mostly
       the benchmark program's own update loop (application alone, `multidiagonal_static`, is not slower), and
       `applyByDiagonals` on slices of 256 amplitudes of a state of 2²⁰, by 9% in both builds of `kernels`, with psi
       and dpsidt at the same distance modulo a page in the two revisions.
     No cause is established, for the gains or for the losses. One control is unstable there: term CSR in memory
     order on `D_n30_axis2`, 1.55 with a star, so don't read the branch's case D against term CSR from this session.
     A session on the laptop before it (three processes, resolving about 10%; not in the repository) pointed the
     same way. Name the machine with any of these figures; the reference machine hasn't measured the branch.
   - The paper's text still describes the library's own views: the subsection on arrays and views, the sentence
     that a view knows the size of the array it lies in (the two loop shapes), and the outlook's paragraph on
     `std::mdspan`. Its performance section needs sessions of the merged revision on both machines, and the
     reference machine is switched off.
   - A release: the API breaks, so 0.7.0, with C++QED's `FIND_PACKAGE_ARGS` to follow when it is ported.
   **Do not start another migration step (C++QED's side, GPUs) unasked.**
   GPUs: a prospect too (András, 2026-11-08, #29; the paper's outlook). It would need application over a
   batch of slices in one call (also the CPU's "blocked" gain) and device storage and kernels (Kokkos, or
   offloaded standard parallel algorithms, prepared by `std::mdspan` views). **Don't start it unasked.**
3. For the paper, outside the code: a DOI (Zenodo's GitHub integration, a repository setting, so
   András's action; the first DOI comes with the next release, cite the concept DOI), the venue, and
   the draft. `CITATION.cff` has András's ORCID (2026-11-07). The paper's listings and the table of Sec. 3
   are being respelled to `*` and `%` (#30, András, 2026-11-10). Cosmetic: #17 (finding
   test names, `[contract]` tags), #20 (the Doxygen theme).
   From the review of 2026-11-10, before the paper is submitted:
   - #36: a hand-written CSR baseline that multiplies with `textbookProduct`. A laptop probe had
     Eigen 1.2–1.7× slower than such a loop, and the library only 1.06–1.15× faster than it on
     strided slices (about 2× on contiguous ones and on whole states). Until it is measured on the
     reference machine, don't call a ratio to Eigen a comparison of formats.
   - #37: the raw results and the driver that produced them belong in the repository; today a quoted
     range can't be checked per size. The driver is there (`benchmarks/run.sh`), and the raw results of
     its sessions (`benchmarks/results/`, one directory per session; its README lists them), and the
     reduction script (`benchmarks/reduce.py`). The sessions of 2026-11-03 to 11-08 on the reference
     machine are in too (21 directories: renamed to the driver's layout, each with its one-off script and
     a README; they reproduce the page's figures). Not in: two early sessions without a script (noise1,
     eigen), and the laptop's. `plot.py` reads the directories, and `tables.py` generates every table
     of the page from them (checked in CI). All four items of #37 are done.
   - #38: three figures quoted under other conditions than stated (slice order and the 1.8× for
     adjacent slices: huge pages; out of cache starts at N = 65536 for Jaynes–Cummings).
   - #33: names in the global namespace (`dcomp`, `sqr`, `operator""i`, `FWD`, …): decide before
     publication, it breaks the API.
   - #32: JSON text is bit-exact only when parsed with `number_precision::precise`. #34, #35: small.
4. Boost.Serialization (#16, done): the library uses only its headers (`MultiArray`'s `save`/`load`)
   and doesn't link the compiled library; whoever writes archives does (C++QED, and this test
   suite). CI's consumer job builds without it. HDF5 is a separate, later C++QED question.

## Style

- camelCase.
  - Acronyms: capitalize the first letter only (`Ode`, `Tdp`). This is cosmetic, so don't
    mass-rename.
  - `FWD(x)` for perfect forwarding; `dcomp` for complex double.
- Doxygen with `///` comments. Document concepts and invariants, not the obvious.
- Public signatures must not depend on the build configuration. For example, silence
  unused parameters with `(... , (void)i);` in the `#else` branch rather than
  `#ifdef`-guarding declarator-ids.
- In docs and comments, use **physics language**: "quanta moved", "the phase belongs to
  the diagonal", "a polynomial spectrum loses one degree". Avoid algebra vocabulary such
  as "homomorphism" or "character".
- Document limitations honestly. Do not oversell performance.
- Facts that must stay correct in any prose:
  - Displacement and squeezing operators are **not** multidiagonal in the Fock basis;
    their generators are.
  - v2's `Tridiagonal` held three bands {−d, 0, +d} at a single scale.
- Every file starts with a BSL-1.0 copyright line, following the existing headers.

## Versioning and releases

- SemVer, with annotated tags that carry detailed messages.
- The package version file is `SameMinorVersion` while the major version is 0 (#9): an installed
  0.y.z satisfies only requests for 0.y. A minor release therefore means bumping consumers' requests,
  such as C++QED's `FIND_PACKAGE_ARGS`, together with their pins. `tests/consumer` checks the rule.
- Zenodo is not connected yet. A DOI per GitHub release (via Zenodo's GitHub integration)
  is a possible later step, e.g. before the paper submission.
- Versioning is Claude's call (András, 2026-10-26): version numbers (0.x: a breaking change
  bumps the minor version), when to release, the version in `CMakeLists.txt`,
  `CITATION.cff` and the `Doxyfile` (`PROJECT_NUMBER`), the annotated tag, the GitHub release notes, and the release milestones.
  Deleting or moving a pushed tag still needs András's OK.

## Working rules (Wigner Research Centre institutional policy)

- **git, gh, glab:** Claude runs them with András's existing logins and remotes: fetch, pull,
  push, issues, labels, milestones, Project items, and CI runs. Ask first before:
  - force-push or rebases of pushed history
  - adding new remotes
  - changing repository or organization settings
  - deleting issues, tags, or other GitHub objects
- **Other network commands** (downloads, configure steps that download) and **package
  installs:** only on explicit request.
- **Out-of-tree files and credentials:** commands that delete or move files outside this
  repo, or that create, change, or reveal keys or tokens (e.g. `gh auth refresh`): show the
  command, explain it, and let András run it.

  Building, testing, and editing inside the repo are fine.
- **Destructive local operations:** ask for confirmation first. This covers `rm -r`,
  `git reset --hard`, and `git clean`.
- **No telemetry. No external APIs or services** unless explicitly requested.
- **Secrets:** never hardcode them.
- **System safety:** never disable antivirus, firewalls, updates, or the VPN, and never
  change network configuration.
