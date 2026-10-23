#include "DocGia.h"
#include "../Library/Config.h"
#include "../Library/StringUtil.h"
#include <cstring>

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


// 2. PHÁT SINH SỐ NGUYÊN THEO THỨ TỰ TẦNG (LEVEL-ORDER)

// Duyệt cây theo tầng và ghi nhận giá trị tại targetLevel
void sinhSoNguyenTuDongDeQuy(int low, int high, int curLevel, int targetLevel, int* danhSachSo, int& index) {
    if (low > high) {
        return;
    }

    int mid = low + (high - low) / 2;
    if (curLevel == targetLevel) {
        danhSachSo[index++] = mid;
        return;
    }

    sinhSoNguyenTuDongDeQuy(low, mid - 1, curLevel + 1, targetLevel, danhSachSo, index);
    sinhSoNguyenTuDongDeQuy(mid + 1, high, curLevel + 1, targetLevel, danhSachSo, index);
}

// Duyệt tiền thứ tự (Pre-order DFS)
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

    int targetLevel = 0;
    while (index < tongSo) {
        int prevIndex = index;
        sinhSoNguyenTuDongDeQuy(low, high, 0, targetLevel, danhSachSo, index);
        if (index == prevIndex) break;
        targetLevel++;
    }

    return danhSachSo;
}

// 3. PHÁT SINH MÃ THẺ TỰ ĐỘNG CHƯA TỒN TẠI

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

// CHỨC NĂNG A: THÊM / XÓA / HIỆU CHỈNH ĐỘC GIẢ

// 1. Hàm thêm mới độc giả (dữ liệu được truyền vào qua tham số)

bool nhapVaoDocGia(TreeDocGia* pRoot, const char* ho, const char* ten, const char* phai, int* maTheOut) {
    if (ho == nullptr || ten == nullptr || phai == nullptr) return false;

  
    int maThe = taoMaTheTuDong(*pRoot);
    if (maThe == -1) {
        return false; // Hết mã thẻ khả dụng
    }

    TheDocGia dg;
    dg.maThe = maThe;
    dg.dsMuonTra = nullptr;

    // Tách họ và tên
    if (tachHoVaTen(ho, ten, dg.ho, MAX_HO, dg.ten, MAX_TEN) != TACH_TEN_OK) {
        return false;
    }

    // Kiểm tra giới tính
    saoChepChuoi(dg.phai, phai, MAX_PHAI);
    xoaKhoangTrangDauCuoi(dg.phai);
    chuanHoaHoTen(dg.phai);

    if (strcmp(dg.phai, "Nam") != 0 && strcmp(dg.phai, "Nu") != 0) {
        return false;
    }

    // Trạng thái thẻ mặc định
    dg.trangThai = THE_HOAT_DONG;

    NodeDocGia* pNew = taoNodeDocGia(dg);
    if (pNew != nullptr && themDocGiaVaoCay(pRoot, pNew)) {
        if (maTheOut != nullptr) *maTheOut = maThe;
        return true;
    }
    return false;
}

// 2. Hàm phụ trợ tìm nút thế mạng cho thuật toán xóa nút có 2 con trên BST
void timNodeTheMang(NodeDocGia** p, NodeDocGia** q) {
    if ((*q)->pLeft != nullptr) {
        timNodeTheMang(p, &((*q)->pLeft));
    } else {
        (*p)->data = (*q)->data;
        *p = *q;
        *q = (*q)->pRight;
    }
}

// 3. Xóa độc giả theo Mã thẻ
bool xoaDocGiaTheoMa(TreeDocGia* pRoot, int maThe) {
    if (*pRoot == nullptr) return false;

    if (maThe < (*pRoot)->data.maThe) {
        return xoaDocGiaTheoMa(&((*pRoot)->pLeft), maThe);
    } else if (maThe > (*pRoot)->data.maThe) {
        return xoaDocGiaTheoMa(&((*pRoot)->pRight), maThe);
    } else {
     
        NodeDocGia* pDel = *pRoot;

       
        for (NodeMuonTra* pMT = pDel->data.dsMuonTra; pMT != nullptr; pMT = pMT->pNext) {
            if (pMT->data.trangThai == MUON_DANG_MUON) {
                return false;
            }
        }

        
        if ((*pRoot)->pLeft == nullptr) {
            *pRoot = (*pRoot)->pRight;
        } else if ((*pRoot)->pRight == nullptr) {
            *pRoot = (*pRoot)->pLeft;
        } else {
            // Nút có 2 con: Tìm node thế mạng bên nhánh phải
            timNodeTheMang(&pDel, &((*pRoot)->pRight));
        }

        giaiPhongMuonTra(pDel->data.dsMuonTra);
        delete pDel;
        return true;
    }
}

