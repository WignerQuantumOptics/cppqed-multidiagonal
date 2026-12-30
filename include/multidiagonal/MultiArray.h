// Copyright András Vukics 2022–2026. Distributed under the Boost Software License, Version 1.0. (See accompanying file LICENSE.txt)
#pragma once

#include "Mdspan.h"
#include "Traits.h"

#include <boost/serialization/array.hpp>
#include <boost/serialization/vector.hpp>

#include <array>
#include <concepts>
#include <ranges>
#include <stdexcept>
#include <string>
#include <tuple>
#include <type_traits>
#include <vector>


namespace cppqedutils {

/**
 * @brief Concatenates multiple `std::array` instances of different sizes into one.
 *
 * Overcomes the limitation that `std::views::join` cannot join `std::array` instances
 * of different sizes, since the size is part of the type. Uses C++17 fold expressions.
 *
 * @tparam Type The element type, common to all input arrays.
 * @tparam sizes The sizes of the input arrays, deduced from the arguments.
 * @param arrays The arrays to concatenate.
 * @return A new `std::array<Type, (sizes+...)>` containing all elements in order.
 *
 * @see http://stackoverflow.com/a/42774523/1171157
 */
template <typename Type, std::size_t... sizes>
constexpr auto concatenate(const std::array<Type, sizes>&... arrays)
{
  std::array<Type, (sizes + ...)> result;
  std::size_t index{};

  ((std::copy_n(arrays.begin(), sizes, result.begin() + index), index += sizes), ...);

  return result;
}


/// @brief Compile-time–fixed shape and stride descriptor for a rank-`RANK` array. Should be passed by value, but can be `std::move`d in class constructors.
///
/// This is the type in which the library and C++QED do arithmetic on dimensions. An `mdspan` holds its extents as an
/// `mds::extents` instead, which `extentsOf` turns into this type.
template <size_t RANK>
using Extents=std::array<size_t,RANK>;


/// @brief Increments a multi-index in last-index-fastest order, in-place.
///
/// @note The iteration order is the opposite of the memory order: storage is first-index-fastest
/// (see `multiarray::calculateStrides`), so successive multi-indices are not adjacent in memory
/// unless all axes but the last have extent 1.
///
/// The iteration pattern is: increment the last index; on overflow, reset it to zero and carry to the previous index.
/// The loop termination guard is `idx[0] != extents[0]` — once the leading index overflows the array is exhausted.
/// The final increment leaves `idx` in an out-of-bounds state, consistent with how unchecked iterators work.
///
/// @note TODO: formulate as a `std::ranges`-compliant range; see `SliceIterator.h` for a draft.
template <size_t RANK>
auto& incrementMultiIndex(Extents<RANK>& idx, Extents<RANK> extents)
{
  const auto increment=[&](auto n, auto inc)
  {
    using namespace hana::literals;
    if constexpr (n!=0_c) {
      if (idx[n]==extents[n]-1) {idx[n]=0; inc(n-1_c,inc);}
      else idx[n]++;
    }
    else idx[0]++; // This will eventually put the index into an illegal state, but this is how all (unchecked) iterators work.
  };
  
  increment(hana::llong_c<RANK-1>,increment);
  
  return idx;
}

/// @brief Rank-0 no-op overload of `incrementMultiIndex` to satisfy template instantiation for degenerate cases.
inline auto& incrementMultiIndex(Extents<0>& idx, Extents<0>) {return idx;}


/// @brief A non-owning, strided view of a rank-`RANK` array: an `mdspan` with dynamic extents and `layout_stride`.
/// Should be passed by value.
/**
 * This is the type that functions taking a view of a state have as their parameter. Any strided `mdspan` of the same
 * rank and element type converts to it implicitly: the contiguous view of an owning `MultiArray`
 * (`MultiArrayContiguousView`), and what `mds::submdspan` gives for a slice. The standard's interface applies:
 *
 * - `v[i,j]` and `v[idx]` (an `Extents<RANK>`) give the element; `v.extent(r)`, `v.stride(r)`, `v.size()`;
 * - `v.data_handle()` points to the element of all-zero indices, so the element of multi-index
 *   \f$(i_0,\ldots,i_{R-1})\f$ is at \f[ \text{data\_handle} + \sum_{\iota=0}^{R-1} s_\iota\, i_\iota \f]
 *   with \f$s\f$ the strides;
 * - slices come from `mds::submdspan(v, slices...)`, with an index, `mds::full_extent`, or a pair of indices per axis.
 *
 * It follows pointer-like (reference) semantics regarding constness: a `const MultiArrayView<T,R>` still allows mutation
 * of the underlying data, just as a `T* const` does. A view of immutable elements is `MultiArrayView<const T,R>`.
 *
 * A view does not know the storage it was taken from: there is no offset, and no span of the whole array.
 *
 * The extents of this alias are all dynamic. An `mdspan` may also carry the extent of an axis in its type, e.g.
 * `mds::mdspan<T, mds::extents<size_t,2,mds::dynamic_extent>, mds::layout_stride>` for a qubit on axis 0. Such a view
 * converts implicitly to this one (the other direction takes an explicit conversion), so it goes wherever a view of
 * its rank is taken, and `mds::submdspan` keeps the static extents of the axes it retains. The library does not use
 * the static extents: the loops of application are the same for such a view.
 *
 * @note `v[i,j]` is not bounds-checked by the library: its indices must be in range, and what happens otherwise is up to
 * the `mdspan` implementation (a hardened standard library traps). An owning `MultiArray` checks in Debug builds.
 *
 * @note In a function template, `RANK` cannot be deduced from an argument of this type (`mds::dextents` is not a
 * deducible alias). Function templates over views of any rank therefore take a `multi_array_view`, or
 * `mds::mdspan<T,E,L>` with all parameters deduced; and an owning `MultiArray` is passed to them as `ma.view()`.
 */
template <typename T, size_t RANK>
using MultiArrayView = mds::mdspan<T, mds::dextents<size_t,RANK>, mds::layout_stride>;


/// @brief Convenience alias: a view over immutable elements.
template <typename T, size_t RANK> requires ( !std::is_const_v<T> )
using MultiArrayConstView = MultiArrayView<const T, RANK>;


/// @brief The view of a whole array in its storage order, first index fastest (`layout_left`): what an owning
/// `MultiArray` gives as its `view()`. Known at compile time to be contiguous. Converts to `MultiArrayView`.
template <typename T, size_t RANK>
using MultiArrayContiguousView = mds::mdspan<T, mds::dextents<size_t,RANK>, mds::layout_left>;


namespace multiarray {

template <typename> inline constexpr bool isMdspan = false;

template <typename T, typename E, typename L, typename A>
inline constexpr bool isMdspan<mds::mdspan<T,E,L,A>> = true;

} // multiarray


/// @brief Any `mdspan`: of any rank, layout, and element type.
template <typename V> concept multi_array_view = multiarray::isMdspan<V>;


/// @brief `mdspan`s are cheap to copy and should always be passed by value.
template <typename T, typename E, typename L, typename A>
constexpr auto passByValue_v<mds::mdspan<T,E,L,A>> = true;


// A view is itself a reference — passing it by value is equivalent to passing by reference.
template <typename T, typename E, typename L> requires ( !std::is_const_v<T> )
struct ReferenceMF<mds::mdspan<T,E,L>> : std::type_identity<mds::mdspan<T,E,L>> {};

template <typename T, typename E, typename L> requires ( !std::is_const_v<T> )
struct ConstReferenceMF<mds::mdspan<T,E,L>> : std::type_identity<mds::mdspan<const T,E,L>> {};


/// @brief The extents of a view as an `Extents` array.
template <typename T, typename E, typename L, typename A>
constexpr Extents<E::rank()> extentsOf(const mds::mdspan<T,E,L,A>& mav)
{
  Extents<E::rank()> res{};
  for (size_t r=0; r<E::rank(); ++r) res[r]=static_cast<size_t>(mav.extent(r));
  return res;
}

/// @brief The strides of a view as an `Extents` array. For strided layouts (`layout_stride`, `layout_left`, `layout_right`).
template <typename T, typename E, typename L, typename A>
constexpr Extents<E::rank()> stridesOf(const mds::mdspan<T,E,L,A>& mav)
{
  Extents<E::rank()> res{};
  for (size_t r=0; r<E::rank(); ++r) res[r]=static_cast<size_t>(mav.stride(r));
  return res;
}


/// @brief Checks the indices against the extents, axis by axis. Active only in debug builds (`NDEBUG` not defined).
/// @throws std::range_error naming the first index that is out of range.
template <size_t RANK>
void checkBounds(Extents<RANK> extents, std::convertible_to<size_t> auto ... i) requires (sizeof...(i)==RANK)
{
#ifndef   NDEBUG
  auto e=extents.begin();
  (... , [&] {
    if (auto eComp=e++; static_cast<size_t>(i) >= *eComp)
      throw std::range_error("Index position: "+std::to_string(eComp-extents.begin())+", index value: "+std::to_string(i)+", extent: "+std::to_string(*eComp));
  } () );
#else
  (void)extents; (... , (void)i); // silence unused warning
#endif // NDEBUG
}


/// @brief Debug-mode extent check between two views of the same rank. Throws `std::runtime_error` on mismatch.
template <multi_array_view V1, multi_array_view V2> requires ( V1::rank()==V2::rank() )
void checkExtents(V1 m1, V2 m2, std::string message)
{
#ifndef   NDEBUG
  if (extentsOf(m1)!=extentsOf(m2)) throw std::runtime_error("Extent mismatch in "+message+": "+toStringJSON(extentsOf(m1))+" "+toStringJSON(extentsOf(m2)));
#else
  (void)m1; (void)m2; (void)message; // silence unused warnings
#endif // NDEBUG
}

/// @brief Element-by-element equality test. Traverses all elements via `incrementMultiIndex`.
/// @note Not spelled `operator==` — this can be an expensive operation.
template <multi_array_view V1, multi_array_view V2> requires ( V1::rank()==V2::rank() )
bool isEqual(V1 m1, V2 m2)
{
  checkExtents(m1,m2,"MultiArrayView comparison");
  if (m1.empty()) return true;
  const Extents<V1::rank()> extents{extentsOf(m1)};
  bool res=true;
  for (Extents<V1::rank()> idx{}; idx[0]!=extents[0]; incrementMultiIndex(idx,extents))
    res &= ( m1[idx]==m2[idx] );
  return res;
}


namespace multiarray {

/// @brief Computes first-index-fastest strides from extents (`layout_left`; column-major for rank 2):
/// `strides[0]=1`, `strides[i]=strides[i-1]*extents[i-1]`.
///
/// This is the memory layout of every owning `MultiArray`. Note that `incrementMultiIndex` iterates in the
/// opposite order (last index fastest).
template <size_t RANK>
auto calculateStrides(Extents<RANK> extents)
{
  Extents<RANK> strides; strides[0]=1;
  for (size_t i=1; i<RANK; ++i) strides[i]=strides[i-1]*extents[i-1];
  return strides;
}

/// @brief Returns the total number of elements: the product of all extents.
template <size_t RANK>
auto calculateExtent(Extents<RANK> extents)
{
  return std::ranges::fold_left(extents,1uz,std::multiplies{});
}

/// @brief The view with the given extents and strides whose element of all-zero indices is `*data`.
///
/// For views that `mds::submdspan` doesn't give, e.g. over a buffer that is not a `MultiArray`:
/// `stridedView(buffer.data()+offset,extents,strides)`. The strides must be positive (a requirement of `layout_stride`).
template <typename T, size_t RANK>
MultiArrayView<T,RANK> stridedView(T* data, Extents<RANK> extents, Extents<RANK> strides)
{
  using E = mds::dextents<size_t,RANK>;
  return MultiArrayView<T,RANK>{data, mds::layout_stride::mapping<E>{E{extents},strides}};
}

/// @brief Initializer for storage of size `e` whose contents the caller overwrites before reading them.
/// @note `std::vector<T>(e)` value-initializes, so the storage is currently zero-filled after all.
/// Don't rely on that: truly uninitialized storage would need a default-initializing allocator.
template <typename T>
inline constexpr auto noInit = [] (size_t e) -> std::vector<T> {return std::vector<T>(e);};

/// @brief Initializer that allocates storage of size `e` and zero-initializes all elements via `T(0.)`.
/// @todo Use `T{}` instead of `T(0.)` for generality beyond numeric types.
template <typename T>
inline constexpr auto zeroInit = [] (size_t e) -> std::vector<T> {return std::vector<T>(e,T(0.));};


/// @brief Underlying storage type: `std::vector<T>`. May eventually be replaced by `kokkos::View` or `std::valarray`.
template <typename T>
using StorageType = std::vector<T>;


/// @brief Initializer that copies from a sized range, checking that its size matches the requested extent.
template <typename T>
auto copyInit(const std::ranges::sized_range auto& input) {return [&] (size_t e) {
  if (size(input) != e) throw std::runtime_error("Extent mismatch in MultiArray copyInit: "+std::to_string(size(input))+" "+std::to_string(e));
  return StorageType<T>(begin(input),end(input));
};}


} // multiarray


/// @brief Debug-mode check that a view is contiguous in memory in the order of an owning `MultiArray` of the same
/// extents: first-index-fastest strides. Throws `std::invalid_argument` otherwise.
/// For functions that address the elements through `data_handle()` directly; a slice with gaps fails it.
///
/// A `layout_left` view, such as a `MultiArray`'s own, is contiguous by its type, and is not checked at run time.
/// The view needn't be of a whole array: a contiguous block of a larger one passes, e.g. the slice of a state at
/// fixed last indices.
template <typename T, typename E, typename L>
void checkContiguous(mds::mdspan<T,E,L> mav, std::string message)
{
#ifndef   NDEBUG
  if constexpr (!std::same_as<L,mds::layout_left>) {
    if (!mav.empty() && stridesOf(mav)!=multiarray::calculateStrides(extentsOf(mav)))
      throw std::invalid_argument(message+" needs a contiguous array, first index fastest; got strides "+toStringJSON(stridesOf(mav))+" for extents "+toStringJSON(extentsOf(mav)));
  }
  else { (void)mav; (void)message; }
#else
  (void)mav; (void)message; // silence unused warnings
#endif // NDEBUG
}


/// @brief Owning, move-only, rank-`RANK` array. Non-copyable; follows value semantics regarding constness.
/**
 * A `std::vector` with its extents, stored first index fastest. C++ has no standard owning counterpart of
 * `std::mdspan`, so this thin type stays. It holds no view of itself: `view()` makes one from the storage as it is
 * at the time of the call, so moving or loading an array leaves nothing to re-seat, and a view taken before the
 * storage is reallocated dangles like any pointer into a `std::vector`.
 *
 * It converts implicitly to the views of its rank, to those of mutable elements only if non-const. Function templates
 * that deduce the rank from their argument need `ma.view()`.
 *
 * @note The storage type `std::vector<T>` may eventually be replaced by `kokkos::View`
 * or `std::valarray` for better HPC integration.
 */
template <typename T, size_t RANK>
requires ( !std::is_const_v<T> )
class MultiArray
{
public:
  using StorageType = multiarray::StorageType<T>;

