#include "sorts.h"
#include <algorithm>
bool isSorted(const std::vector<int>& v){return std::is_sorted(v.begin(),v.end());}
void BubbleSort(std::vector<int>& v){for(std::size_t i=0;i<v.size();++i){bool changed=false;for(std::size_t j=1;j<v.size()-i;++j)if(v[j-1]>v[j]){std::swap(v[j-1],v[j]);changed=true;}if(!changed)break;}}
void InsertionSort(std::vector<int>& v){for(std::size_t i=1;i<v.size();++i){int x=v[i];std::size_t j=i;while(j>0&&v[j-1]>x){v[j]=v[j-1];--j;}v[j]=x;}}
void Merge(std::vector<int>& v,int l,int m,int r){std::vector<int> t;t.reserve(static_cast<std::size_t>(r-l+1));int i=l,j=m+1;while(i<=m&&j<=r){if(v[i]<=v[j])t.push_back(v[i++]);else t.push_back(v[j++]);}while(i<=m)t.push_back(v[i++]);while(j<=r)t.push_back(v[j++]);std::copy(t.begin(),t.end(),v.begin()+l);}
void MergeSort(std::vector<int>& v,int l,int r){if(l>=r)return;int m=l+(r-l)/2;MergeSort(v,l,m);MergeSort(v,m+1,r);Merge(v,l,m,r);}
void QuickSort(std::vector<int>& v,int l,int r){while(l<r){int p=v[l+(r-l)/2],lo=l,i=l,hi=r;while(i<=hi){if(v[i]<p)std::swap(v[lo++],v[i++]);else if(v[i]>p)std::swap(v[i],v[hi--]);else ++i;}if(lo-l<r-hi){QuickSort(v,l,lo-1);l=hi+1;}else{QuickSort(v,hi+1,r);r=lo-1;}}}
void Heapify(std::vector<int>& v,int n,int i){for(;;){int largest=i,l=2*i+1,r=2*i+2;if(l<n&&v[l]>v[largest])largest=l;if(r<n&&v[r]>v[largest])largest=r;if(largest==i)return;std::swap(v[i],v[largest]);i=largest;}}
void HeapSort(std::vector<int>& v){int n=static_cast<int>(v.size());for(int i=n/2-1;i>=0;--i)Heapify(v,n,i);for(int e=n-1;e>0;--e){std::swap(v[0],v[e]);Heapify(v,e,0);}}
void ShellSort(std::vector<int>& v){for(std::size_t gap=v.size()/2;gap>0;gap/=2)for(std::size_t i=gap;i<v.size();++i){int x=v[i];std::size_t j=i;while(j>=gap&&v[j-gap]>x){v[j]=v[j-gap];j-=gap;}v[j]=x;}}
