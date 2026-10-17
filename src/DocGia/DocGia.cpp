#include "DocGia.h"
#include "../Library/Config.h"

// 1. TÌM KIẾM ĐỘC GIẢ THEO MÃ THẺ TRÊN CÂY BST

NodeDocGia* timKiemDocGia(TreeDocGia root, int maThe) {
    if (root == nullptr) return nullptr;
    if (root->data.maThe == maThe) return root;

    if (maThe < root->data.maThe) {
        return timKiemDocGia(root->pLeft, maThe);
    } else {
        return timKiemDocGia(root->pRight, maThe);
    }
}


// 2. SỐ NGUYÊN TỰ ĐỘNG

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

// 3. TỰ ĐỘNG TẠO MÃ THẺ CHƯA TỒN TẠI 

int taoMaTheTuDong(TreeDocGia root) {
    int minID = 1;
    int maxID = MAX_DOCGIA; 
    int tongSo = maxID - minID + 1;

   
    int* dsSo = sinhSoNguyenTuDong(minID, maxID);
    if (dsSo == nullptr) return -1;

    int maTheMoi = -1;
 
    for (int i = 0; i < tongSo; ++i) {
        int candidate = dsSo[i];
        if (timKiemDocGia(root, candidate) == nullptr) {
            maTheMoi = candidate;
            break;
        }
    }

    delete[] dsSo; 
    return maTheMoi;
}

// 4. THÊM NODE ĐỘC GIẢ VÀO CÂY BST

bool themDocGiaVaoCay(TreeDocGia* pRoot, NodeDocGia* p) {
    if (p == nullptr) return false;

    // Nếu cây rỗng, gán node mới làm gốc
    if (*pRoot == nullptr) {
        *pRoot = p;
        return true;
    }

    // So sánh mã thẻ để chèn vào cây con trái hoặc phải
    if (p->data.maThe < (*pRoot)->data.maThe) {
        return themDocGiaVaoCay(&((*pRoot)->pLeft), p);
    } else if (p->data.maThe > (*pRoot)->data.maThe) {
        return themDocGiaVaoCay(&((*pRoot)->pRight), p);
    }

    return false; // Trùng mã thẻ (không cho chèn)
}

