#pragma once
#ifndef SORT_UTIL_H
#define SORT_UTIL_H

// ============================================================================
// File: SortUtil.h - Cac thuat toan sap xep va tim kiem kinh dien trong DSA
// ============================================================================

// Hoan vi 2 phan tu
template <typename T>
inline void hoanVi(T& a, T& b) {
    T tam = a;
    a = b;
    b = tam;
}

// Thuat toan QuickSort (phan hoach Hoare voi phan tu chot o giua)
// Do phuc tap trung binh: O(N log N), bo nho de quy: O(log N)
// soSanh(a, b): tra ve < 0 neu a < b, > 0 neu a > b, 0 neu a == b
template <typename T, typename SoSanhFunc>
void quickSort(T* mang, int chiSoDau, int chiSoCuoi, SoSanhFunc soSanh) {
    if (chiSoDau >= chiSoCuoi) return;

    T chot = mang[chiSoDau + (chiSoCuoi - chiSoDau) / 2];
    int i = chiSoDau;
    int j = chiSoCuoi;

    while (i <= j) {
        while (soSanh(mang[i], chot) < 0) {
            i++;
        }
        while (soSanh(mang[j], chot) > 0) {
            j--;
        }
        if (i <= j) {
            hoanVi(mang[i], mang[j]);
            i++;
            j--;
        }
    }

    if (chiSoDau < j) quickSort(mang, chiSoDau, j, soSanh);
    if (i < chiSoCuoi) quickSort(mang, i, chiSoCuoi, soSanh);
}

// Thuat toan Binary Search (tim kiem nhi phan tren mang co thu tu)
// Do phuc tap: O(log N)
// Tra ve chi so phan tu trong doan [0, n - 1], hoac -1 neu khong tim thay
template <typename T, typename Key, typename SoSanhFunc>
int binarySearch(const T* mang, int n, const Key& khoa, SoSanhFunc soSanh) {
    int left = 0;
    int right = n - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        int cmp = soSanh(mang[mid], khoa);
        if (cmp == 0) return mid;
        if (cmp < 0) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

#endif // SORT_UTIL_H
