# Session 2026-12-19-zen2-vm-mdspan

Generated from the raw results in this directory by `benchmarks/reduce.py report`; not to be edited.

- A value is the median over the processes of its configuration.
- The main suite's values are times per application, those of `kernels` nanoseconds per nonzero.
- The second table of a section gives each implementation's time over that of the library: above 1 the library is faster.
- A star marks a value whose processes span more than 10% of their median.

## machine.txt

```
host:     zen2-vm
kernel:   Linux 5.15.0-204-generic
pinning:  core 10
rounds:   5
suites:   main kernels kernels-cxlr
pages:    4k
smoke:    no

Architecture:                            x86_64
CPU(s):                                  16
Model name:                              AMD EPYC-Rome Processor
Thread(s) per core:                      1
Core(s) per socket:                      1
Socket(s):                               16
Hypervisor vendor:                       KVM
Virtualization type:                     full
L1d cache:                               512 KiB (16 instances)
L2 cache:                                8 MiB (16 instances)
L3 cache:                                256 MiB (16 instances)

── state at the start
time (UTC):                2026-12-19T20:53:24Z
load average:              0.91 0.21 0.20
SMT:                       notsupported
turbo off (intel_pstate):  not available
governor of cpu10:          not available
transparent huge pages:    always [madvise] never
steal ticks of cpu10:      39

── state at the end
time (UTC):                2026-12-19T21:38:50Z
load average:              1.00 1.00 1.00
SMT:                       notsupported
turbo off (intel_pstate):  not available
governor of cpu10:          not available
transparent huge pages:    always [madvise] never
steal ticks of cpu10:      346
failed processes:          0
```

## builds.txt

```
[main]
build directory:  /home/ubuntu/build-release-main
source:           /home/ubuntu/build-release-main-src
revision:         6a89f4f417b86c3d155d4aa87e6fcbda3a445f53
build type:       Release
compiler:         /home/ubuntu/opt/toolchain/bin/g++: g++ (GCC) 16.2.0
CMAKE_CXX_FLAGS:  
-march=native:    ON
Eigen:            5.0.1 (/home/ubuntu/opt/toolchain/share/eigen3/cmake)

[mdspan]
build directory:  /home/ubuntu/build-release
source:           /home/ubuntu/cppqed-multidiagonal
revision:         5dbbc6a5768cf1b03d227cd8f40db7c342c394ca
build type:       Release
compiler:         /home/ubuntu/opt/toolchain/bin/g++: g++ (GCC) 16.2.0
CMAKE_CXX_FLAGS:  
-march=native:    ON
Eigen:            5.0.1 (/home/ubuntu/opt/toolchain/share/eigen3/cmake)
```

## How well the processes agree

| build | suite | pages | processes | values | deviation from the median: half of the figures below | 90% below | largest | values spanning more than 10% | rounds |
|---|---|---|---|---|---|---|---|---|---|
| main | main | 4k | 5 | 257 | 0.2% | 2.9% | 54.0% | 27 | 0.994–1.014 |
| main | kernels | 4k | 5 | 230 | 0.6% | 6.0% | 50.6% | 51 | 0.997–1.025 |
| main | kernels-cxlr | 4k | 5 | 230 | 0.5% | 5.3% | 27.5% | 39 | 0.996–1.023 |
| mdspan | main | 4k | 5 | 257 | 0.1% | 2.7% | 19.0% | 21 | 0.994–1.011 |
| mdspan | kernels | 4k | 5 | 230 | 0.6% | 6.0% | 35.4% | 57 | 0.996–1.028 |
| mdspan | kernels-cxlr | 4k | 5 | 230 | 0.5% | 6.0% | 39.2% | 46 | 0.998–1.025 |

A figure is one process's result for one value, and its deviation is taken from the median over the processes. The last column is the range, over the rounds, of the geometric mean of the figures relative to their medians: a drift of the machine during the session shows there.

## main: `main`, 4 KB pages (5 processes)

### `apply1`

| time per application | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `multidiagonal` | 89.8 ns | 180 ns | 631 ns | 2.22 µs | 8.62 µs | 34.8 µs | 138 µs | 1.17 ms* | 4.88 ms* |
| `eigen_sparse` | 126 ns | 530 ns | 2.14 µs | 8.55 µs | 34.5 µs | 140 µs | 565 µs | 2.73 ms | 10.8 ms |
| `eigen_dense` | 79.1 ns | 937 ns | 22.2 µs | 610 µs* | 12.7 ms* |  |  |  |  |

| time ÷ that of `multidiagonal` | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `eigen_sparse` | 1.41 | 2.94 | 3.38 | 3.85 | 4.00 | 4.02 | 4.08 | 2.33* | 2.22* |
| `eigen_dense` | 0.88 | 5.20 | 35.2 | 275* | 1469* |  |  |  |  |


### `compose1`

| time per application | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `multidiagonal` | 538 ns | 1.09 µs | 3.83 µs | 13.2 µs | 51.8 µs | 205 µs | 902 µs | 6.10 ms* | 38.2 ms* |
| `eigen_sparse` | 3.60 µs | 14.0 µs | 55.6 µs | 221 µs | 880 µs | 3.52 ms | 14.3 ms | 71.6 ms | 342 ms |
| `eigen_dense` | 1.74 µs | 84.5 µs | 5.28 ms | 339 ms |  |  |  |  |  |

| time ÷ that of `multidiagonal` | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `eigen_sparse` | 6.69 | 12.8 | 14.5 | 16.8 | 17.0 | 17.2 | 15.8 | 11.7* | 8.94* |
| `eigen_dense` | 3.23 | 77.6 | 1377 | 25778 |  |  |  |  |  |


### `construct1`

| time per application | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `multidiagonal` | 1.71 µs | 7.13 µs | 32.2 µs | 132 µs | 527 µs | 2.11 ms | 8.43 ms | 34.7 ms | 153 ms |
| `eigen_sparse` | 3.59 µs | 14.5 µs | 61.0 µs | 248 µs | 992 µs | 3.96 ms | 16.5 ms | 114 ms | 444 ms |

| time ÷ that of `multidiagonal` | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `eigen_sparse` | 2.10 | 2.03 | 1.90 | 1.89 | 1.88 | 1.88 | 1.96 | 3.29 | 2.90 |


### `applyJC_qbitfast`

| time per application | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `multidiagonal` | 166 ns | 522 ns | 2.10 µs | 8.64 µs* | 35.2 µs | 143 µs | 669 µs* | 5.03 ms* | 22.2 ms* |
| `eigen_sparse` | 221 ns | 889 ns | 3.58 µs | 14.3 µs | 58.6 µs | 233 µs | 999 µs | 4.52 ms | 18.3 ms |

| time ÷ that of `multidiagonal` | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `eigen_sparse` | 1.33 | 1.70 | 1.70 | 1.65* | 1.66 | 1.63 | 1.49* | 0.90* | 0.82* |


### `applyJC_modefast`

| time per application | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `multidiagonal` | 136 ns | 284 ns | 1.23 µs | 3.79 µs | 15.8 µs | 58.1 µs* | 267 µs* | 2.46 ms* | 10.1 ms* |
| `eigen_sparse` | 217 ns | 895 ns | 3.61 µs | 14.3 µs | 58.0 µs | 235 µs | 998 µs | 4.52 ms | 17.8 ms |

| time ÷ that of `multidiagonal` | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `eigen_sparse` | 1.59 | 3.15 | 2.92 | 3.78 | 3.68 | 4.04* | 3.74* | 1.84* | 1.76* |


### `composeJC`

