// Part of the cppqed-multidiagonal test suite. BSL-1.0.
#include <multidiagonal/MultiArray.h>

#include <catch2/catch_test_macros.hpp>

#include <boost/archive/binary_iarchive.hpp>
#include <boost/archive/binary_oarchive.hpp>

#include <numeric>
#include <sstream>
#include <utility>

using namespace cppqedutils;

namespace {

template <size_t RANK>
MultiArray<double,RANK> iota(Extents<RANK> ext)
{
  return MultiArray<double,RANK>{ext, [] (size_t e) {
    std::vector<double> v(e); std::iota(v.begin(),v.end(),0.); return v; }};
}

/// A function as C++QED has them: a view of a state as its parameter, with the rank fixed
double sumOverView(MultiArrayConstView<double,2> v)
{
  double res=0;
  for (size_t j=0; j<v.extent(1); ++j) for (size_t i=0; i<v.extent(0); ++i) res+=v[i,j];
  return res;
}

void negate(MultiArrayView<double,2> v)
{
  for (size_t j=0; j<v.extent(1); ++j) for (size_t i=0; i<v.extent(0); ++i) v[i,j]=-v[i,j];
}

} // anonymous


TEST_CASE("mdspan comes from where the configure step found that it does", "[multiarray][mdspan]")
{
  // The standard library's where it has submdspan under the standard this is compiled for, otherwise Kokkos's. With this,
  // a suite that passes in a build configured for the standard library's has compiled that branch of Mdspan.h.
  STATIC_REQUIRE(mdspanFromStandardLibrary == bool(MULTIDIAGONAL_EXPECT_STD_MDSPAN));
#if MULTIDIAGONAL_EXPECT_STD_MDSPAN
  STATIC_REQUIRE(std::same_as<MultiArrayView<double,2>, std::mdspan<double, std::dextents<size_t,2>, std::layout_stride>>);
#endif
}


TEST_CASE("stride convention: axis 0 is fastest (first-index-fastest storage)", "[multiarray]")
{
  auto m = iota<2>({2,3});
  CHECK((stridesOf(m) == Extents<2>{1,2}));
  CHECK((stridesOf(m.view()) == Extents<2>{1,2}));
  // flat = i0 + 2*i1
  CHECK(m[0,0]==0.); CHECK(m[1,0]==1.); CHECK(m[0,1]==2.); CHECK(m[1,2]==5.);
}


TEST_CASE("multi-index and variadic subscript agree", "[multiarray]")
{
  auto m = iota<3>({2,3,4});
  const auto v = m.view();
  for (Extents<3> idx{}; idx[0]!=2; incrementMultiIndex(idx,extentsOf(m))) {
    CHECK(m[idx] == m[idx[0],idx[1],idx[2]]);
    CHECK(v[idx] == m[idx]);                       // the view's own subscript, as std::mdspan defines it
    CHECK(v[idx[0],idx[1],idx[2]] == m[idx]);
  }
}


#ifndef NDEBUG
TEST_CASE("out-of-bounds access throws in debug builds", "[multiarray]")
{
  auto m = iota<2>({2,3});
  CHECK_THROWS_AS((m[2,0]), std::range_error);
  CHECK_THROWS_AS((m[0,3]), std::range_error);
  CHECK_THROWS_AS((m[Extents<2>{2,0}]), std::range_error);
  CHECK_THROWS_AS((std::as_const(m)[0,3]), std::range_error);
}
#endif


TEST_CASE("shape of an owning array and of its view", "[multiarray][mdspan]")
{
  auto m = iota<3>({2,3,4});
  CHECK((extentsOf(m) == Extents<3>{2,3,4}));
  CHECK((extentsOf(m.view()) == Extents<3>{2,3,4}));
  CHECK(m.size() == 24); CHECK(m.view().size() == 24);
  CHECK(m.extent(1) == 3); CHECK(m.view().extent(1) == 3);
  STATIC_REQUIRE(MultiArray<double,3>::rank() == 3);
  STATIC_REQUIRE(MultiArrayView<double,3>::rank() == 3);
}


