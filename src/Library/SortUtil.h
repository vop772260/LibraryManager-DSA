#pragma once
#ifndef SORT_UTIL_H
#define SORT_UTIL_H

// ============================================================================
// File: SortUtil.h - Các thuật toán sắp xếp và tìm kiếm kinh điển trong DSA
// ============================================================================

// Hoán vị 2 phần tử
template <typename T>
inline void hoanVi(T& a, T& b) {
    T tam = a;
    a = b;
    b = tam;
}

// Thuật toán QuickSort (phân hoạch Hoare với phần tử chốt ở giữa)
// Độ phức tạp trung bình: O(N log N), bộ nhớ đệ quy: O(log N)
// soSanh(a, b): trả về < 0 nếu a < b, > 0 nếu a > b, 0 nếu a == b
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

// Thuật toán Binary Search (tìm kiếm nhị phân trên mảng có thứ tự)
// Độ phức tạp: O(log N)
// Trả về chỉ số phần tử trong đoạn [0, n - 1], hoặc -1 nếu không tìm thấy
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