| time per application | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `multidiagonal` | 5.49 µs | 17.8 µs | 66.6 µs | 261 µs | 1.05 ms | 4.18 ms | 17.9 ms | 73.3 ms | 312 ms |
| `eigen_sparse` | 10.2 µs | 42.1 µs | 169 µs | 682 µs | 2.72 ms | 11.3 ms | 46.6 ms | 269 ms | 1.09 s |

| time ÷ that of `multidiagonal` | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `eigen_sparse` | 1.86 | 2.37 | 2.54 | 2.61 | 2.60 | 2.71 | 2.60 | 3.67 | 3.50 |


### `constructJC`

| time per application | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `multidiagonal` | 4.12 µs | 9.22 µs | 28.1 µs | 104 µs | 414 µs | 1.66 ms | 8.26 ms* | 64.7 ms* | 282 ms |
| `eigen_sparse` | 3.95 µs | 13.7 µs | 53.9 µs | 211 µs | 842 µs | 3.38 ms | 15.1 ms* | 113 ms* | 491 ms |

| time ÷ that of `multidiagonal` | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `eigen_sparse` | 0.96 | 1.49 | 1.92 | 2.03 | 2.03 | 2.04 | 1.83* | 1.75* | 1.74 |


### `picture1`

| time per application | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `multidiagonal_static` | 89.8 ns | 182 ns | 636 ns | 2.44 µs | 9.18 µs | 35.5 µs | 162 µs | 1.13 ms* | 4.72 ms* |
| `multidiagonal_scalarfreq` | 306 ns | 647 ns | 2.22 µs | 7.99 µs | 31.0 µs | 122 µs | 555 µs | 3.39 ms* | 13.7 ms* |
| `multidiagonal_tabfreq` | 1.85 µs | 7.35 µs | 29.5 µs | 113 µs | 412 µs | 1.66 ms | 6.48 ms | 26.2 ms | 105 ms |
| `handwritten_scalarfreq` | 281 ns | 791 ns | 2.91 µs | 11.1 µs | 44.0 µs | 175 µs | 728 µs | 3.31 ms | 13.7 ms |
| `handwritten_tabfreq` | 1.79 µs | 7.40 µs | 29.9 µs | 114 µs | 430 µs | 1.70 ms | 6.68 ms | 26.7 ms | 107 ms |
| `eigen_sparse_pernnz` | 1.75 µs | 7.49 µs | 30.3 µs | 116 µs | 430 µs | 1.71 ms | 6.70 ms | 27.2 ms | 109 ms |
| `csr_pernnz` | 1.78 µs | 7.57 µs | 30.7 µs | 118 µs | 433 µs | 1.72 ms | 6.67 ms | 26.8 ms | 107 ms |
| `eigen_sparse_sandwich` | 220 ns | 794 ns | 3.19 µs | 12.7 µs | 52.5 µs | 209 µs | 886 µs | 4.56 ms | 19.6 ms |


### `slices3_axis0`

| time per application | 16 | 30 | 32 | 64 | 100 |
|---|---|---|---|---|---|
| `multidiagonal` | 23.1 µs | 106 µs | 125 µs | 802 µs | 3.51 ms |
| `eigen_sparse_term` | 34.4 µs | 239 µs | 289 µs | 2.32 ms | 8.93 ms |
| `multidiagonal_picture_linear` | 23.4 µs | 107 µs | 127 µs | 812 µs | 3.51 ms |
| `multidiagonal_picture_quadratic` | 23.7 µs | 108 µs | 128 µs | 813 µs | 3.48 ms |
| `eigen_sparse_term_picture_pernnz` | 36.2 µs | 243 µs | 294 µs | 2.33 ms | 8.96 ms |

| time ÷ that of `multidiagonal` | 16 | 30 | 32 | 64 | 100 |
|---|---|---|---|---|---|
| `eigen_sparse_term` | 1.49 | 2.26 | 2.31 | 2.89 | 2.55 |
| `multidiagonal_picture_linear` | 1.01 | 1.01 | 1.02 | 1.01 | 1.00 |
| `multidiagonal_picture_quadratic` | 1.03 | 1.02 | 1.03 | 1.01 | 0.99 |
| `eigen_sparse_term_picture_pernnz` | 1.57 | 2.30 | 2.35 | 2.90 | 2.55 |


### `slices3_axis2`

| time per application | 16 | 30 | 32 | 64 | 100 |
|---|---|---|---|---|---|
| `multidiagonal` | 71.0 µs | 169 µs | 492 µs | 3.92 ms* | 5.46 ms |
| `eigen_sparse_term` | 51.3 µs | 278 µs* | 421 µs | 4.08 ms | 12.1 ms |
| `multidiagonal_picture_linear` | 71.7 µs | 159 µs | 492 µs | 3.91 ms* | 5.42 ms |
| `multidiagonal_picture_quadratic` | 71.6 µs | 159 µs | 492 µs | 3.91 ms* | 5.45 ms |
| `eigen_sparse_term_picture_pernnz` | 54.6 µs | 254 µs* | 438 µs | 4.09 ms | 12.1 ms |

| time ÷ that of `multidiagonal` | 16 | 30 | 32 | 64 | 100 |
|---|---|---|---|---|---|
| `eigen_sparse_term` | 0.72 | 1.65* | 0.85 | 1.04* | 2.22 |
| `multidiagonal_picture_linear` | 1.01 | 0.94 | 1.00 | 1.00* | 0.99 |
| `multidiagonal_picture_quadratic` | 1.01 | 0.94 | 1.00 | 1.00* | 1.00 |
| `eigen_sparse_term_picture_pernnz` | 0.77 | 1.51* | 0.89 | 1.04* | 2.21 |


## main: `kernels`, 4 KB pages (5 processes)

### case `A_rank1`

| ns per nonzero | 256 | 4096 | 262144 |
|---|---|---|---|
| `library` | 0.485 | 0.433 | 0.859* |
| `library_byDiagonals` | 0.547 | 0.635 | 1.57* |
| `library_byRows` | 0.483 | 0.435* | 0.917* |
| `hoisted` | 0.540 | 0.636* | 1.61* |
| `rowBlocked` | 0.547 | 0.745 | 1.78* |
| `eigen_sparse` | 1.72 | 1.72 | 2.08 |

| time ÷ that of `library` | 256 | 4096 | 262144 |
|---|---|---|---|
| `library_byDiagonals` | 1.13 | 1.47 | 1.83* |
| `library_byRows` | 1.00 | 1.00* | 1.07* |
| `hoisted` | 1.11 | 1.47* | 1.87* |
| `rowBlocked` | 1.13 | 1.72 | 2.07* |
| `eigen_sparse` | 3.55 | 3.97 | 2.42* |


### case `B_JC_modefast`

| ns per nonzero | 512 | 8192 | 524288 |
|---|---|---|---|
| `library` | 0.542 | 0.431 | 1.10* |
| `library_byDiagonals` | 0.626 | 0.799 | 1.87* |
| `library_byRows` | 0.539 | 0.461 | 1.10* |
| `hoisted` | 0.618 | 0.810 | 1.88* |
| `eigen_sparse` | 1.90 | 1.90 | 2.15 |

| time ÷ that of `library` | 512 | 8192 | 524288 |
|---|---|---|---|
| `library_byDiagonals` | 1.15 | 1.85 | 1.70* |
| `library_byRows` | 0.99 | 1.07 | 1.00* |
| `hoisted` | 1.14 | 1.88 | 1.71* |
| `eigen_sparse` | 3.51 | 4.41 | 1.95* |


### cases `C_…`

| ns per nonzero | `C_axis0` | `C_axis2` |
|---|---|---|
| `diagonalwise` | 1.73* | 1.82* |
| `blocked` | 2.78 | 1.20* |
| `library_materialized` | 1.56* | 1.40* |
| `library_materialized_byDiagonals` | 2.10* | 2.33* |
| `library_materialized_byRows` | 1.57* | 1.42* |
| `eigen_sparse_kron` | 2.09 | 2.14* |