TEST_CASE("an owning array gives contiguous views, and converts to the strided views of its rank", "[multiarray][mdspan]")
{
  using MA = MultiArray<double,2>;

  // view(): layout_left, of mutable elements only for a mutable array
  STATIC_REQUIRE(std::same_as<decltype(std::declval<MA&>().view()), MultiArrayContiguousView<double,2>>);
  STATIC_REQUIRE(std::same_as<decltype(std::declval<const MA&>().view()), MultiArrayContiguousView<const double,2>>);
  STATIC_REQUIRE(std::same_as<decltype(std::declval<MA&>().constView()), MultiArrayContiguousView<const double,2>>);
  STATIC_REQUIRE(std::same_as<MA::View::layout_type, mds::layout_left>);
  STATIC_REQUIRE(MA::View::is_always_exhaustive());

  // implicit conversions, const-correct
  STATIC_REQUIRE( std::is_convertible_v<MA&, MultiArrayView<double,2>>);
  STATIC_REQUIRE( std::is_convertible_v<MA&, MultiArrayConstView<double,2>>);
  STATIC_REQUIRE( std::is_convertible_v<const MA&, MultiArrayConstView<double,2>>);
  STATIC_REQUIRE(!std::is_convertible_v<const MA&, MultiArrayView<double,2>>);
  STATIC_REQUIRE(!std::is_convertible_v<MA&, MultiArrayView<double,3>>);          // another rank

  // the contiguous view converts to the strided one, not the other way round implicitly
  STATIC_REQUIRE( std::is_convertible_v<MultiArrayContiguousView<double,2>, MultiArrayView<double,2>>);
  STATIC_REQUIRE( std::is_convertible_v<MultiArrayContiguousView<double,2>, MultiArrayConstView<double,2>>);
  STATIC_REQUIRE(!std::is_convertible_v<MultiArrayView<double,2>, MultiArrayContiguousView<double,2>>);
  STATIC_REQUIRE(!std::is_convertible_v<MultiArrayConstView<double,2>, MultiArrayView<double,2>>);

  auto m = iota<2>({2,3});
  CHECK(sumOverView(m) == 15.);                    // owning array
  CHECK(sumOverView(m.view()) == 15.);             // its contiguous view
  CHECK(sumOverView(std::as_const(m)) == 15.);
  negate(m);
  CHECK(m[1,2] == -5.);
  negate(m.view());
  CHECK(m[1,2] == 5.);
}


TEST_CASE("views are passed by value, owning arrays are not", "[multiarray][mdspan]")
{
  STATIC_REQUIRE(passByValue_v<MultiArrayView<double,2>>);
  STATIC_REQUIRE(passByValue_v<MultiArrayConstView<double,2>>);
  STATIC_REQUIRE(passByValue_v<MultiArrayContiguousView<double,2>>);
  STATIC_REQUIRE(!passByValue_v<MultiArray<double,2>>);

  STATIC_REQUIRE(std::same_as<Reference<MultiArrayView<double,2>>, MultiArrayView<double,2>>);
  STATIC_REQUIRE(std::same_as<ConstReference<MultiArrayView<double,2>>, MultiArrayConstView<double,2>>);
  STATIC_REQUIRE(std::same_as<Reference<MultiArray<double,2>>, MultiArray<double,2>&>);
  STATIC_REQUIRE(std::same_as<ConstReference<MultiArray<double,2>>, const MultiArray<double,2>&>);
}


TEST_CASE("submdspan row/column slices view the parent data", "[multiarray][slicing][mdspan]")
{
  auto m = iota<2>({2,3});

  auto row = mds::submdspan(m.view(), 1, mds::full_extent);
  REQUIRE((extentsOf(row) == Extents<1>{3}));
  CHECK(row.stride(0) == 2);
  for (size_t j=0; j<3; ++j) CHECK(row[j] == m[1,j]);

  auto col = mds::submdspan(m.view(), mds::full_extent, 2);
  REQUIRE((extentsOf(col) == Extents<1>{2}));
  CHECK(col.stride(0) == 1);
  for (size_t i=0; i<2; ++i) CHECK(col[i] == m[i,2]);

  row[0] = 42.;                                   // write-through
  CHECK(m[1,0] == 42.);

  // whatever layout a slice has, it converts to the strided view of its rank
  MultiArrayView<double,1> r=row, c=col;
  CHECK(r.data_handle() == &m[1,0]); CHECK(c.data_handle() == &m[0,2]);

  // a slice of a const array is a view of immutable elements
  auto crow = mds::submdspan(std::as_const(m).view(), 1, mds::full_extent);
  STATIC_REQUIRE(std::is_const_v<decltype(crow)::element_type>);
}


