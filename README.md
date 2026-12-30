# cppqed-multidiagonal

[![CI](https://github.com/WignerQuantumOptics/cppqed-multidiagonal/actions/workflows/ci.yml/badge.svg)](https://github.com/WignerQuantumOptics/cppqed-multidiagonal/actions/workflows/ci.yml)
[![Documentation](https://img.shields.io/badge/docs-github.io-blue)](https://wignerquantumoptics.github.io/cppqed-multidiagonal/)
[![License](https://img.shields.io/badge/license-BSL--1.0-green)](LICENSE.txt)

A header-only C++ library implementing sparse multidiagonal operator algebra for quantum systems of arbitrary arity, extracted from the [C++QED](https://github.com/WignerQuantumOptics/cppqed) framework.

## What is a multidiagonal operator?

A multidiagonal operator over a Hilbert space of dimension $N$ is a sparse matrix storing an arbitrary set of diagonals at arbitrary offsets. In the context of quantum optics and cavity QED, Hamiltonians and jump operators naturally take this form. For example, the harmonic oscillator ladder operators $a$, $a^\dagger$ are single off-diagonals; number operators $a^\dagger a$ are main diagonals, and so is the Kerr term $(a^\dagger)^2 a^2 = a^\dagger a\,(a^\dagger a - 1)$; two-photon terms like $a^2$ sit two diagonals off the main one.

For a composite system of $R$ subsystems, `MultiDiagonal<RANK>` stores an operator of the form

$$A = \sum_{\mathbf{o} \in \mathbb{K}} \sum_{\mathbf{n}} \alpha^{\mathbf{o}}_{\mathbf{n}} \left|\mathbf{n}\right\rangle\left\langle \mathbf{n}+\mathbf{o}\right|$$

with $\mathbb{K} \subset \mathbb{Z}^R$ an **arbitrary** set of *signed* offset vectors, one entry per subsystem axis, and $\mathbf{n}$ running over the multi-indices for which both $\mathbf{n}$ and $\mathbf{n}+\mathbf{o}$ lie in the truncated Hilbert space. A positive entry thus means an upper diagonal on that axis. The coefficients need not factorize over the subsystems; direct products, built with `operator%`, are the special case where they do.

## The signed-offset representation

Each diagonal is keyed by a signed offset per axis — positive = upper, negative = lower, zero = main diagonal. The offset counts the quanta a diagonal moves along each axis, and the algebra reduces to arithmetic on these counts:

- **composition**: $\text{offset}_{AB} = \text{offset}_A + \text{offset}_B$ per axis, for arbitrary rank
- **Hermitian conjugation**: negation of all offsets (plus conjugation of the stored values)
- **direct product**: concatenation of the offset arrays, reflecting the tensor product structure exactly

The diagonal at signed offset $o$ (per axis, dimension $D$) has extent $D-|o|$, and entry $k$ holds the matrix element $A_{k+o^-,\,k+o^+}$ with $o^\pm=\max(\pm o,0)$. This min(row,col)-anchored storage is symmetric under transposition, which is what makes conjugation a pure key negation. Application to a state vector costs $O(N \cdot d)$ for $d$ diagonals; composition runs over the $d_A \cdot d_B$ diagonal pairs, each in one pass over the window where the two diagonals overlap.

## Why not `Tridiagonal`?

The predecessor class `Tridiagonal<RANK>` in C++QED v2 stored exactly three diagonals per axis — at positions $-K$, $0$, $+K$ for a single shared offset $K$ — and was **not closed under composition**: the product of two tridiagonal operators is in general pentadiagonal, and with different offsets is not tridiagonal at all. `MultiDiagonal` lifts all these restrictions — any number of diagonals at independent arbitrary offsets, and the operator algebra is closed under composition (`operator*`), direct product (`operator%`), addition, and Hermitian conjugation.

The truncated algebra is represented *exactly*, including its physical deviations from the untruncated one: e.g. $[a,a^\dagger]$ at cutoff $D$ is $\mathrm{diag}(1,\ldots,1,1-D)$, not $\mathbb{1}$ — as it must be for any finite-dimensional representation.

## Usage

Operators are built from single diagonals with `multidiagonal::diagonal(offset, values)`, and combined with `+`, `*` (composition $AB$, the offsets add up) and `%` (direct product $A\otimes B$, the left operand's axes first). `*` and `%` share the multiplicative precedence, group from the left, and bind more tightly than `+`; `%` is not the element-wise product it is in Armadillo. A Jaynes–Cummings coupling between a qubit and a mode with cutoff 5, applied to the state $|0\rangle|1\rangle$:

```cpp
#include <multidiagonal/MultiDiagonal.h>

#include <cmath>

using namespace cppqedutils;                     // dcomp, MultiArray
namespace md = quantumoperator::multidiagonal;

int main()
{
  const size_t N=5;                              // cutoff of the mode
  std::vector<dcomp> ladder(N-1);
  for (size_t k=0; k<N-1; ++k) ladder[k]=std::sqrt(k+1.);

  auto a {md::diagonal(+1,std::move(ladder))};   // ⟨n|a|n+1⟩ = √(n+1): the diagonal at offset +1
  auto sm{md::diagonal(+1,{1.})};                // σ⁻ = |0⟩⟨1|

  auto n {hermitianConjugateOf(a) * a};                                  // composition: the offsets add up to 0
  auto jc{hermitianConjugateOf(sm) % a + sm % hermitianConjugateOf(a)};  // direct product: qubit on axis 0, mode on axis 1

  MultiArray<dcomp,2> psi{{2,N},multiarray::zeroInit<dcomp>}, dpsi{{2,N},multiarray::zeroInit<dcomp>};
  psi[0,1]=1.;                                   // |0⟩|1⟩
  jc(0.,psi,dpsi);                               // accumulates jc|0⟩|1⟩ = |1⟩|0⟩ into dpsi
}
```

Application accumulates into its last argument and applies no factor $1/i$ (C++QED stores $H/i$). A diagonal whose coefficients don't factorize over the axes goes into the operator's `diagonals` map directly. CI compiles and runs this example against the installed library: it is the first part of [`tests/consumer/consumer.cc`](tests/consumer/consumer.cc).

### Arrays and views

`MultiArray<T,RANK>` owns its elements, stored first index fastest, and is move-only. Views are `mdspan`s (`std::mdspan`, or the Kokkos reference implementation where the standard library lacks it; both are reached as `mds::`):

- `MultiArrayView<T,RANK>` is `mds::mdspan<T, mds::dextents<size_t,RANK>, mds::layout_stride>`, the parameter type of application. An owning array converts to it, and so does any strided `mdspan` of the same rank.
- `ma.view()` is the contiguous (`layout_left`) view of an owning array, and `mds::submdspan` takes slices.
- An `mdspan` can carry the dimension of an axis in its type, e.g. `mds::extents<size_t,2,mds::dynamic_extent>` for a qubit on axis 0. Such views are taken wherever views of their rank are, and slices keep the static extents of the axes they retain. The library does not use them: application runs the same loops.

An operator on one subsystem thus applies to the slices of a larger state, as C++QED does it. With the objects of the example above, the mode's $a$ on the slice of `psi` at qubit index 0:

```cpp
a(0., mds::submdspan(psi.view(),0,mds::full_extent), mds::submdspan(dpsi.view(),0,mds::full_extent));
```

A view doesn't know the array it is a slice of. `applyToSlice` takes the size of the whole state as an argument, and chooses the loop accordingly.

## Features

- **Arbitrary rank**: `MultiDiagonal<RANK>` for any compile-time arity $M$, including composition at arbitrary rank
- **Closed algebra**: composition, direct product, addition, scalar multiplication, Hermitian conjugation — with exact signed-offset arithmetic
- **Application**: accumulates $A\psi$ into a state vector, which may be a strided slice of a larger array. Loop nests generated at compile time with Boost.Hana run in memory order, axis 0 innermost, from addresses computed once. Small views, a short axis 0 such as a qubit (which is unrolled), and slices of up to 512 amplitudes of a state larger than cache (`applyToSlice`, which is told the size of the state) are applied one diagonal at a time; otherwise the diagonals contributing to a row are summed before one store. It applies no factor $1/i$: C++QED's convention is to store $A = H/i$.
- **Standard views**: states are passed as `mdspan`s, and slices are taken with `submdspan`; only the owning array is the library's own
- **Move-only semantics**: no accidental copies of large diagonal arrays; deep copies are explicit (`copy`)
- **Deterministic results**: diagonals are stored in an ordered map keyed by signed offsets, so accumulation order in composition is well-defined and reproducible across platforms
- **JSON serialization**: written and read back via Boost.JSON `tag_invoke`, useful for testing and debugging
- **No time dependence**: operators carry no frequencies. Interaction-picture time dependence ($\alpha_{m,n} e^{\delta_{m,n} t}$) belongs to the consumer; in C++QED the trajectory owns the interaction picture
- **Property-tested**: the algebraic identities — associativity, $(AB)^\dagger = B^\dagger A^\dagger$, distributivity, the mixed-product law $(A{\otimes}B)(C{\otimes}D) = (AC){\otimes}(BD)$ — are verified against dense-matrix oracles in CI

## Performance

On the reference machine (Intel Core i7-7700, GCC 16, Eigen 5.0.1), with the operator in cache, applying a `MultiDiagonal` is:
- 2.7–3.6× faster than Eigen's sparse matrices for operators on one axis and on several axes (1.8–2.0× for the smallest, of dimension 16);
- 1.5–2.2× faster with a qubit on axis 0.

Out of cache, where the operator is as large as the state, it is 1.8–2.0× faster than Eigen, and 0.85–1.05× as fast with a qubit on axis 0. These figures are on 4 KB pages; on transparent huge pages see the last point below. Once both sides are limited by memory bandwidth, no format gains much over a sparse matrix.

These figures are for the default build of both, compiled for AVX2 (`-march=native`). On the x86-64 baseline (no `-march`), the library is typically 1.4–1.7× slower, and its advantage over Eigen in cache shrinks to 1.5–2.0×. In cache they move by up to 20% between builds, because Eigen's own speed depends on the layout of the code around it. They also depend on the processor: on a 2022 laptop core they were 1.5–2.4× and 1.0–1.6× in cache, and on a Zen 2 core they are 2.9–4.0× and 1.5–1.7×. `-fcx-limited-range` makes Eigen 10–17% faster and leaves the library unchanged, since its kernel multiplies in real arithmetic.

The application loop was rewritten in three steps ([#1](https://github.com/WignerQuantumOptics/cppqed-multidiagonal/issues/1), [#23](https://github.com/WignerQuantumOptics/cppqed-multidiagonal/issues/23), [#25](https://github.com/WignerQuantumOptics/cppqed-multidiagonal/issues/25)). Before it, the Jaynes–Cummings coupling was 3.4–4.5× slower than Eigen. Since the last step, large operands and strided slices are applied with the diagonals of a row summed before one store, so the state is swept once rather than once per diagonal, and where input and output lie relative to each other within a page matters by at most about 10% rather than by up to 20% (and occasionally 2× for a whole process). What remains:
- a qubit on axis 0 of a state larger than cache is still applied one diagonal at a time;
- out of cache, on transparent huge pages, input and output lying nearly a multiple of 1 MiB apart, as arrays of a power-of-two size allocated back to back do, make application up to about 3× slower one diagonal at a time and up to 1.7× by rows. jemalloc, which starts large allocations at varying offsets within a page, avoids that; C++QED links it when installed ([#26](https://github.com/WignerQuantumOptics/cppqed-multidiagonal/issues/26)).

Measurements, causes and outlook, including the interaction picture: [Performance of MultiDiagonal](benchmarks/performance.md).

## Requirements

- C++23 compiler (GCC ≥ 13, Clang ≥ 17)
- [Boost](https://www.boost.org/) ≥ 1.80: the headers (Hana, and Serialization for `MultiArray`'s save and load) and the compiled Boost.JSON. Writing or reading Boost.Serialization archives needs the compiled Boost.Serialization, which the library doesn't link; the tests do
- [Eigen3](https://eigen.tuxfamily.org/) ≥ 3.4
- `mdspan` with `submdspan`: the standard library's where it has both (`std::submdspan` is C++26), and otherwise the [Kokkos reference implementation](https://github.com/kokkos/mdspan) ≥ 5.3 (header-only, Apache-2.0 WITH LLVM-exception). The CMake build uses an installed one when found, and otherwise fetches it at a pinned commit. No compiler the library is tested with has `std::submdspan` yet, so the reference implementation is what is tested
- CMake ≥ 3.24 (for the build/test/install machinery; as a header-only library it can also be consumed by simply adding `include/` and the `mdspan` headers to the include path and writing `#include <multidiagonal/MultiDiagonal.h>`)

## Building and testing

The library itself is header-only — nothing to build. Configuring and building compiles the test suite and the benchmarks:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
```

(Debug enables the checks of the time-stepping loop, which the test suite exercises: element access of an owning array against the bounds, and the dimensions of a state against those of the operator applied to it. Element access through a view, `v[i,j]`, is `mdspan`'s own and unchecked; `v.at(i,j)` checks in every build. The algebra — addition and composition — checks the dimensions of its operands in every build. CI runs the Debug×Release matrix on GCC and Clang.)

Options:
- `BUILD_TESTING=OFF` skips the tests, `MULTIDIAGONAL_BUILD_BENCHMARKS=OFF` the benchmarks, and `MULTIDIAGONAL_BENCHMARK_NATIVE=OFF` compiles the benchmarks without `-march=native`. Tests and benchmarks are built only when the library is the top-level project.
- `MULTIDIAGONAL_INSTALL` generates the install rules: on by default in a top-level build, off when the library is a subproject.
- The tests use an installed Catch2 3 when found, and otherwise fetch Catch2 at a pinned commit; likewise the library and the Kokkos `mdspan`. Without network, pass `-DFETCHCONTENT_FULLY_DISCONNECTED=ON` with `-DFETCHCONTENT_SOURCE_DIR_CATCH2=<copy of the Catch2 source tree>` and `-DFETCHCONTENT_SOURCE_DIR_MDSPAN=<copy of the mdspan source tree>`.

## Integration into a CMake project

### Via FetchContent (as C++QED does)

```cmake
include(FetchContent)
FetchContent_Declare(cppqed-multidiagonal
  GIT_REPOSITORY    https://github.com/WignerQuantumOptics/cppqed-multidiagonal.git
  GIT_TAG           <full commit SHA of a release>
  FIND_PACKAGE_ARGS 0.6)   # an installed 0.6.x is used when found
FetchContent_MakeAvailable(cppqed-multidiagonal)
target_link_libraries(MyTarget PUBLIC cppqed::multidiagonal)
```

A copy of the source tree in your project works too, via `add_subdirectory`.

### Via `find_package` (after installation)

```bash
cmake --install build
```

```cmake
find_package(cppqed-multidiagonal 0.6 REQUIRED)
target_link_libraries(MyTarget PUBLIC cppqed::multidiagonal)
```

While the major version is 0, a new minor version may change the API, so a request for 0.6 accepts 0.6.x but not 0.5 or 0.7. The library sets C++23 for its consumers, and needs Boost ≥ 1.80, Eigen ≥ 3.4 (Eigen 5 included) and the Kokkos `mdspan` ≥ 5.3. A fetched `mdspan` is installed along with the library.

Either way, the headers are included with their directory prefix, e.g. `#include <multidiagonal/MultiDiagonal.h>`.

## Repository structure
```
include/multidiagonal/
  Traits.h — FWD, Boost.Hana/JSON setup, passByValue_v, ReferenceMF
  Mdspan.h — where mdspan comes from: the standard library or the Kokkos reference implementation, as mds::
  MultiArray.h — owning rank-N array; its views are mdspans
  MultiArrayComplex.h — dcomp specializations, directProduct, Eigen interop
  MultiDiagonal.h — multidiagonal operator algebra (incl. identity and composition)
tests/
  testMultiArray.cc, testMultiArrayComplex.cc, testMultiDiagonal.cc
  consumer/ — downstream project used by CI (find_package and FetchContent); starts with the usage example
benchmarks/
  benchmarkMultiDiagonal.cc, plot.py — comparison with Eigen sparse and dense
  kernels.cc — application loop experiments (built with and without -fcx-limited-range)
  performance.md — measurements, causes and outlook
cmake/
  cppqed-multidiagonalConfig.cmake.in
Doxyfile, doxygen-math.sed — API docs; this README is their main page
```

## License

Distributed under the [Boost Software License, Version 1.0](LICENSE.txt).

## Authors

András Vukics — extracted from C++QED, originally developed 2006–2026.