### cases `D_…`

| ns per nonzero | `D_n32_axis0` | `D_n32_axis2` | `D_n30_axis0` | `D_n30_axis2` |
|---|---|---|---|---|
| `library_sliceIteratorOrder` | 1.68 | 9.64* | 1.25 | 3.70 |
| `diagonalwise_sliceIteratorOrder` | 1.58 | 42.3 | 1.13 | 3.30 |
| `rowwise_sliceIteratorOrder` | 2.60 | 17.9* | 2.06 | 4.46 |
| `termCSR_sliceIteratorOrder` | 2.65 | 18.2* | 2.17 | 4.64 |
| `library_memoryOrder` | 0.883 | 3.16 | 0.796 | 1.49 |
| `diagonalwise_memoryOrder` | 0.766 | 44.4* | 0.711 | 1.87* |
| `rowwise_memoryOrder` | 1.76 | 2.41* | 1.76 | 2.13 |
| `termCSR_memoryOrder` | 1.85 | 2.59 | 1.87 | 2.21 |
| `library_byDiagonals_memoryOrder` | 0.834 | 38.7 | 0.768 | 1.91 |
| `library_byRows_memoryOrder` | 1.19 | 3.14 | 1.17 | 1.50 |
| `eigen_sparse_kron` | 2.10 | 2.05 | 2.05 | 2.11 |

| time ÷ that of `library_memoryOrder` | `D_n32_axis0` | `D_n32_axis2` | `D_n30_axis0` | `D_n30_axis2` |
|---|---|---|---|---|
| `library_sliceIteratorOrder` | 1.90 | 3.05* | 1.57 | 2.48 |
| `diagonalwise_sliceIteratorOrder` | 1.79 | 13.4 | 1.42 | 2.21 |
| `rowwise_sliceIteratorOrder` | 2.94 | 5.66* | 2.59 | 2.99 |
| `termCSR_sliceIteratorOrder` | 3.00 | 5.76* | 2.73 | 3.11 |
| `diagonalwise_memoryOrder` | 0.87 | 14.1* | 0.89 | 1.26* |
| `rowwise_memoryOrder` | 1.99 | 0.76* | 2.21 | 1.43 |
| `termCSR_memoryOrder` | 2.10 | 0.82 | 2.35 | 1.48 |
| `library_byDiagonals_memoryOrder` | 0.94 | 12.2 | 0.96 | 1.28 |
| `library_byRows_memoryOrder` | 1.35 | 0.99 | 1.47 | 1.01 |
| `eigen_sparse_kron` | 2.38 | 0.65 | 2.58 | 1.42 |


### cases `E_…`

| ns per nonzero | `E_axis0_1` | `E_axis0_2` | `E_axis0_3` | `E_axis0_4` | `E_axis0_5` | `E_axis0_6` | `E_axis0_8` | `E_axis0_16` | `E_axis0_32` |
|---|---|---|---|---|---|---|---|---|---|
| `library` | 0.657 | 1.01 | 1.29 | 1.29 | 1.19 | 1.35 | 1.13 | 0.774 | 0.853 |
| `library_byDiagonals` | 0.653 | 1.00 | 1.29 | 1.28 | 1.20 | 1.36 | 1.11 | 0.776 | 0.676 |
| `library_byRows` | 12.4 | 6.03 | 5.47 | 3.98 | 3.24 | 2.66 | 2.07 | 1.22 | 0.865 |
| `hoisted` | 5.26 | 3.80 | 2.33 | 1.99 | 1.41 | 1.34 | 1.07 | 0.758 | 0.704 |
| `eigen_sparse` | 2.15 | 1.72 | 1.65 | 1.62 | 1.60 | 1.60 | 1.59 | 1.61 | 1.59 |

| time ÷ that of `library` | `E_axis0_1` | `E_axis0_2` | `E_axis0_3` | `E_axis0_4` | `E_axis0_5` | `E_axis0_6` | `E_axis0_8` | `E_axis0_16` | `E_axis0_32` |
|---|---|---|---|---|---|---|---|---|---|
| `library_byDiagonals` | 0.99 | 0.99 | 1.00 | 0.99 | 1.01 | 1.01 | 0.98 | 1.00 | 0.79 |
| `library_byRows` | 18.9 | 5.97 | 4.24 | 3.09 | 2.72 | 1.97 | 1.83 | 1.58 | 1.01 |
| `hoisted` | 8.01 | 3.76 | 1.81 | 1.54 | 1.18 | 0.99 | 0.95 | 0.98 | 0.83 |
| `eigen_sparse` | 3.27 | 1.70 | 1.28 | 1.26 | 1.34 | 1.19 | 1.41 | 2.08 | 1.86 |


### case `F_slices_2048`

| ns per nonzero | 8 | 16 | 24 | 32 | 48 | 64 | 96 | 128 | 256 |
|---|---|---|---|---|---|---|---|---|---|
| `library_byDiagonals` | 1.65 | 0.990 | 0.778 | 0.704* | 0.596 | 0.587 | 0.519 | 0.545 | 0.570 |
| `library_byRows` | 2.73 | 1.46 | 1.10 | 0.916 | 0.746 | 0.660 | 0.577 | 0.541 | 0.488 |


### case `F_slices_1048576`

| ns per nonzero | 8 | 16 | 24 | 32 | 48 | 64 | 96 | 128 | 256 |
|---|---|---|---|---|---|---|---|---|---|
| `library_byDiagonals` | 1.68 | 1.03 | 0.846 | 0.789* | 0.665 | 0.720 | 0.740 | 0.734* | 0.718 |
| `library_byRows` | 2.76 | 1.50* | 1.14 | 1.15 | 1.16* | 1.05* | 0.972 | 0.905* | 0.742 |


### case `F_grid_8192`

| ns per nonzero | 5 | 8 | 12 | 16 | 24 | 32 | 48 | 64 | 128 | 256 |
|---|---|---|---|---|---|---|---|---|---|---|
| `library_byDiagonals` | 1.20 | 1.11 | 0.866 | 0.788 | 0.689 | 0.678* | 0.624 | 0.616 | 0.596 | 0.624 |
| `library_byRows` | 3.22 | 2.05 | 1.48 | 1.21 | 0.978 | 0.888 | 0.732 | 0.665 | 0.574 | 0.553 |


### case `F_grid_65536`

| ns per nonzero | 5 | 8 | 12 | 16 | 24 | 32 | 48 | 64 | 128 | 256 |
|---|---|---|---|---|---|---|---|---|---|---|
| `library_byDiagonals` | 1.27 | 1.18 | 0.976 | 0.917 | 0.839 | 0.852 | 0.788 | 0.826 | 0.834 | 0.952 |
| `library_byRows` | 3.22 | 2.06 | 1.49 | 1.24 | 1.05 | 1.00 | 0.832 | 0.783 | 0.721* | 0.621 |


### case `F_grid_1048576`

| ns per nonzero | 5 | 8 | 12 | 16 | 24 | 32 | 48 | 64 | 128 | 256 |
|---|---|---|---|---|---|---|---|---|---|---|
| `library_byDiagonals` | 2.39* | 2.19* | 2.04* | 2.05* | 1.99* | 1.99* | 1.97* | 1.97* | 2.01* | 2.09 |
| `library_byRows` | 3.28 | 2.20 | 1.58 | 1.35 | 1.56* | 1.66* | 1.57* | 1.42* | 1.27* | 1.13* |


## main: `kernels-cxlr`, 4 KB pages (5 processes)

### case `A_rank1`