  using View = MultiArrayContiguousView<T,RANK>; ///< what `view()` gives for a mutable array
  using ConstView = MultiArrayContiguousView<const T,RANK>; ///< what `view()` gives for a const array

  MultiArray(const MultiArray&) = delete; MultiArray& operator=(const MultiArray&) = delete;

  MultiArray(MultiArray&&) = default; MultiArray& operator=(MultiArray&&) = default;

  /// @brief Primary constructor. @p initializer is a callable `(size_t totalElements) -> StorageType`.
  MultiArray(Extents<RANK> extents, auto initializer) requires requires (size_t e) { { initializer(e) } -> std::convertible_to<StorageType>;}
    : extents_{extents}, data_{initializer(multiarray::calculateExtent(extents))} {}

  /// @brief Constructs an array with given extents and unspecified contents (see `multiarray::noInit`).
  explicit MultiArray(Extents<RANK> extents) : MultiArray{extents,multiarray::noInit<T>} {}

  // @brief Rank-1 constructor from an existing storage vector (copies the data).
  // explicit MultiArray(const StorageType& st) requires (RANK==1) : MultiArray{{st.size()},multiarray::copyInit<T>(st)} {}
  // removed: It contradicts the library's own semantics, as this constructor is the one place where a silent deep copy hides behind constructor syntax.

