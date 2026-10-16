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

// =========================================================================
// CHỨC NĂNG A: THÊM / XÓA / HIỆU CHỈNH ĐỘC GIẢ
// =========================================================================

// Thêm một NodeDocGia vào cây BST
bool themDocGiaVaoCay(TreeDocGia* pRoot, NodeDocGia* p) {
    if (p == nullptr) return false;

    if (*pRoot == nullptr) {
        *pRoot = p;
        return true;
    }

    if (p->data.maThe < (*pRoot)->data.maThe) {
        return themDocGiaVaoCay(&((*pRoot)->pLeft), p);
    } else if (p->data.maThe > (*pRoot)->data.maThe) {
        return themDocGiaVaoCay(&((*pRoot)->pRight), p);
    }

    return false; // Trùng mã thẻ
}

// Hàm nhập thông tin và thêm độc giả mới
void nhapVaoDocGia(TreeDocGia* pRoot) {
    TheDocGia dg;
    dg.maThe = taoMaTheTuDong(*pRoot); // Tự động lấy mã không trùng từ thuật toán
    dg.dsMuonTra = nullptr;

    std::cout << "\n========================================\n";
    std::cout << "       NHAP THONG TIN DOC GIA MOI       \n";
    std::cout << "========================================\n";
    std::cout << "Ma the tu dong cap: " << dg.maThe << "\n";

    char tempHo[MAX_HO];
    char tempTen[MAX_TEN];
    char tempPhai[MAX_PHAI];

    std::cin.ignore();

    std::cout << "Nhap Ho: ";
    std::cin.getline(tempHo, MAX_HO);
    saoChepChuoi(dg.ho, tempHo, MAX_HO);

    std::cout << "Nhap Ten: ";
    std::cin.getline(tempTen, MAX_TEN);
    saoChepChuoi(dg.ten, tempTen, MAX_TEN);

    do {
        std::cout << "Nhap Phai (Nam/Nu): ";
        std::cin.getline(tempPhai, MAX_PHAI);
    } while (std::strcmp(tempPhai, "Nam") != 0 && std::strcmp(tempPhai, "Nu") != 0 && std::strcmp(tempPhai, "Nữ") != 0);
    saoChepChuoi(dg.phai, tempPhai, MAX_PHAI);

    do {
        std::cout << "Nhap Trang thai (1: Hoat dong, 0: Khoa): ";
        if (!(std::cin >> dg.trangThai)) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            dg.trangThai = -1;
        }
    } while (dg.trangThai != 0 && dg.trangThai != 1);

    NodeDocGia* pNode = taoNodeDocGia(dg);
    if (pNode != nullptr) {
        if (themDocGiaVaoCay(pRoot, pNode)) {
            std::cout << "=> Them doc gia thanh cong!\n";
        } else {
            std::cout << "=> Them doc gia that bai!\n";
            delete pNode;
        }
    }
}

// Tìm nút thế mạng cho thuật toán xóa trên BST
void timNodeTheMang(NodeDocGia** p, NodeDocGia** q) {
    if ((*q)->pLeft != nullptr) {
        timNodeTheMang(p, &((*q)->pLeft));
    } else {
        (*p)->data = (*q)->data;
        *p = *q;
        *q = (*q)->pRight;
    }
}

// Xóa độc giả theo Mã thẻ (Kiểm tra nếu đang mượn sách thì không cho xóa)
bool xoaDocGiaTheoMa(TreeDocGia* pRoot, int maThe) {
    if (*pRoot == nullptr) return false;

    if (maThe < (*pRoot)->data.maThe) {
        return xoaDocGiaTheoMa(&((*pRoot)->pLeft), maThe);
    }
    if (maThe > (*pRoot)->data.maThe) {
        return xoaDocGiaTheoMa(&((*pRoot)->pRight), maThe);
    }

    // Kiểm tra ràng buộc: Độc giả đang mượn sách thì KHÔNG được xóa
    if ((*pRoot)->data.dsMuonTra != nullptr) {
        std::cout << "\n[Loi] Doc gia dang muon/chua tra sach, khong the xoa!\n";
        return false;
    }

    NodeDocGia* p = *pRoot;
    if ((*pRoot)->pLeft == nullptr) {
        *pRoot = (*pRoot)->pRight;
    } else if ((*pRoot)->pRight == nullptr) {
        *pRoot = (*pRoot)->pLeft;
    } else {
        timNodeTheMang(&p, &((*pRoot)->pRight));
    }

    delete p;
    return true;
}