TEST_CASE("submdspan slices at any rank, and slices of slices", "[multiarray][slicing][mdspan]")
{
  auto m = iota<4>({2,3,4,5});                    // strides {1,2,6,24}

  // retained axes 0 and 2, at fixed indices on the dummy axes 1 and 3: a strided rank-2 view
  MultiArrayView<double,2> s = mds::submdspan(m.view(), mds::full_extent, 2, mds::full_extent, 4);
  REQUIRE((extentsOf(s) == Extents<2>{2,4}));
  CHECK((stridesOf(s) == Extents<2>{1,6}));
  for (size_t i=0; i<2; ++i) for (size_t k=0; k<4; ++k) CHECK(s[i,k] == m[i,2,k,4]);
  CHECK(sumOverView(s) == [&] {double res=0; for (size_t i=0; i<2; ++i) for (size_t k=0; k<4; ++k) res+=m[i,2,k,4]; return res;} ());

  // retained axes 1 and 3: strided along its own axis 0
  MultiArrayConstView<double,2> t = mds::submdspan(m.view(), 1, mds::full_extent, 3, mds::full_extent);
  CHECK((stridesOf(t) == Extents<2>{2,24}));
  for (size_t j=0; j<3; ++j) for (size_t l=0; l<5; ++l) CHECK(t[j,l] == m[1,j,3,l]);

  // a slice of a slice, and a sub-range of an axis
  auto u = mds::submdspan(s, 1, std::pair{1uz,3uz});
  REQUIRE((extentsOf(u) == Extents<1>{2}));
  CHECK(u[0] == m[1,2,1,4]); CHECK(u[1] == m[1,2,2,4]);
}