  /// @brief Named copy: constructs a new owning array with a deep copy of @p ma's data.
  friend MultiArray copy(const MultiArray& ma) {return MultiArray{ma.extents_, [&] (size_t) {return ma.data_;}};}

  /// @brief Element-by-element assignment from a view of this rank and of compatible element type, of any strided
  /// layout, with extents that may be partly static.
  /// @note Not `operator=` — this is an expensive operation.
  /// @note `assignTo` copies the *source* into `*this` (the name is counterintuitive).
  template <typename TT, typename E, typename L> requires ( E::rank()==RANK )
  void assignTo(mds::mdspan<TT,E,L> macv)
  {
#ifndef   NDEBUG
    if (data_.data()==macv.data_handle())
      throw std::runtime_error("Self assignment attempted in MultiArray");
#endif // NDEBUG
    checkExtents(view(),macv,"MultiArrayView assignment");
    if (data_.empty()) return;

    const View self{view()};
    for (Extents<RANK> idx{}; idx[0]!=extents_[0]; incrementMultiIndex(idx,extents_)) self[idx]=macv[idx];
  }

  /// @name Views
  /// Made from the storage at the time of the call; see the class description.
  //@{
  /// @brief The contiguous view of the whole array: of mutable elements for a mutable array, of immutable ones for a const array.
  View view() {return View{data_.data(),extents_};}
  ConstView view() const {return ConstView{data_.data(),extents_};}

