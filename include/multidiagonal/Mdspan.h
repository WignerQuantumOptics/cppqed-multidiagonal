// Copyright András Vukics 2026. Distributed under the Boost Software License, Version 1.0. (See accompanying file LICENSE.txt)
#pragma once

#include <version>

/// @file
/// @brief Where `mdspan` comes from: the standard library, or the Kokkos reference implementation.
///
/// The views of this library are `mdspan`s (see MultiArray.h). `std::mdspan` is C++23, but slicing, `std::submdspan`,
/// is C++26, and a standard library may have the first without the second. The standard library is therefore taken only
/// where it has both; otherwise the Kokkos reference implementation (https://github.com/kokkos/mdspan), which has both
/// from C++17 on. Either way the names are reached as `cppqedutils::mds::mdspan`, `mds::submdspan`, `mds::full_extent`,
/// `mds::layout_left`, and so on. Slices by index, by `mds::full_extent` and by a pair of indices are spelled the same in
/// both; the slice with a stride is not (`strided_slice` in the reference implementation 5.3, `extent_slice` and `range_slice`
/// in libstdc++ 16), so the library and its tests don't use it.
///
/// The two implementations give different types, so all translation units of a program must take the same one. They do
/// if they are compiled for the same language standard with the same standard library. Define
/// `MULTIDIAGONAL_KOKKOS_MDSPAN` for the whole program to take the Kokkos implementation regardless.
///
/// @note The branch for the standard library has not been compiled yet: no compiler the library is built with has
/// `std::submdspan`.

#if defined(__cpp_lib_mdspan) && defined(__cpp_lib_submdspan) && !defined(MULTIDIAGONAL_KOKKOS_MDSPAN)

#include <mdspan>

namespace cppqedutils {
/// @brief The namespace of `mdspan`, `extents`, the layouts and `submdspan`: here the standard library's.
namespace mds = std;
/// @brief Whether `mds` is the standard library (`true`) or the Kokkos reference implementation.
inline constexpr bool mdspanFromStandardLibrary = true;
} // cppqedutils

#elif __has_include(<mdspan/mdspan.hpp>)

#include <mdspan/mdspan.hpp>

namespace cppqedutils {
/// @brief The namespace of `mdspan`, `extents`, the layouts and `submdspan`: here the Kokkos reference implementation's.
namespace mds = MDSPAN_IMPL_STANDARD_NAMESPACE;
/// @brief Whether `mds` is the standard library (`true`) or the Kokkos reference implementation.
inline constexpr bool mdspanFromStandardLibrary = false;
} // cppqedutils

#else

#error "cppqed-multidiagonal needs std::mdspan together with std::submdspan (C++26), or the Kokkos reference implementation of mdspan (<mdspan/mdspan.hpp>) on the include path"

#endif