TEST_CASE("views with partly static extents go where views of their rank do, and slices keep them", "[multiarray][mdspan]")
{
  constexpr auto dyn = mds::dynamic_extent;
  using Mixed = mds::mdspan<double, mds::extents<size_t,2,dyn,3>, mds::layout_left>;   // e.g. a qubit, a mode, three levels

  // static -> dynamic is implicit, dynamic -> static explicit (the extent is then a precondition)
  STATIC_REQUIRE( std::is_convertible_v<Mixed, MultiArrayView<double,3>>);
  STATIC_REQUIRE( std::is_convertible_v<Mixed, MultiArrayConstView<double,3>>);
  STATIC_REQUIRE(!std::is_convertible_v<MultiArrayContiguousView<double,3>, Mixed>);
  STATIC_REQUIRE( std::is_constructible_v<Mixed, MultiArrayContiguousView<double,3>>);
  STATIC_REQUIRE(Mixed::static_extent(0)==2); STATIC_REQUIRE(Mixed::static_extent(1)==dyn); STATIC_REQUIRE(Mixed::static_extent(2)==3);

  auto m = iota<3>({2,5,3});
  const Mixed v{m.view()};

  // the helpers that are generic in the extents
  CHECK((extentsOf(v) == Extents<3>{2,5,3}));
  CHECK((stridesOf(v) == Extents<3>{1,2,10}));
  CHECK(isEqual(v, m.view()));
  CHECK(isEqual(m.constView(), v));
  STATIC_REQUIRE(passByValue_v<Mixed>);

  // a slice keeps the static extent of every axis it retains, wherever that axis is
  auto axis0 = mds::submdspan(v, mds::full_extent, 4, 1);
  auto axis1 = mds::submdspan(v, 1, mds::full_extent, 2);
  auto axis2 = mds::submdspan(v, 0, 3, mds::full_extent);
  auto axes02 = mds::submdspan(v, mds::full_extent, 3, mds::full_extent);
  auto axes01 = mds::submdspan(v, mds::full_extent, mds::full_extent, 2);
  STATIC_REQUIRE(decltype(axis0)::static_extent(0)==2);
  STATIC_REQUIRE(decltype(axis1)::static_extent(0)==dyn);
  STATIC_REQUIRE(decltype(axis2)::static_extent(0)==3);
  STATIC_REQUIRE(decltype(axes02)::static_extent(0)==2); STATIC_REQUIRE(decltype(axes02)::static_extent(1)==3);
  STATIC_REQUIRE(decltype(axes01)::static_extent(0)==2); STATIC_REQUIRE(decltype(axes01)::static_extent(1)==dyn);
  for (size_t i=0; i<2; ++i) for (size_t k=0; k<3; ++k) CHECK(axes02[i,k] == m[i,3,k]);
  for (size_t j=0; j<5; ++j) CHECK(axis1[j] == m[1,j,2]);

  // such slices go to functions of dynamic views, and to assignTo
  CHECK(sumOverView(axes01) == [&] {double res=0; for (size_t i=0; i<2; ++i) for (size_t j=0; j<5; ++j) res+=m[i,j,2]; return res;} ());
  MultiArray<double,2> d{{2,3}};
  d.assignTo(axes02);
  CHECK(isEqual(d.view(), axes02));
  MultiArray<double,3> whole{{2,5,3}};
  whole.assignTo(v);
  CHECK(whole.dataStorage() == m.dataStorage());

  // a function that asks for the static extent takes the static slice as it is, a dynamic one by explicit conversion
  const auto sumOfTwo = [] (mds::mdspan<const double, mds::extents<size_t,2>, mds::layout_stride> x) {return x[0]+x[1];};
  CHECK(sumOfTwo(axis0) == m[0,4,1]+m[1,4,1]);
  MultiArrayConstView<double,1> dynamicSlice = mds::submdspan(m.view(), mds::full_extent, 4, 1);
  CHECK(sumOfTwo(mds::mdspan<const double, mds::extents<size_t,2>, mds::layout_stride>{dynamicSlice}) == sumOfTwo(axis0));

  // what a static extent saves: it is not stored in the view
  STATIC_REQUIRE(sizeof(mds::mdspan<double, mds::extents<size_t,2>, mds::layout_stride>) < sizeof(MultiArrayView<double,1>));
}


TEST_CASE("stridedView: a view with given strides from a given first element", "[multiarray][mdspan]")
{
  std::vector<double> buffer(40); std::iota(buffer.begin(),buffer.end(),0.);
  auto v = multiarray::stridedView(buffer.data()+3, Extents<2>{2,3}, Extents<2>{2,7});
  STATIC_REQUIRE(std::same_as<decltype(v), MultiArrayView<double,2>>);
  for (size_t i=0; i<2; ++i) for (size_t j=0; j<3; ++j) CHECK(v[i,j] == 3.+2.*double(i)+7.*double(j));
  v[1,2] = -1.;
  CHECK(buffer[3+2+14] == -1.);

  auto cv = multiarray::stridedView(std::as_const(buffer).data(), Extents<1>{4}, Extents<1>{10});
  STATIC_REQUIRE(std::same_as<decltype(cv), MultiArrayConstView<double,1>>);
  CHECK(cv[3] == 30.);
}


TEST_CASE("move preserves buffer address and view validity", "[multiarray]")
{
  auto m = iota<2>({2,3});
  const double* buf = m.dataStorage().data();
  const auto v = m.view();
  MultiArray<double,2> m2{std::move(m)};
  CHECK(m2.dataStorage().data() == buf);
  CHECK(m2.view().data_handle() == buf);
  CHECK(v.data_handle() == buf);                  // std::vector's move keeps the buffer, so the earlier view stays valid
  CHECK(v[1,2] == 5.);
  CHECK(m2[1,2] == 5.);
}


TEST_CASE("copy is deep; assignTo copies source into *this; isEqual", "[multiarray]")
{
  auto m = iota<2>({2,3});
  auto c = copy(m);
  CHECK(isEqual(c.constView(), m.constView()));
  c[0,0] = -1.;
  CHECK(m[0,0] == 0.);

  MultiArray<double,2> d{{2,3}};
  d.assignTo(m.constView());
  CHECK(isEqual(d.constView(), m.constView()));
}