| ns per nonzero | 256 | 4096 | 262144 |
|---|---|---|---|
| `library` | 0.486 | 0.425 | 0.862 |
| `library_byDiagonals` | 0.549 | 0.631 | 1.50* |
| `library_byRows` | 0.484 | 0.425 | 0.897 |
| `hoisted` | 0.541 | 0.631 | 1.53* |
| `rowBlocked` | 0.547 | 0.736 | 1.67* |
| `eigen_sparse` | 1.51 | 1.51 | 1.92* |

| time ÷ that of `library` | 256 | 4096 | 262144 |
|---|---|---|---|
| `library_byDiagonals` | 1.13 | 1.48 | 1.74* |
| `library_byRows` | 1.00 | 1.00 | 1.04 |
| `hoisted` | 1.11 | 1.48 | 1.77* |
| `rowBlocked` | 1.13 | 1.73 | 1.94* |
| `eigen_sparse` | 3.11 | 3.55 | 2.23* |


### case `B_JC_modefast`

| ns per nonzero | 512 | 8192 | 524288 |
|---|---|---|---|
| `library` | 0.544 | 0.426 | 1.10* |
| `library_byDiagonals` | 0.627 | 0.804 | 1.86 |
| `library_byRows` | 0.545 | 0.430 | 1.10* |
| `hoisted` | 0.620 | 0.803 | 1.86 |
| `eigen_sparse` | 1.62 | 1.63 | 1.99 |

| time ÷ that of `library` | 512 | 8192 | 524288 |
|---|---|---|---|
| `library_byDiagonals` | 1.15 | 1.89 | 1.69* |
| `library_byRows` | 1.00 | 1.01 | 1.00* |
| `hoisted` | 1.14 | 1.88 | 1.69* |
| `eigen_sparse` | 2.98 | 3.83 | 1.81* |


### cases `C_…`

| ns per nonzero | `C_axis0` | `C_axis2` |
|---|---|---|
| `diagonalwise` | 1.72 | 1.83 |
| `blocked` | 2.76 | 1.16 |
| `library_materialized` | 1.68* | 1.39 |
| `library_materialized_byDiagonals` | 2.10* | 2.21 |
| `library_materialized_byRows` | 1.68* | 1.34 |
| `eigen_sparse_kron` | 1.96 | 1.94 |


### cases `D_…`

| ns per nonzero | `D_n32_axis0` | `D_n32_axis2` | `D_n30_axis0` | `D_n30_axis2` |
|---|---|---|---|---|
| `library_sliceIteratorOrder` | 1.67 | 8.63* | 1.23 | 3.67 |
| `diagonalwise_sliceIteratorOrder` | 1.57 | 41.8* | 1.11 | 3.30 |
| `rowwise_sliceIteratorOrder` | 2.70* | 15.7* | 2.08 | 4.35 |
| `termCSR_sliceIteratorOrder` | 2.47* | 15.2* | 1.85 | 4.13 |
| `library_memoryOrder` | 0.883 | 3.14 | 0.791 | 1.48 |
| `diagonalwise_memoryOrder` | 0.767 | 44.0* | 0.700 | 1.85* |
| `rowwise_memoryOrder` | 1.79 | 2.29 | 1.80 | 2.07* |
| `termCSR_memoryOrder` | 1.55 | 2.29 | 1.56 | 2.01* |
| `library_byDiagonals_memoryOrder` | 0.821 | 38.1* | 0.761 | 1.92 |
| `library_byRows_memoryOrder` | 1.11 | 3.09 | 1.12 | 1.42 |
| `eigen_sparse_kron` | 1.96 | 1.93 | 1.86* | 1.91 |

| time ÷ that of `library_memoryOrder` | `D_n32_axis0` | `D_n32_axis2` | `D_n30_axis0` | `D_n30_axis2` |
|---|---|---|---|---|
| `library_sliceIteratorOrder` | 1.89 | 2.75* | 1.55 | 2.48 |
| `diagonalwise_sliceIteratorOrder` | 1.78 | 13.3* | 1.40 | 2.23 |
| `rowwise_sliceIteratorOrder` | 3.06* | 5.00* | 2.63 | 2.94 |
| `termCSR_sliceIteratorOrder` | 2.80* | 4.84* | 2.34 | 2.79 |
| `diagonalwise_memoryOrder` | 0.87 | 14.0* | 0.88 | 1.25* |
| `rowwise_memoryOrder` | 2.03 | 0.73 | 2.28 | 1.40* |
| `termCSR_memoryOrder` | 1.76 | 0.73 | 1.97 | 1.36* |
| `library_byDiagonals_memoryOrder` | 0.93 | 12.1* | 0.96 | 1.30 |
| `library_byRows_memoryOrder` | 1.26 | 0.98 | 1.42 | 0.96 |
| `eigen_sparse_kron` | 2.22 | 0.61 | 2.35* | 1.29 |


### cases `E_…`

| ns per nonzero | `E_axis0_1` | `E_axis0_2` | `E_axis0_3` | `E_axis0_4` | `E_axis0_5` | `E_axis0_6` | `E_axis0_8` | `E_axis0_16` | `E_axis0_32` |
|---|---|---|---|---|---|---|---|---|---|
| `library` | 0.653 | 1.01 | 1.30 | 1.29 | 1.19 | 1.35 | 1.13 | 0.777 | 0.854 |
| `library_byDiagonals` | 0.648 | 1.00 | 1.29 | 1.29 | 1.20 | 1.36 | 1.10 | 0.767 | 0.669 |
| `library_byRows` | 12.5 | 6.02 | 5.46 | 3.91 | 3.20 | 2.60 | 2.02 | 1.22 | 0.858 |
| `hoisted` | 5.25 | 3.80 | 2.32 | 1.99 | 1.41 | 1.34 | 1.07 | 0.762 | 0.669 |
| `eigen_sparse` | 1.88 | 1.40 | 1.34 | 1.32 | 1.31 | 1.30 | 1.28 | 1.31 | 1.29 |

| time ÷ that of `library` | `E_axis0_1` | `E_axis0_2` | `E_axis0_3` | `E_axis0_4` | `E_axis0_5` | `E_axis0_6` | `E_axis0_8` | `E_axis0_16` | `E_axis0_32` |
|---|---|---|---|---|---|---|---|---|---|
| `library_byDiagonals` | 0.99 | 0.99 | 0.99 | 1.00 | 1.01 | 1.01 | 0.97 | 0.99 | 0.78 |
| `library_byRows` | 19.1 | 5.96 | 4.20 | 3.03 | 2.69 | 1.93 | 1.79 | 1.57 | 1.00 |
| `hoisted` | 8.04 | 3.76 | 1.78 | 1.54 | 1.18 | 0.99 | 0.95 | 0.98 | 0.78 |
| `eigen_sparse` | 2.88 | 1.39 | 1.03 | 1.02 | 1.10 | 0.96 | 1.13 | 1.69 | 1.51 |


### case `F_slices_2048`

| ns per nonzero | 8 | 16 | 24 | 32 | 48 | 64 | 96 | 128 | 256 |
|---|---|---|---|---|---|---|---|---|---|
| `library_byDiagonals` | 1.66 | 0.991 | 0.782 | 0.791* | 0.598 | 0.613 | 0.520 | 0.545 | 0.570 |
| `library_byRows` | 2.70 | 1.47 | 1.10 | 0.918 | 0.747 | 0.660 | 0.578 | 0.541 | 0.488 |


### case `F_slices_1048576`

| ns per nonzero | 8 | 16 | 24 | 32 | 48 | 64 | 96 | 128 | 256 |
|---|---|---|---|---|---|---|---|---|---|
| `library_byDiagonals` | 1.68 | 1.02 | 0.826* | 0.848 | 0.666 | 0.748 | 0.748 | 0.772 | 0.717 |
| `library_byRows` | 2.74 | 1.50 | 1.15 | 1.15 | 1.10* | 1.03 | 0.991* | 0.946 | 0.740 |


