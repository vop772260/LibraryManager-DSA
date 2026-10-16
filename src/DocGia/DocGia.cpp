#include "DocGia.h"
#include "DocGia.h"
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdio>

// =========================================================================
// HÀM TÌM KIẾM & TỰ ĐỘNG TẠO MÃ THẺ
// =========================================================================

// Tìm kiếm độc giả theo Mã thẻ (BST)
NodeDocGia* timKiemDocGia(TreeDocGia root, int maThe) {
    if (root == nullptr || root->data.maThe == maThe) {
        return root;
    }
    if (maThe < root->data.maThe) {
        return timKiemDocGia(root->pLeft, maThe);
    }
    return timKiemDocGia(root->pRight, maThe);
}

// -------------------------------------------------------------------------
// THUẬT TOÁN SỐ NGUYÊN TỰ ĐỘNG
// -------------------------------------------------------------------------
void sinhSoNguyenTuDongDeQuy(int low, int high, int* danhSachSo, int& index) {
    if (low > high) {
        return;
    }
    
    int mid = low + (high - low) / 2;
    danhSachSo[index++] = mid;
    
    sinhSoNguyenTuDongDeQuy(low, mid - 1, danhSachSo, index);
    sinhSoNguyenTuDongDeQuy(mid + 1, high, danhSachSo, index);
}

int* sinhSoNguyenTuDong(int low, int high) {
    int tongSo = high - low + 1;
    if (tongSo <= 0) return nullptr;

    int* danhSachSo = new int[tongSo];
    int index = 0;
    sinhSoNguyenTuDongDeQuy(low, high, danhSachSo, index);
    
    return danhSachSo;
}
// -------------------------------------------------------------------------

// Tự động sinh mã thẻ không trùng sử dụng mảng sinh số tự động ở trên
int taoMaTheTuDong(TreeDocGia root) {
    int low = 1, high = 10000;
    int tongSo = high - low + 1;
    
    int* ds = sinhSoNguyenTuDong(low, high);
    if (ds == nullptr) return 1;

    int maChon = 1;
    for (int i = 0; i < tongSo; i++) {
        // Chọn mã đầu tiên trong danh sách chưa tồn tại trên Cây BST
        if (timKiemDocGia(root, ds[i]) == nullptr) {
            maChon = ds[i];
            break;
        }
    }

    delete[] ds; // Giải phóng bộ nhớ mảng sau khi sinh mã thành công
    return maChon;
}