TEST_CASE("assignTo and isEqual take views of any layout", "[multiarray][mdspan]")
{
  auto m = iota<3>({2,3,4});
  MultiArrayConstView<double,2> slice = mds::submdspan(m.view(), mds::full_extent, 1, mds::full_extent);  // strides {1,6}

  MultiArray<double,2> d{{2,4}};
  d.assignTo(slice);
  for (size_t i=0; i<2; ++i) for (size_t k=0; k<4; ++k) CHECK(d[i,k] == m[i,1,k]);
  CHECK(isEqual(d.view(), slice));                // contiguous against strided
  d[1,3] = -1.;
  CHECK_FALSE(isEqual(slice, d.constView()));
}


TEST_CASE("isEqual detects a single differing element; extent mismatch throws in debug — #4", "[multiarray]")
{
  auto m = iota<2>({2,3});
  auto c = copy(m);
  c[1,2] = -1.;                                    // last element in storage order
  CHECK_FALSE(isEqual(c.constView(), m.constView()));
  c[1,2] = m[1,2]; c[0,0] = -1.;                   // first element
  CHECK_FALSE(isEqual(c.constView(), m.constView()));
#ifndef NDEBUG
  auto t = iota<2>({3,2});                         // same size, transposed shape
  CHECK_THROWS_AS(isEqual(t.constView(), m.constView()), std::runtime_error);
#endif
}


TEST_CASE("concatenate std::arrays", "[multiarray]")
{
  constexpr auto r = concatenate(std::array<size_t,2>{1,2}, std::array<size_t,3>{3,4,5});
  STATIC_REQUIRE((r == std::array<size_t,5>{1,2,3,4,5}));
}


TEST_CASE("JSON round trip (double)", "[multiarray][json]")
{
  auto src = iota<2>({2,3});
  auto dst = json::value_to<MultiArray<double,2>>(json::value_from(src));
  CHECK((extentsOf(dst) == extentsOf(src)));
  CHECK(dst.dataStorage() == src.dataStorage());
}


TEST_CASE("Boost.Serialization round trip restores extents and data", "[multiarray][serialization]")
{
  auto src = iota<2>({2,3});
  std::stringstream ss{std::ios::in|std::ios::out|std::ios::binary};
  { boost::archive::binary_oarchive oa{ss}; oa << src; }
  MultiArray<double,2> dst{{1,1}};
  { boost::archive::binary_iarchive ia{ss}; ia >> dst; }
  CHECK((extentsOf(dst) == extentsOf(src)));
  CHECK(dst.dataStorage() == src.dataStorage());
}


TEST_CASE("Boost.Serialization round trip into an array of another shape restores the strides — #4", "[multiarray][serialization]")
{
  auto src = iota<3>({2,3,4});
  std::stringstream ss{std::ios::in|std::ios::out|std::ios::binary};
  { boost::archive::binary_oarchive oa{ss}; oa << src; }
  MultiArray<double,3> dst{{4,1,1}};               // strides {1,4,4} before loading
  { boost::archive::binary_iarchive ia{ss}; ia >> dst; }
  CHECK((stridesOf(dst) == stridesOf(src)));
  CHECK((stridesOf(dst.view()) == Extents<3>{1,2,6}));
  CHECK(isEqual(dst.constView(), src.constView()));   // element access through the loaded extents
}


TEST_CASE("a view taken after load() sees the loaded storage — finding F3", "[multiarray][serialization][contract]")
{
  auto src = iota<1>({4});
  std::stringstream ss{std::ios::in|std::ios::out|std::ios::binary};
  { boost::archive::binary_oarchive oa{ss}; oa << src; }
  MultiArray<double,1> dst{{1}};
  { boost::archive::binary_iarchive ia{ss}; ia >> dst; }
  CHECK(dst.view().data_handle() == dst.dataStorage().data());
  CHECK(dst.view().size() == 4);
  CHECK(dst.view()[3] == 3.);
  MultiArrayConstView<double,1> strided = dst;       // through the conversion, too
  CHECK(strided.data_handle() == dst.dataStorage().data());
  CHECK(strided[3] == 3.);
}