// Hiệu chỉnh thông tin độc giả (giữ nguyên mã thẻ)
bool hieuChinhDocGia(TreeDocGia root, int maThe) {
    NodeDocGia* pNode = timKiemDocGia(root, maThe);
    if (pNode == nullptr) {
        std::cout << "\n[Loi] Khong tim thay doc gia co ma the " << maThe << "!\n";
        return false;
    }

    std::cout << "\n--- HIEU CHINH THONG TIN DOC GIA (MA THE: " << maThe << ") ---\n";

    char tempHo[MAX_HO];
    char tempTen[MAX_TEN];
    char tempPhai[MAX_PHAI];

    std::cin.ignore();

    std::cout << "Nhap Ho moi: ";
    std::cin.getline(tempHo, MAX_HO);
    if (std::strlen(tempHo) > 0) {
        saoChepChuoi(pNode->data.ho, tempHo, MAX_HO);
    }

    std::cout << "Nhap Ten moi: ";
    std::cin.getline(tempTen, MAX_TEN);
    if (std::strlen(tempTen) > 0) {
        saoChepChuoi(pNode->data.ten, tempTen, MAX_TEN);
    }

    do {
        std::cout << "Nhap Phai moi (Nam/Nu): ";
        std::cin.getline(tempPhai, MAX_PHAI);
    } while (std::strcmp(tempPhai, "Nam") != 0 && std::strcmp(tempPhai, "Nu") != 0 && std::strcmp(tempPhai, "Nữ") != 0);
    saoChepChuoi(pNode->data.phai, tempPhai, MAX_PHAI);

    do {
        std::cout << "Nhap Trang thai moi (1: Hoat dong, 0: Khoa): ";
        if (!(std::cin >> pNode->data.trangThai)) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            pNode->data.trangThai = -1;
        }
    } while (pNode->data.trangThai != 0 && pNode->data.trangThai != 1);

    std::cout << "=> Hieu chinh thong tin thanh cong!\n";
    return true;
}

// =========================================================================
// CHỨC NĂNG B: IN DANH SÁCH ĐỘC GIẢ
// =========================================================================

// In thông tin 1 độc giả dạng hàng
void inMotDocGia(const TheDocGia* dg) {
    if (dg == nullptr) return;

    std::cout << "| " << std::left << std::setw(8)  << dg->maThe
              << "| " << std::left << std::setw(20) << dg->ho
              << "| " << std::left << std::setw(10) << dg->ten
              << "| " << std::left << std::setw(6)  << dg->phai
              << "| " << std::left << std::setw(12) << (dg->trangThai == 1 ? "Hoat dong" : "Khoa")
              << " |\n";
}

// B1: In danh sách độc giả theo MÃ THẺ TĂNG DẦN (Duyệt LNR)
void inDocGiaTheoMaTangDan(TreeDocGia root) {
    if (root == nullptr) return;

    inDocGiaTheoMaTangDan(root->pLeft);
    inMotDocGia(&(root->data));
    inDocGiaTheoMaTangDan(root->pRight);
}

// B2: Chuyển toàn bộ con trỏ độc giả từ cây BST sang mảng tạm
void chuyenCaySangDanhSachTam(TreeDocGia root, DanhSachDocGiaTam* dsTam) {
    if (root == nullptr || dsTam == nullptr) return;

    chuyenCaySangDanhSachTam(root->pLeft, dsTam);
    dsTam->nodes[dsTam->n++] = &(root->data);
    chuyenCaySangDanhSachTam(root->pRight, dsTam);
}

// Sắp xếp mảng tạm theo TÊN + HỌ tăng dần
void sapXepDanhSachTamTheoTenHo(DanhSachDocGiaTam* dsTam) {
    if (dsTam == nullptr || dsTam->n <= 1) return;

    for (int i = 0; i < dsTam->n - 1; i++) {
        for (int j = i + 1; j < dsTam->n; j++) {
            int cmpTen = std::strcmp(dsTam->nodes[i]->ten, dsTam->nodes[j]->ten);
            
            // So sánh Tên trước, nếu Tên bằng nhau thì so sánh Họ
            if (cmpTen > 0 || (cmpTen == 0 && std::strcmp(dsTam->nodes[i]->ho, dsTam->nodes[j]->ho) > 0)) {
                auto temp = dsTam->nodes[i];
                dsTam->nodes[i] = dsTam->nodes[j];
                dsTam->nodes[j] = temp;
            }
        }
    }
}

// B2: In danh sách độc giả theo TÊN + HỌ TĂNG DẦN
void inDocGiaTheoTenHoTangDan(TreeDocGia root) {
    if (root == nullptr) {
        std::cout << "\nDanh sach doc gia rong!\n";
        return;
    }

    DanhSachDocGiaTam dsTam;
    dsTam.n = 0;

    chuyenCaySangDanhSachTam(root, &dsTam);
    sapXepDanhSachTamTheoTenHo(&dsTam);

    std::cout << "\n=========================================================================\n";
    std::cout << "| " << std::left << std::setw(8)  << "MA THE"
              << "| " << std::left << std::setw(20) << "HO"
              << "| " << std::left << std::setw(10) << "TEN"
              << "| " << std::left << std::setw(6)  << "PHAI"
              << "| " << std::left << std::setw(12) << "TRANG THAI" << " |\n";
    std::cout << "=========================================================================\n";

    for (int i = 0; i < dsTam.n; i++) {
        inMotDocGia(dsTam.nodes[i]);
    }

    std::cout << "=========================================================================\n";
}

// Cai dat cac ham quan ly Doc Gia