// 4. Hiệu chỉnh thông tin độc giả (Không cho sửa Mã thẻ)

bool hieuChinhDocGia(TreeDocGia root, int maThe, const char* ho, const char* ten, const char* phai, int trangThai) {
    NodeDocGia* pNode = timKiemDocGia(root, maThe);
    if (pNode == nullptr) {
        return false; // Không tìm thấy độc giả
    }

  
    char tempPhai[MAX_PHAI];
    tempPhai[0] = '\0';
    if (phai != nullptr) {
        saoChepChuoi(tempPhai, phai, MAX_PHAI);
        xoaKhoangTrangDauCuoi(tempPhai);
        if (strlen(tempPhai) > 0) {
            chuanHoaHoTen(tempPhai);
            if (strcmp(tempPhai, "Nam") != 0 && strcmp(tempPhai, "Nu") != 0) {
                return false; // Phái chỉ được nhận 'Nam' hoặc 'Nu'
            }
        }
    }

    TheDocGia& dg = pNode->data;

    // Cập nhật họ và tên
    if (ho != nullptr || ten != nullptr) {
        char tempHo[MAX_HO], tempTen[MAX_TEN];
        const char* inHo = (ho != nullptr && ho[0] != '\0') ? ho : dg.ho;
        const char* inTen = (ten != nullptr && ten[0] != '\0') ? ten : dg.ten;
        if (tachHoVaTen(inHo, inTen, tempHo, MAX_HO, tempTen, MAX_TEN) != TACH_TEN_OK) {
            return false;
        }
        saoChepChuoi(dg.ho, tempHo, MAX_HO);
        saoChepChuoi(dg.ten, tempTen, MAX_TEN);
    }

   
    if (strlen(tempPhai) > 0) {
        saoChepChuoi(dg.phai, tempPhai, MAX_PHAI);
    }

   
    if (trangThai == 1) dg.trangThai = THE_HOAT_DONG;
    else if (trangThai == 0) dg.trangThai = THE_KHOA;

    return true;
}

// CHỨC NĂNG B: LẤY DANH SÁCH ĐỘC GIẢ (Chuyển sang mảng tạm & Sắp xếp)


static void thuThapNodeSangMang(TreeDocGia root, DanhSachDocGiaTam* dsTam) {
    if (root == nullptr) return;
    thuThapNodeSangMang(root->pLeft, dsTam);
    if (dsTam->n < MAX_DOCGIA) {
        dsTam->nodes[dsTam->n++] = &(root->data);
    }
    thuThapNodeSangMang(root->pRight, dsTam);
}

void chuyenCaySangDanhSachTam(TreeDocGia root, DanhSachDocGiaTam* dsTam) {
    if (dsTam == nullptr) return;
    dsTam->n = 0;
    thuThapNodeSangMang(root, dsTam);
}

int demSoDocGia(TreeDocGia root) {
    if (root == nullptr) return 0;
    return 1 + demSoDocGia(root->pLeft) + demSoDocGia(root->pRight);
}


void sapXepDanhSachTamTheoTenHo(DanhSachDocGiaTam* dsTam) {
    if (dsTam == nullptr || dsTam->n <= 1) return;

    for (int i = 0; i < dsTam->n - 1; ++i) {
        int minIdx = i;
        for (int j = i + 1; j < dsTam->n; ++j) {
            // 1. So sánh Tên trước
            int cmpTen = soSanhKhongPhanBietHoaThuong(dsTam->nodes[j]->ten, dsTam->nodes[minIdx]->ten);
            if (cmpTen < 0) {
                minIdx = j;
            } else if (cmpTen == 0) {
                // 2. Nếu Tên bằng nhau thì so sánh Họ
                int cmpHo = soSanhKhongPhanBietHoaThuong(dsTam->nodes[j]->ho, dsTam->nodes[minIdx]->ho);
                if (cmpHo < 0) {
                    minIdx = j;
                }
            }
        }
        if (minIdx != i) {
            TheDocGia* temp = dsTam->nodes[i];
            dsTam->nodes[i] = dsTam->nodes[minIdx];
            dsTam->nodes[minIdx] = temp;
        }
    }
}