### case `F_grid_8192`

| ns per nonzero | 5 | 8 | 12 | 16 | 24 | 32 | 48 | 64 | 128 | 256 |
|---|---|---|---|---|---|---|---|---|---|---|
| `library_byDiagonals` | 1.20 | 1.10 | 0.860 | 0.776 | 0.682 | 0.671 | 0.612 | 0.614 | 0.592 | 0.617 |
| `library_byRows` | 3.20 | 2.02 | 1.46 | 1.20 | 0.964 | 0.860 | 0.724 | 0.661 | 0.572 | 0.550 |


### case `F_grid_65536`

| ns per nonzero | 5 | 8 | 12 | 16 | 24 | 32 | 48 | 64 | 128 | 256 |
|---|---|---|---|---|---|---|---|---|---|---|
| `library_byDiagonals` | 1.26 | 1.16 | 0.955 | 0.904 | 0.817 | 0.842 | 0.789 | 0.830 | 0.832 | 0.959 |
| `library_byRows` | 3.22 | 2.03 | 1.48 | 1.23 | 1.04 | 0.993 | 0.827 | 0.767* | 0.693* | 0.624 |


### case `F_grid_1048576`

| ns per nonzero | 5 | 8 | 12 | 16 | 24 | 32 | 48 | 64 | 128 | 256 |
|---|---|---|---|---|---|---|---|---|---|---|
| `library_byDiagonals` | 2.32* | 2.18* | 2.04* | 2.09* | 1.99* | 2.01* | 1.95* | 1.96* | 2.01* | 2.04* |
| `library_byRows` | 3.28 | 2.18 | 1.59 | 1.35 | 1.57 | 1.65 | 1.57 | 1.42 | 1.27* | 1.14* |


## mdspan: `main`, 4 KB pages (5 processes)

### `apply1`

| time per application | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `multidiagonal` | 66.1 ns | 158 ns | 637 ns | 2.23 µs | 8.64 µs | 35.2 µs | 139 µs | 1.15 ms* | 4.83 ms* |
| `eigen_sparse` | 125 ns | 526 ns | 2.12 µs | 8.47 µs | 34.2 µs | 138 µs | 557 µs | 2.58 ms* | 10.7 ms |
| `eigen_dense` | 79.3 ns | 961 ns | 22.2 µs | 590 µs* | 12.3 ms* |  |  |  |  |

| time ÷ that of `multidiagonal` | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `eigen_sparse` | 1.89 | 3.33 | 3.33 | 3.81 | 3.96 | 3.93 | 4.02 | 2.24* | 2.22* |
| `eigen_dense` | 1.20 | 6.09 | 34.9 | 265* | 1430* |  |  |  |  |


### `compose1`

| time per application | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `multidiagonal` | 518 ns | 1.07 µs | 3.79 µs | 13.1 µs | 51.9 µs | 205 µs | 895 µs | 6.07 ms* | 38.8 ms |
| `eigen_sparse` | 3.62 µs | 14.0 µs | 55.6 µs | 220 µs | 881 µs | 3.52 ms | 14.3 ms | 71.4 ms | 341 ms |
| `eigen_dense` | 1.73 µs | 84.9 µs | 5.19 ms | 335 ms |  |  |  |  |  |

| time ÷ that of `multidiagonal` | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `eigen_sparse` | 6.99 | 13.1 | 14.7 | 16.8 | 17.0 | 17.2 | 16.0 | 11.8* | 8.78 |
| `eigen_dense` | 3.35 | 79.4 | 1369 | 25475 |  |  |  |  |  |


### `construct1`

| time per application | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `multidiagonal` | 1.71 µs | 7.13 µs | 32.1 µs | 131 µs | 527 µs | 2.11 ms | 8.43 ms | 34.7 ms | 153 ms |
| `eigen_sparse` | 3.58 µs | 14.4 µs | 60.9 µs | 248 µs | 992 µs | 3.96 ms | 16.4 ms | 114 ms | 442 ms |

| time ÷ that of `multidiagonal` | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `eigen_sparse` | 2.09 | 2.03 | 1.90 | 1.89 | 1.88 | 1.88 | 1.95 | 3.27 | 2.89 |


### `applyJC_qbitfast`

| time per application | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `multidiagonal` | 159 ns | 487 ns | 1.92 µs | 7.61 µs | 32.3 µs | 130 µs | 633 µs | 5.07 ms* | 22.6 ms* |
| `eigen_sparse` | 221 ns | 889 ns | 3.59 µs | 14.3 µs | 57.6 µs | 234 µs | 992 µs | 4.37 ms | 17.7 ms |

| time ÷ that of `multidiagonal` | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `eigen_sparse` | 1.39 | 1.83 | 1.87 | 1.87 | 1.79 | 1.79 | 1.57 | 0.86* | 0.78* |


### `applyJC_modefast`

| time per application | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `multidiagonal` | 139 ns | 287 ns | 1.23 µs | 3.80 µs | 15.7 µs | 58.3 µs | 268 µs* | 2.42 ms* | 10.3 ms* |
| `eigen_sparse` | 216 ns | 894 ns | 3.60 µs | 14.3 µs | 58.1 µs | 235 µs | 990 µs | 4.51 ms | 17.6 ms |

| time ÷ that of `multidiagonal` | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `eigen_sparse` | 1.56 | 3.12 | 2.93 | 3.77 | 3.69 | 4.03 | 3.69* | 1.87* | 1.71* |


### `composeJC`

| time per application | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `multidiagonal` | 3.40 µs | 11.8 µs | 43.8 µs | 171 µs | 679 µs | 2.71 ms | 11.9 ms | 48.4 ms | 203 ms |
| `eigen_sparse` | 10.2 µs | 42.1 µs | 170 µs | 679 µs | 2.72 ms | 11.2 ms | 46.4 ms | 267 ms | 1.09 s |

| time ÷ that of `multidiagonal` | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `eigen_sparse` | 3.01 | 3.56 | 3.88 | 3.98 | 4.00 | 4.12 | 3.91 | 5.52 | 5.37 |


### `constructJC`

| time per application | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `multidiagonal` | 3.93 µs | 9.26 µs | 28.0 µs | 104 µs | 414 µs | 1.66 ms | 8.25 ms | 64.4 ms | 281 ms |
| `eigen_sparse` | 3.96 µs | 13.7 µs | 54.2 µs | 212 µs | 841 µs | 3.39 ms | 15.0 ms | 112 ms | 483 ms |

| time ÷ that of `multidiagonal` | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `eigen_sparse` | 1.01 | 1.48 | 1.93 | 2.04 | 2.03 | 2.05 | 1.82 | 1.74 | 1.72 |


### `picture1`

| time per application | 16 | 64 | 256 | 1024 | 4096 | 16384 | 65536 | 262144 | 1048576 |
|---|---|---|---|---|---|---|---|---|---|
| `multidiagonal_static` | 66.9 ns | 160 ns | 626 ns | 2.26 µs | 8.81 µs | 34.9 µs | 141 µs | 1.17 ms* | 4.75 ms* |
| `multidiagonal_scalarfreq` | 299 ns | 673 ns | 2.45 µs | 8.90 µs | 34.6 µs | 136 µs | 580 µs | 3.52 ms* | 14.4 ms* |
| `multidiagonal_tabfreq` | 1.83 µs | 7.34 µs | 29.7 µs | 113 µs | 414 µs | 1.65 ms | 6.43 ms | 26.4 ms | 105 ms |
| `handwritten_scalarfreq` | 281 ns | 790 ns | 2.91 µs | 11.1 µs | 43.8 µs | 175 µs | 699 µs | 3.33 ms | 13.7 ms* |
| `handwritten_tabfreq` | 1.80 µs | 7.47 µs | 29.8 µs | 114 µs | 421 µs | 1.69 ms | 6.52 ms | 26.2 ms | 105 ms |
| `eigen_sparse_pernnz` | 1.76 µs | 7.51 µs* | 30.5 µs | 117 µs | 433 µs | 1.72 ms | 6.80 ms | 27.6 ms | 110 ms |
| `csr_pernnz` | 1.78 µs | 7.60 µs | 30.8 µs | 118 µs | 433 µs | 1.73 ms | 6.67 ms | 26.8 ms | 107 ms |
| `eigen_sparse_sandwich` | 221 ns | 793 ns | 3.20 µs | 12.6 µs | 51.5 µs | 209 µs | 880 µs | 4.57 ms | 19.6 ms |