  /// @brief Explicit const view, also of a mutable array.
  ConstView constView() const {return view();}

  /// @brief Explicit mutable view.
  View mutableView() {return view();}

  operator View() {return view();}
  operator ConstView() const {return view();}

  /// @brief Implicit conversion to the strided view, the parameter type of functions that also take slices.
  operator MultiArrayView<T,RANK>() {return view();}
  operator MultiArrayConstView<T,RANK>() const {return view();}
  //@}

  /// @name Element access
  /// By one index per axis, or by an `Extents<RANK>` multi-index. Bounds-checked in debug builds (`std::range_error`).
  //@{
  T& operator[](std::convertible_to<size_t> auto ... i) requires (sizeof...(i)==RANK)
  {
    checkBounds(extents_,i...); return view()[static_cast<size_t>(i)...];
  }

  const T& operator[](std::convertible_to<size_t> auto ... i) const requires (sizeof...(i)==RANK)
  {
    checkBounds(extents_,i...); return view()[static_cast<size_t>(i)...];
  }

  T& operator[](Extents<RANK> idx)
  {
    std::apply([this] (auto ... i) { checkBounds(extents_,i...); },idx); return view()[idx];
  }

  const T& operator[](Extents<RANK> idx) const
  {
    std::apply([this] (auto ... i) { checkBounds(extents_,i...); },idx); return view()[idx];
  }
  //@}

