#include "sorts.h"
#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <thread>
#include <vector>
using Clock=std::chrono::steady_clock;
using Sort=void(*)(std::vector<int>&);
constexpr unsigned seed=20261220u;
struct Algo{const char* name;Sort fn;bool quadratic;};
double quantile(const std::vector<double>& x,double p){double pos=p*(x.size()-1);auto lo=static_cast<std::size_t>(pos),hi=std::min(lo+1,x.size()-1);return x[lo]+(x[hi]-x[lo])*(pos-lo);}
std::vector<int> inputData(int n,const std::string& kind,std::mt19937& rng){
 std::vector<int> v(static_cast<std::size_t>(n));std::uniform_int_distribution<int>d(0,1000000);
 for(auto& x:v)x=kind=="duplicate-heavy"?static_cast<int>(rng()%32):d(rng);
 if(kind=="sorted"||kind=="reversed"||kind=="nearly-sorted"){std::sort(v.begin(),v.end());if(kind=="reversed")std::reverse(v.begin(),v.end());if(kind=="nearly-sorted"&&n>1){std::uniform_int_distribution<int>ix(0,n-1);for(int i=0;i<std::max(1,n/100);++i)std::swap(v[ix(rng)],v[ix(rng)]);}}
 return v;
}
int main(){
 std::ofstream out("data/data.csv");if(!out){std::cerr<<"Cannot open data/data.csv\n";return 1;}
#if defined(_WIN32)
 const char* os="Windows";
#elif defined(__APPLE__)
 const char* os="macOS";
#elif defined(__linux__)
 const char* os="Linux";
#else
 const char* os="Unknown";
#endif
#if defined(__clang__)
 const std::string compiler=std::string("Clang ")+__clang_version__;
#elif defined(__GNUC__)
 const std::string compiler=std::string("GCC ")+__VERSION__;
#elif defined(_MSC_VER)
 const std::string compiler="MSVC "+std::to_string(_MSC_VER);
#else
 const std::string compiler="Unknown";
#endif
#ifdef NDEBUG
 const char* build="Release";
#else
 const char* build="Debug";
#endif
 out<<"Seed,OS,Compiler,Build,HardwareThreads,InputSize,Distribution,Algorithm,MedianMs,Q1Ms,Q3Ms,IQRMs\n";
 const std::vector<int> sizes{1000,5000,10000,20000,50000,100000,250000,500000,1000000};
 const std::vector<std::string> kinds{"random","sorted","reversed","nearly-sorted","duplicate-heavy"};
 const std::vector<Algo> algos{{"BubbleSort",BubbleSort,true},{"InsertionSort",InsertionSort,true},{"MergeSort",[](auto&v){MergeSort(v,0,static_cast<int>(v.size())-1);},false},{"QuickSort",[](auto&v){QuickSort(v,0,static_cast<int>(v.size())-1);},false},{"HeapSort",HeapSort,false},{"ShellSort",ShellSort,false},{"std::sort",[](auto&v){std::sort(v.begin(),v.end());},false}};
 std::mt19937 rng(seed);
 for(int n:sizes)for(const auto& kind:kinds){
  auto data=inputData(n,kind,rng);auto expected=data;std::sort(expected.begin(),expected.end());
  std::vector<std::vector<double>> samples(algos.size());
  for(std::size_t a=0;a<algos.size();++a){if(algos[a].quadratic&&n>10000)continue;auto warm=data;algos[a].fn(warm);if(warm!=expected){std::cerr<<algos[a].name<<" failed correctness check\n";return 2;}}
  for(int run=0;run<9;++run)for(std::size_t step=0;step<algos.size();++step){
   const auto a=(step+static_cast<std::size_t>(run))%algos.size();if(algos[a].quadratic&&n>10000)continue;
   auto values=data;auto start=Clock::now();algos[a].fn(values);auto stop=Clock::now();
   if(values!=expected){std::cerr<<algos[a].name<<" produced incorrect output\n";return 3;}
   samples[a].push_back(std::chrono::duration<double,std::milli>(stop-start).count());
  }
  for(std::size_t a=0;a<algos.size();++a)if(!samples[a].empty()){
   auto& s=samples[a];std::sort(s.begin(),s.end());double q1=quantile(s,.25),med=quantile(s,.5),q3=quantile(s,.75);
   out<<seed<<','<<os<<",\""<<compiler<<"\","<<build<<','<<std::thread::hardware_concurrency()<<','<<n<<','<<kind<<','<<algos[a].name<<','<<std::setprecision(10)<<med<<','<<q1<<','<<q3<<','<<q3-q1<<'\n';
  }
 }
 return 0;
}