### `slices3_axis0`

| time per application | 16 | 30 | 32 | 64 | 100 |
|---|---|---|---|---|---|
| `multidiagonal` | 17.1 µs | 86.8 µs | 104 µs | 714 µs | 3.26 ms |
| `eigen_sparse_term` | 34.5 µs | 239 µs | 289 µs | 2.32 ms | 8.92 ms |
| `multidiagonal_picture_linear` | 17.4 µs | 86.9 µs | 104 µs | 715 µs | 3.53 ms |
| `multidiagonal_picture_quadratic` | 17.6 µs | 87.2 µs | 105 µs | 715 µs | 3.53 ms |
| `eigen_sparse_term_picture_pernnz` | 36.2 µs | 243 µs | 294 µs | 2.33 ms | 8.96 ms |

| time ÷ that of `multidiagonal` | 16 | 30 | 32 | 64 | 100 |
|---|---|---|---|---|---|
| `eigen_sparse_term` | 2.02 | 2.75 | 2.78 | 3.25 | 2.74 |
| `multidiagonal_picture_linear` | 1.02 | 1.00 | 1.00 | 1.00 | 1.08 |
| `multidiagonal_picture_quadratic` | 1.03 | 1.00 | 1.01 | 1.00 | 1.08 |
| `eigen_sparse_term_picture_pernnz` | 2.12 | 2.80 | 2.82 | 3.26 | 2.75 |


### `slices3_axis2`

| time per application | 16 | 30 | 32 | 64 | 100 |
|---|---|---|---|---|---|
| `multidiagonal` | 71.4 µs | 169 µs | 514 µs | 4.06 ms* | 5.47 ms |
| `eigen_sparse_term` | 52.8 µs | 280 µs* | 435 µs | 4.16 ms | 12.1 ms |
| `multidiagonal_picture_linear` | 71.9 µs | 178 µs | 515 µs | 4.07 ms* | 5.52 ms |
| `multidiagonal_picture_quadratic` | 72.1 µs | 178 µs | 510 µs | 4.07 ms* | 5.50 ms |
| `eigen_sparse_term_picture_pernnz` | 53.1 µs | 280 µs | 436 µs | 4.16 ms | 11.9 ms |

| time ÷ that of `multidiagonal` | 16 | 30 | 32 | 64 | 100 |
|---|---|---|---|---|---|
| `eigen_sparse_term` | 0.74 | 1.65* | 0.85 | 1.03* | 2.21 |
| `multidiagonal_picture_linear` | 1.01 | 1.05 | 1.00 | 1.00* | 1.01 |
| `multidiagonal_picture_quadratic` | 1.01 | 1.05 | 0.99 | 1.00* | 1.01 |
| `eigen_sparse_term_picture_pernnz` | 0.74 | 1.65 | 0.85 | 1.03* | 2.17 |


## mdspan: `kernels`, 4 KB pages (5 processes)

### case `A_rank1`

| ns per nonzero | 256 | 4096 | 262144 |
|---|---|---|---|
| `library` | 0.488 | 0.430 | 0.864* |
| `library_byDiagonals` | 0.548 | 0.644 | 1.50* |
| `library_byRows` | 0.483 | 0.430 | 0.865* |
| `hoisted` | 0.541 | 0.644 | 1.50* |
| `rowBlocked` | 0.551 | 0.742 | 1.67* |
| `eigen_sparse` | 1.72 | 1.73 | 2.02 |

| time ÷ that of `library` | 256 | 4096 | 262144 |
|---|---|---|---|
| `library_byDiagonals` | 1.12 | 1.50 | 1.74* |
| `library_byRows` | 0.99 | 1.00 | 1.00* |
| `hoisted` | 1.11 | 1.50 | 1.74* |
| `rowBlocked` | 1.13 | 1.73 | 1.93* |
| `eigen_sparse` | 3.52 | 4.02 | 2.34* |


### case `B_JC_modefast`

| ns per nonzero | 512 | 8192 | 524288 |
|---|---|---|---|
| `library` | 0.542 | 0.426* | 1.16* |
| `library_byDiagonals` | 0.634 | 0.783 | 1.93 |
| `library_byRows` | 0.543 | 0.429* | 1.16* |
| `hoisted` | 0.623 | 0.798 | 1.93* |
| `eigen_sparse` | 1.91 | 1.90 | 2.18 |

| time ÷ that of `library` | 512 | 8192 | 524288 |
|---|---|---|---|
| `library_byDiagonals` | 1.17 | 1.84* | 1.66* |
| `library_byRows` | 1.00 | 1.01* | 1.00* |
| `hoisted` | 1.15 | 1.87* | 1.66* |
| `eigen_sparse` | 3.52 | 4.46* | 1.88* |


### cases `C_…`

| ns per nonzero | `C_axis0` | `C_axis2` |
|---|---|---|
| `diagonalwise` | 1.75* | 1.85 |
| `blocked` | 2.70 | 1.16 |
| `library_materialized` | 1.69* | 1.39* |
| `library_materialized_byDiagonals` | 2.10* | 2.15 |
| `library_materialized_byRows` | 1.71 | 1.39 |
| `eigen_sparse_kron` | 2.13 | 2.13 |


### cases `D_…`

| ns per nonzero | `D_n32_axis0` | `D_n32_axis2` | `D_n30_axis0` | `D_n30_axis2` |
|---|---|---|---|---|
| `library_sliceIteratorOrder` | 1.62* | 8.56* | 1.10 | 3.64* |
| `diagonalwise_sliceIteratorOrder` | 1.67* | 42.4* | 1.12 | 3.30 |
| `rowwise_sliceIteratorOrder` | 2.38* | 15.8* | 2.08 | 4.35 |
| `termCSR_sliceIteratorOrder` | 2.62* | 16.3* | 2.31 | 4.75 |
| `library_memoryOrder` | 0.710 | 3.13 | 0.714 | 1.45* |
| `diagonalwise_memoryOrder` | 0.743 | 44.5* | 0.704 | 1.87* |
| `rowwise_memoryOrder` | 1.78 | 2.30 | 1.79 | 2.06* |
| `termCSR_memoryOrder` | 2.01 | 2.73 | 2.02 | 3.42* |
| `library_byDiagonals_memoryOrder` | 0.723 | 39.0* | 0.705 | 1.97* |
| `library_byRows_memoryOrder` | 1.04 | 3.13 | 1.10 | 1.44 |
| `eigen_sparse_kron` | 2.12 | 2.11 | 2.09 | 2.09* |

