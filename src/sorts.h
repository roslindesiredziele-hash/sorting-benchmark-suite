#ifndef SORTS_H
#define SORTS_H
#include <vector>
bool isSorted(const std::vector<int>&);
void BubbleSort(std::vector<int>&);
void InsertionSort(std::vector<int>&);
void Merge(std::vector<int>&,int,int,int);
void MergeSort(std::vector<int>&,int,int);
void QuickSort(std::vector<int>&,int,int);
void Heapify(std::vector<int>&,int,int);
void HeapSort(std::vector<int>&);
void ShellSort(std::vector<int>&);
#endif
