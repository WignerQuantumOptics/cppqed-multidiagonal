cmake_minimum_required(VERSION 3.24)

# Boost through its own package config (Boost >= 1.70 ships one): CMake 3.30 removed the FindBoost module, and warns
# while this policy is unset
if(POLICY CMP0167)
  cmake_policy(SET CMP0167 NEW)
endif()

project(cppqed-multidiagonal
  VERSION 0.6.0
  DESCRIPTION "Multidiagonal sparse operator algebra for C++QED"
  HOMEPAGE_URL "https://github.com/WignerQuantumOptics/cppqed-multidiagonal"
  LANGUAGES CXX)

# C++23 is what the library needs (the compile feature of its target, below). A later standard is taken where it is
# asked for with -DCMAKE_CXX_STANDARD: with 26, Mdspan.h takes the standard library's mdspan where that has submdspan.
if(NOT DEFINED CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 23)
endif()
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ── Dependencies ────────────────────────────────────────────────────────────
# Minimum versions, also checked by the installed package config (#9)
set(MULTIDIAGONAL_BOOST_MINIMUM 1.80)
set(MULTIDIAGONAL_EIGEN_MINIMUM 3.4)

# Boost.Serialization: the headers only (MultiArray's save/load), which come with Boost::headers. Whoever writes or reads
# archives links the compiled library itself, as C++QED and the tests do (#16).
find_package(Boost ${MULTIDIAGONAL_BOOST_MINIMUM} REQUIRED COMPONENTS json)

# Eigen is found without a version and checked afterwards: its package version file accepts only its own major
# version, so a request for 3.4 would reject Eigen 5
find_package(Eigen3 REQUIRED NO_MODULE)
if(Eigen3_VERSION VERSION_LESS MULTIDIAGONAL_EIGEN_MINIMUM)
  message(FATAL_ERROR "cppqed-multidiagonal needs Eigen >= ${MULTIDIAGONAL_EIGEN_MINIMUM}, found ${Eigen3_VERSION}")
endif()

# Boost.Hana is header-only and part of the Boost distribution;
# it is pulled in transitively via Boost::headers.

# mdspan: Mdspan.h takes std::mdspan where the standard library has it together with std::submdspan (C++26), and the
# Kokkos reference implementation otherwise (Apache-2.0 WITH LLVM-exception, header-only; #19, cppqed#75). Which one
# is decided per translation unit by feature-test macros, so the Kokkos headers are made available in any case: no
# compiler this library is built with today has both. Pinned to a full commit SHA; an installed mdspan 5.x is used
# when found. Offline: FETCHCONTENT_FULLY_DISCONNECTED=ON plus FETCHCONTENT_SOURCE_DIR_MDSPAN.
#
# A fetched mdspan brings its own install rules. They are wanted when the library is installed, since its package then
# depends on an installed mdspan, and not when it is a subproject that installs nothing (MULTIDIAGONAL_INSTALL, below):
# then they are left out, which FetchContent can do from CMake 3.28 on.
option(MULTIDIAGONAL_INSTALL "Generate the install rules" ${PROJECT_IS_TOP_LEVEL})

set(MULTIDIAGONAL_MDSPAN_MINIMUM 5.3)
set(mdspanInstallRules)
if(NOT MULTIDIAGONAL_INSTALL AND CMAKE_VERSION VERSION_GREATER_EQUAL 3.28)
  set(mdspanInstallRules EXCLUDE_FROM_ALL)
endif()
include(FetchContent)
FetchContent_Declare(mdspan
  GIT_REPOSITORY    https://github.com/kokkos/mdspan.git
  GIT_TAG           e632e5d1b5c312f2c2e4cb222591db6a4f75dc57 # 5.3.0
  ${mdspanInstallRules}
  FIND_PACKAGE_ARGS ${MULTIDIAGONAL_MDSPAN_MINIMUM})
FetchContent_MakeAvailable(mdspan)

# ── Library target (header-only) ────────────────────────────────────────────
add_library(cppqed-multidiagonal INTERFACE)