| time ÷ that of `library_memoryOrder` | `D_n32_axis0` | `D_n32_axis2` | `D_n30_axis0` | `D_n30_axis2` |
|---|---|---|---|---|
| `library_sliceIteratorOrder` | 2.28* | 2.73* | 1.54 | 2.51* |
| `diagonalwise_sliceIteratorOrder` | 2.35* | 13.5* | 1.57 | 2.28* |
| `rowwise_sliceIteratorOrder` | 3.35* | 5.05* | 2.91 | 3.00* |
| `termCSR_sliceIteratorOrder` | 3.69* | 5.21* | 3.24 | 3.28* |
| `diagonalwise_memoryOrder` | 1.05 | 14.2* | 0.99 | 1.29* |
| `rowwise_memoryOrder` | 2.51 | 0.73 | 2.51 | 1.42* |
| `termCSR_memoryOrder` | 2.83 | 0.87 | 2.83 | 2.36* |
| `library_byDiagonals_memoryOrder` | 1.02 | 12.5* | 0.99 | 1.36* |
| `library_byRows_memoryOrder` | 1.46 | 1.00 | 1.54 | 0.99* |
| `eigen_sparse_kron` | 2.99 | 0.67 | 2.93 | 1.44* |


### cases `E_…`

| ns per nonzero | `E_axis0_1` | `E_axis0_2` | `E_axis0_3` | `E_axis0_4` | `E_axis0_5` | `E_axis0_6` | `E_axis0_8` | `E_axis0_16` | `E_axis0_32` |
|---|---|---|---|---|---|---|---|---|---|
| `library` | 0.657 | 0.905 | 0.971 | 1.00 | 1.14 | 1.34 | 1.09 | 0.765 | 0.842 |
| `library_byDiagonals` | 0.657 | 0.905 | 0.986 | 1.00 | 1.14 | 1.33 | 1.09 | 0.765* | 0.670 |
| `library_byRows` | 12.1 | 6.22 | 5.49 | 3.92 | 3.20 | 2.61 | 2.02 | 1.20 | 0.841 |
| `hoisted` | 5.25 | 3.80 | 2.33 | 1.98 | 1.41 | 1.34 | 1.06 | 0.781 | 0.674 |
| `eigen_sparse` | 2.13 | 1.71 | 1.64 | 1.62 | 1.60 | 1.59 | 1.58 | 1.60 | 1.58 |

| time ÷ that of `library` | `E_axis0_1` | `E_axis0_2` | `E_axis0_3` | `E_axis0_4` | `E_axis0_5` | `E_axis0_6` | `E_axis0_8` | `E_axis0_16` | `E_axis0_32` |
|---|---|---|---|---|---|---|---|---|---|
| `library_byDiagonals` | 1.00 | 1.00 | 1.02 | 1.00 | 1.00 | 0.99 | 1.00 | 1.00* | 0.80 |
| `library_byRows` | 18.4 | 6.87 | 5.65 | 3.92 | 2.81 | 1.95 | 1.85 | 1.57 | 1.00 |
| `hoisted` | 7.99 | 4.20 | 2.40 | 1.98 | 1.24 | 1.00 | 0.97 | 1.02 | 0.80 |
| `eigen_sparse` | 3.24 | 1.89 | 1.69 | 1.62 | 1.40 | 1.19 | 1.45 | 2.09 | 1.88 |


### case `F_slices_2048`

| ns per nonzero | 8 | 16 | 24 | 32 | 48 | 64 | 96 | 128 | 256 |
|---|---|---|---|---|---|---|---|---|---|
| `library_byDiagonals` | 1.44 | 0.880 | 0.700* | 0.645 | 0.555 | 0.561 | 0.492 | 0.517 | 0.554 |
| `library_byRows` | 2.65 | 1.44 | 1.08 | 0.913 | 0.739 | 0.662 | 0.578 | 0.541 | 0.485 |


### case `F_slices_1048576`

| ns per nonzero | 8 | 16 | 24 | 32 | 48 | 64 | 96 | 128 | 256 |
|---|---|---|---|---|---|---|---|---|---|
| `library_byDiagonals` | 1.47 | 0.928 | 0.755 | 0.701 | 0.624 | 0.632 | 0.651 | 0.719 | 0.781 |
| `library_byRows` | 2.69 | 1.48 | 1.12 | 1.06 | 0.995 | 1.02* | 0.983* | 0.992* | 0.781 |


### case `F_grid_8192`

| ns per nonzero | 5 | 8 | 12 | 16 | 24 | 32 | 48 | 64 | 128 | 256 |
|---|---|---|---|---|---|---|---|---|---|---|
| `library_byDiagonals` | 1.14 | 1.10 | 0.862 | 0.773* | 0.682* | 0.673* | 0.618* | 0.624 | 0.603 | 0.634 |
| `library_byRows` | 3.21 | 2.02 | 1.49 | 1.20 | 0.975 | 0.844 | 0.750 | 0.657 | 0.570 | 0.542 |


### case `F_grid_65536`

| ns per nonzero | 5 | 8 | 12 | 16 | 24 | 32 | 48 | 64 | 128 | 256 |
|---|---|---|---|---|---|---|---|---|---|---|
| `library_byDiagonals` | 1.21 | 1.17 | 0.964 | 0.911* | 0.839 | 0.863 | 0.798 | 0.842 | 0.835 | 0.975 |
| `library_byRows` | 3.22 | 2.02 | 1.49 | 1.22 | 1.04 | 0.966 | 0.826 | 0.772 | 0.708 | 0.633 |


### case `F_grid_1048576`

| ns per nonzero | 5 | 8 | 12 | 16 | 24 | 32 | 48 | 64 | 128 | 256 |
|---|---|---|---|---|---|---|---|---|---|---|
| `library_byDiagonals` | 2.37* | 2.17* | 2.06* | 2.04* | 1.99* | 2.00* | 1.96* | 1.98* | 2.03* | 2.06* |
| `library_byRows` | 3.29 | 2.13 | 1.63 | 1.35 | 1.54* | 1.52* | 1.51* | 1.35* | 1.27* | 1.12* |


## mdspan: `kernels-cxlr`, 4 KB pages (5 processes)

### case `A_rank1`

| ns per nonzero | 256 | 4096 | 262144 |
|---|---|---|---|
| `library` | 0.483 | 0.437 | 0.874* |
| `library_byDiagonals` | 0.547 | 0.637 | 1.51* |
| `library_byRows` | 0.484 | 0.434 | 0.896* |
| `hoisted` | 0.542* | 0.639 | 1.52* |
| `rowBlocked` | 0.551 | 0.735 | 1.64* |
| `eigen_sparse` | 1.48 | 1.47 | 1.84 |

| time ÷ that of `library` | 256 | 4096 | 262144 |
|---|---|---|---|
| `library_byDiagonals` | 1.13 | 1.46 | 1.73* |
| `library_byRows` | 1.00 | 0.99 | 1.03* |
| `hoisted` | 1.12* | 1.46 | 1.74* |
| `rowBlocked` | 1.14 | 1.68 | 1.88* |
| `eigen_sparse` | 3.06 | 3.36 | 2.11* |


### case `B_JC_modefast`

| ns per nonzero | 512 | 8192 | 524288 |
|---|---|---|---|
| `library` | 0.548 | 0.430 | 1.10* |
| `library_byDiagonals` | 0.644 | 0.784 | 1.87 |
| `library_byRows` | 0.548 | 0.436* | 1.12* |
| `hoisted` | 0.620 | 0.823 | 1.87 |
| `eigen_sparse` | 1.69 | 1.67 | 1.97 |

| time ÷ that of `library` | 512 | 8192 | 524288 |
|---|---|---|---|
| `library_byDiagonals` | 1.18 | 1.82 | 1.70* |
| `library_byRows` | 1.00 | 1.01* | 1.02* |
| `hoisted` | 1.13 | 1.91 | 1.70* |
| `eigen_sparse` | 3.08 | 3.88 | 1.79* |


### cases `C_…`

