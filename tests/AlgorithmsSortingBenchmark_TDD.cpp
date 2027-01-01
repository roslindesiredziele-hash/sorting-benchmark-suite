#define CATCH_CONFIG_MAIN
#include "../external/catch.hpp"
#include "../src/sorts.h"
#include <algorithm>
#include <numeric>
#include <vector>
TEST_CASE("All sorting algorithms match std::sort on adversarial and edge inputs") {
 const std::vector<std::vector<int>> cases{{},{42},{5,4,3,2,1},{1,2,3,4,5},{7,7,7,7,7},{9,-1,0,9,-1,3,3,3},std::vector<int>(2000,11)};
 for(const auto& input:cases){auto expected=input;std::sort(expected.begin(),expected.end());
 auto check=[&](auto sort){auto values=input;sort(values);REQUIRE(values==expected);};
 check([](auto& v){BubbleSort(v);});check([](auto& v){InsertionSort(v);});check([](auto& v){MergeSort(v,0,static_cast<int>(v.size())-1);});check([](auto& v){QuickSort(v,0,static_cast<int>(v.size())-1);});check([](auto& v){HeapSort(v);});check([](auto& v){ShellSort(v);});}
}
TEST_CASE("QuickSort handles large sorted and reversed inputs") {
 std::vector<int> a(100000);std::iota(a.begin(),a.end(),0);auto b=a;std::reverse(b.begin(),b.end());
 QuickSort(a,0,static_cast<int>(a.size())-1);QuickSort(b,0,static_cast<int>(b.size())-1);
 REQUIRE(std::is_sorted(a.begin(),a.end()));REQUIRE(std::is_sorted(b.begin(),b.end()));
}