add_library(cppqed::multidiagonal ALIAS cppqed-multidiagonal)
# the installed package must define the same name as the alias (#21)
set_target_properties(cppqed-multidiagonal PROPERTIES EXPORT_NAME multidiagonal)

# A consumer is compiled as C++23 (CMake raises its standard), and a compiler without C++23 stops the configure step
# instead of failing with obscure errors in the headers (#9)
target_compile_features(cppqed-multidiagonal INTERFACE cxx_std_23)

# (the installed include directory is set by install(TARGETS … INCLUDES DESTINATION))
target_include_directories(cppqed-multidiagonal
  INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)

target_link_libraries(cppqed-multidiagonal
  INTERFACE
    Boost::headers
    Boost::json
    Eigen3::Eigen
    mdspan::mdspan)

# ── Tests and benchmarks: only in a top-level build ─────────────────────────
if(PROJECT_IS_TOP_LEVEL)
  # Which mdspan this build's translation units get, by the condition of Mdspan.h, under the standard set above. The
  # tests check that the header decided the same.
  include(CheckCXXSourceCompiles)
  check_cxx_source_compiles("
    #include <version>
    #if !(defined(__cpp_lib_mdspan) && defined(__cpp_lib_submdspan))
    #error the standard library has no mdspan with submdspan under this standard
    #endif
    int main() {}" MULTIDIAGONAL_STD_MDSPAN)
  if(MULTIDIAGONAL_STD_MDSPAN)
    message(STATUS "mdspan: the standard library's (C++${CMAKE_CXX_STANDARD})")
  else()
    message(STATUS "mdspan: the Kokkos reference implementation (no std::submdspan in C++${CMAKE_CXX_STANDARD} here)")
  endif()

  include(CTest)                 # defines BUILD_TESTING, default ON
  if(BUILD_TESTING)
    add_subdirectory(tests)
  endif()
  option(MULTIDIAGONAL_BUILD_BENCHMARKS "Build the benchmarks" ON)
  if(MULTIDIAGONAL_BUILD_BENCHMARKS)
    add_subdirectory(benchmarks)
  endif()
endif()

# ── Install ─────────────────────────────────────────────────────────────────
# By default only in a top-level build: a project that fetches the library doesn't install it along with itself
# unless it asks for that (#9). (The option MULTIDIAGONAL_INSTALL is defined with the dependencies above.)
if(MULTIDIAGONAL_INSTALL)
  include(GNUInstallDirs)
  include(CMakePackageConfigHelpers)

  # The headers go where the exported target looks for them, also for a CMAKE_INSTALL_INCLUDEDIR other than include (#16)
  install(TARGETS cppqed-multidiagonal
    EXPORT cppqed-multidiagonalTargets
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

  install(DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

  # The headers refer to "the accompanying file LICENSE.txt", and the license asks for it in every copy (#16)
  install(FILES LICENSE.txt
    DESTINATION ${CMAKE_INSTALL_DOCDIR})

  install(EXPORT cppqed-multidiagonalTargets
    FILE cppqed-multidiagonalTargets.cmake
    NAMESPACE cppqed::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/cppqed-multidiagonal)

  # While the major version is 0, a new minor version may break the API, so a request for 0.y accepts only 0.y.z (#9).
  # The package is header-only, so it fits any architecture.
  if(PROJECT_VERSION_MAJOR EQUAL 0)
    set(compatibility SameMinorVersion)
  else()
    set(compatibility SameMajorVersion)
  endif()

  write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/cppqed-multidiagonalConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY ${compatibility}
    ARCH_INDEPENDENT)

  configure_package_config_file(
    cmake/cppqed-multidiagonalConfig.cmake.in
    "${CMAKE_CURRENT_BINARY_DIR}/cppqed-multidiagonalConfig.cmake"
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/cppqed-multidiagonal)

  install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/cppqed-multidiagonalConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/cppqed-multidiagonalConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/cppqed-multidiagonal)
endif()