  /// @name Shape
  /// Named as in `mdspan`. `extentsOf(ma)` and `stridesOf(ma)` give the extents and strides as `Extents` arrays.
  //@{
  static constexpr size_t rank() {return RANK;}

  size_t extent(size_t r) const {return extents_[r];}

  /// @brief The number of elements.
  size_t size() const {return data_.size();}

  friend Extents<RANK> extentsOf(const MultiArray& ma) {return ma.extents_;}

  /// @brief First index fastest: see `multiarray::calculateStrides`.
  friend Extents<RANK> stridesOf(const MultiArray& ma) {return multiarray::calculateStrides(ma.extents_);}
  //@}

  /// @brief Direct access to the underlying storage vector.
  StorageType& dataStorage() {return data_;}
  const StorageType& dataStorage() const {return data_;}

  /// @brief Boost.JSON serialization: emits `{"extents": [...], "data": [...]}`.
  friend void tag_invoke( const json::value_from_tag&, json::value& jv, const MultiArray& ma )
  {
    jv = json::object{
      { "extents" , json::value_from(ma.extents_) },
      { "data", json::value_from(ma.data_) }
    };
  }

  /// @brief Boost.JSON deserialization: reconstructs from `{"extents": [...], "data": [...]}`.
  friend MultiArray tag_invoke( const json::value_to_tag< MultiArray >&, const json::value& jv )
  {
    return MultiArray{
      json::value_to<Extents<RANK>>(jv.as_object().at("extents")),
      multiarray::copyInit<T>( json::value_to<StorageType>(jv.as_object().at("data") ) ) };
  }

private:
  Extents<RANK> extents_;

  StorageType data_;

  friend class boost::serialization::access;

  /// @brief Boost.Serialization: archives extents and raw data, in the format of the library's earlier versions.
  /// @note Transitional — will be superseded by HDF5.
  /// The library uses only Boost.Serialization's headers: whoever writes or reads archives links the compiled library.
  template<class Archive> void serialize(Archive& ar, const unsigned int) {ar & extents_ & data_;}

};


namespace multiarray {

/// @brief Move-in construction of a *copy* of the argument.
template <typename T>
MultiArray<T,1> fromStorage(std::vector<T> v)
{
  const size_t s = v.size();
  return MultiArray<T,1>{ {s}, [&] (size_t) {return std::move(v);} };
}

} // multiarray

/// @brief `MultiArray` owns its data and must not be passed by value.
template <typename T, size_t RANK>
constexpr auto passByValue_v<MultiArray<T,RANK>> = false;


} // cppqedutils