| ns per nonzero | `C_axis0` | `C_axis2` |
|---|---|---|
| `diagonalwise` | 1.73* | 1.84 |
| `blocked` | 2.70 | 1.16 |
| `library_materialized` | 1.64* | 1.38 |
| `library_materialized_byDiagonals` | 2.10* | 2.15* |
| `library_materialized_byRows` | 1.64* | 1.38* |
| `eigen_sparse_kron` | 1.90 | 1.91 |


### cases `D_…`

| ns per nonzero | `D_n32_axis0` | `D_n32_axis2` | `D_n30_axis0` | `D_n30_axis2` |
|---|---|---|---|---|
| `library_sliceIteratorOrder` | 1.67 | 8.61* | 1.10 | 3.63 |
| `diagonalwise_sliceIteratorOrder` | 1.71 | 41.1* | 1.10 | 3.31 |
| `rowwise_sliceIteratorOrder` | 2.47* | 15.7* | 2.04 | 4.35 |
| `termCSR_sliceIteratorOrder` | 2.28* | 15.1* | 1.85 | 4.11 |
| `library_memoryOrder` | 0.709 | 3.10 | 0.710 | 1.42 |
| `diagonalwise_memoryOrder` | 0.736 | 43.2* | 0.697 | 1.85* |
| `rowwise_memoryOrder` | 1.75 | 2.27 | 1.75 | 1.99 |
| `termCSR_memoryOrder` | 1.56 | 2.28 | 1.57 | 3.18* |
| `library_byDiagonals_memoryOrder` | 0.723 | 37.8* | 0.696 | 1.91* |
| `library_byRows_memoryOrder` | 1.03 | 3.10 | 1.03 | 1.45 |
| `eigen_sparse_kron` | 1.96 | 1.96 | 1.95* | 1.97 |

| time ÷ that of `library_memoryOrder` | `D_n32_axis0` | `D_n32_axis2` | `D_n30_axis0` | `D_n30_axis2` |
|---|---|---|---|---|
| `library_sliceIteratorOrder` | 2.36 | 2.78* | 1.55 | 2.56 |
| `diagonalwise_sliceIteratorOrder` | 2.41 | 13.3* | 1.55 | 2.33 |
| `rowwise_sliceIteratorOrder` | 3.48* | 5.06* | 2.87 | 3.06 |
| `termCSR_sliceIteratorOrder` | 3.22* | 4.87* | 2.61 | 2.89 |
| `diagonalwise_memoryOrder` | 1.04 | 13.9* | 0.98 | 1.30* |
| `rowwise_memoryOrder` | 2.47 | 0.73 | 2.46 | 1.40 |
| `termCSR_memoryOrder` | 2.20 | 0.74 | 2.21 | 2.24* |
| `library_byDiagonals_memoryOrder` | 1.02 | 12.2* | 0.98 | 1.35* |
| `library_byRows_memoryOrder` | 1.45 | 1.00 | 1.45 | 1.02 |
| `eigen_sparse_kron` | 2.76 | 0.63 | 2.75* | 1.39 |


### cases `E_…`

| ns per nonzero | `E_axis0_1` | `E_axis0_2` | `E_axis0_3` | `E_axis0_4` | `E_axis0_5` | `E_axis0_6` | `E_axis0_8` | `E_axis0_16` | `E_axis0_32` |
|---|---|---|---|---|---|---|---|---|---|
| `library` | 0.671 | 0.915 | 0.998* | 1.01 | 1.15 | 1.33 | 1.10 | 0.764 | 0.843 |
| `library_byDiagonals` | 0.673 | 0.897 | 0.977 | 1.01 | 1.15 | 1.33 | 1.10 | 0.764 | 0.672 |
| `library_byRows` | 12.1 | 6.22 | 5.50 | 3.93 | 3.20 | 2.61 | 2.00 | 1.20 | 0.843 |
| `hoisted` | 5.25 | 3.80 | 2.33 | 1.98 | 1.41 | 1.34 | 1.07 | 0.772 | 0.703 |
| `eigen_sparse` | 1.95 | 1.46 | 1.40 | 1.38 | 1.36 | 1.35 | 1.34 | 1.36 | 1.34 |

| time ÷ that of `library` | `E_axis0_1` | `E_axis0_2` | `E_axis0_3` | `E_axis0_4` | `E_axis0_5` | `E_axis0_6` | `E_axis0_8` | `E_axis0_16` | `E_axis0_32` |
|---|---|---|---|---|---|---|---|---|---|
| `library_byDiagonals` | 1.00 | 0.98 | 0.98* | 1.00 | 1.00 | 1.00 | 1.00 | 1.00 | 0.80 |
| `library_byRows` | 18.0 | 6.80 | 5.51* | 3.89 | 2.78 | 1.96 | 1.82 | 1.57 | 1.00 |
| `hoisted` | 7.82 | 4.15 | 2.33* | 1.96 | 1.23 | 1.01 | 0.97 | 1.01 | 0.83 |
| `eigen_sparse` | 2.91 | 1.60 | 1.40* | 1.37 | 1.18 | 1.02 | 1.22 | 1.78 | 1.59 |


### case `F_slices_2048`

| ns per nonzero | 8 | 16 | 24 | 32 | 48 | 64 | 96 | 128 | 256 |
|---|---|---|---|---|---|---|---|---|---|
| `library_byDiagonals` | 1.44 | 0.880 | 0.700 | 0.646 | 0.555 | 0.561 | 0.492 | 0.516 | 0.554 |
| `library_byRows` | 2.63* | 1.44 | 1.08* | 0.911 | 0.738 | 0.662 | 0.577 | 0.540 | 0.483 |


### case `F_slices_1048576`

| ns per nonzero | 8 | 16 | 24 | 32 | 48 | 64 | 96 | 128 | 256 |
|---|---|---|---|---|---|---|---|---|---|
| `library_byDiagonals` | 1.47 | 0.927 | 0.748 | 0.699 | 0.623 | 0.630 | 0.648 | 0.718 | 0.782 |
| `library_byRows` | 2.66 | 1.47 | 1.12 | 1.03 | 0.930 | 1.04 | 0.977 | 0.962* | 0.771 |


### case `F_grid_8192`

| ns per nonzero | 5 | 8 | 12 | 16 | 24 | 32 | 48 | 64 | 128 | 256 |
|---|---|---|---|---|---|---|---|---|---|---|
| `library_byDiagonals` | 1.15 | 1.09 | 0.859 | 0.763 | 0.669 | 0.669 | 0.615 | 0.617 | 0.593 | 0.632 |
| `library_byRows` | 3.21 | 2.00 | 1.46 | 1.21 | 0.968 | 0.847* | 0.723 | 0.664 | 0.570 | 0.563 |


### case `F_grid_65536`

| ns per nonzero | 5 | 8 | 12 | 16 | 24 | 32 | 48 | 64 | 128 | 256 |
|---|---|---|---|---|---|---|---|---|---|---|
| `library_byDiagonals` | 1.21 | 1.15 | 0.956 | 0.894 | 0.823 | 0.842 | 0.778 | 0.818 | 0.819 | 0.968 |
| `library_byRows` | 3.22 | 2.01 | 1.48 | 1.21 | 1.03 | 0.959 | 0.813 | 0.749 | 0.674 | 0.616 |


### case `F_grid_1048576`

| ns per nonzero | 5 | 8 | 12 | 16 | 24 | 32 | 48 | 64 | 128 | 256 |
|---|---|---|---|---|---|---|---|---|---|---|
| `library_byDiagonals` | 2.29* | 2.15* | 2.03* | 2.07* | 1.98* | 1.98* | 1.94* | 1.97* | 2.00* | 2.05 |
| `library_byRows` | 3.28 | 2.09 | 1.60 | 1.33 | 1.54* | 1.50 | 1.52* | 1.34* | 1.27* | 1.11* |


