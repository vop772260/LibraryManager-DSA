#include "DocGia.h"
#include "../Library/Config.h"
#include "../Library/StringUtil.h"
#include "../UI/UI.h"
#include <iostream>
#include <iomanip>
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

// CHỨC NĂNG A: THÊM / XÓA / HIỆU CHỈNH ĐỘC GIẢ


// 1. Hàm nhập và thêm mới độc giả
void nhapVaoDocGia(TreeDocGia* pRoot) {
    inTieuDeTrang("THEM DOC GIA MOI");

    // Tự động sinh mã thẻ không trùng
    int maThe = taoMaTheTuDong(*pRoot);
    if (maThe == -1) {
        baoLoi("He thong da het ma the kha dung!");
        return;
    }

    TheDocGia dg;
    dg.maThe = maThe;
    dg.dsMuonTra = nullptr; // Khởi tạo con trỏ mượn trả ban đầu rỗng

    SetColor(MAU_TIEU_DE);
    std::cout << "  -> Ma the tu dong phat sinh: " << dg.maThe << "\n\n";
    ResetColor();

    // Nhập Họ
    std::cout << ">> Nhap Ho: ";
    std::cin.getline(dg.ho, MAX_HO);
    xoaKhoangTrangDauCuoi(dg.ho);
    chuanHoaHoTen(dg.ho);

    // Nhập Tên
    std::cout << ">> Nhap Ten: ";
    std::cin.getline(dg.ten, MAX_TEN);
    xoaKhoangTrangDauCuoi(dg.ten);
    chuanHoaHoTen(dg.ten);

    if (strlen(dg.ho) == 0 || strlen(dg.ten) == 0) {
        baoLoi("Ho va Ten khong duoc de rong!");
        return;
    }

    // RÀNG BUỘC: Phái chỉ nhận 'Nam' hoặc 'Nu'
    while (true) {
        std::cout << ">> Nhap Phai (Nam/Nu): ";
        std::cin.getline(dg.phai, MAX_PHAI);
        xoaKhoangTrangDauCuoi(dg.phai);
        chuanHoaHoTen(dg.phai);

        if (strcmp(dg.phai, "Nam") == 0 || strcmp(dg.phai, "Nu") == 0) {
            break;
        }
        baoCanhBao("Phai chi duoc nhan 'Nam' hoac 'Nu'. Vui long nhap lai!");
    }

    // RÀNG BUỘC: Thẻ mới mặc định hoạt động (1)
    dg.trangThai = THE_HOAT_DONG; // 1: Hoạt động (được mượn sách)

    NodeDocGia* pNew = taoNodeDocGia(dg);
    if (pNew != nullptr && themDocGiaVaoCay(pRoot, pNew)) {
        baoThanhCong("Them doc gia thanh cong!");
    } else {
        baoLoi("Khong thể tao node doc gia moi!");
    }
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
        // Đã tìm thấy nút độc giả cần xóa
        NodeDocGia* pDel = *pRoot;

        // RÀNG BUỘC: Độc giả đang mượn sách thì KHÔNG CHO XÓA
        for (NodeMuonTra* pMT = pDel->data.dsMuonTra; pMT != nullptr; pMT = pMT->pNext) {
            if (pMT->data.trangThai == MUON_DANG_MUON) {
                baoLoi("Doc gia dang muon sach, khong the xoa!");
                return false;
            }
        }

        // Tiến hành xóa nút khỏi cây BST
        if ((*pRoot)->pLeft == nullptr) {
            *pRoot = (*pRoot)->pRight;
        } else if ((*pRoot)->pRight == nullptr) {
            *pRoot = (*pRoot)->pLeft;
        } else {
            // Nút có 2 con: Tìm node thế mạng bên nhánh phải
            timNodeTheMang(&pDel, &((*pRoot)->pRight));
        }

        delete pDel;
        return true;
    }
}

// 4. Hiệu chỉnh thông tin độc giả (Không cho sửa Mã thẻ)
bool hieuChinhDocGia(TreeDocGia root, int maThe) {
    NodeDocGia* pNode = timKiemDocGia(root, maThe);
    if (pNode == nullptr) {
        baoLoi("Khong tim thay doc gia co ma the nay!");
        return false;
    }

    TheDocGia& dg = pNode->data;
    std::cout << "\n--- THONG TIN HIEN TAI ---";
    std::cout << "\nMa the: " << dg.maThe;
    std::cout << "\nHo: " << dg.ho;
    std::cout << "\nTen: " << dg.ten;
    std::cout << "\nPhai: " << dg.phai;
    std::cout << "\nTrang thai: " << (dg.trangThai == THE_HOAT_DONG ? "Hoat dong (1)" : "Bi khoa (0)") << "\n\n";

    // Hiệu chỉnh Họ
    std::cout << ">> Nhap Ho moi (Enter de giu nguyen): ";
    char tempHo[MAX_HO];
    std::cin.getline(tempHo, MAX_HO);
    xoaKhoangTrangDauCuoi(tempHo);
    if (strlen(tempHo) > 0) {
        chuanHoaHoTen(tempHo);
        saoChepChuoi(dg.ho, tempHo, MAX_HO);
    }

    // Hiệu chỉnh Tên
    std::cout << ">> Nhap Ten moi (Enter de giu nguyen): ";
    char tempTen[MAX_TEN];
    std::cin.getline(tempTen, MAX_TEN);
    xoaKhoangTrangDauCuoi(tempTen);
    if (strlen(tempTen) > 0) {
        chuanHoaHoTen(tempTen);
        saoChepChuoi(dg.ten, tempTen, MAX_TEN);
    }

    // Hiệu chỉnh Phái
    while (true) {
        std::cout << ">> Nhap Phai moi (Nam/Nu, Enter de giu nguyen): ";
        char tempPhai[MAX_PHAI];
        std::cin.getline(tempPhai, MAX_PHAI);
        xoaKhoangTrangDauCuoi(tempPhai);
        if (strlen(tempPhai) == 0) break;

        chuanHoaHoTen(tempPhai);
        if (strcmp(tempPhai, "Nam") == 0 || strcmp(tempPhai, "Nu") == 0) {
            saoChepChuoi(dg.phai, tempPhai, MAX_PHAI);
            break;
        }
        baoCanhBao("Phai chi duoc nhan 'Nam' hoac 'Nu'.");
    }

    // Hiệu chỉnh Trạng thái thẻ (0: Khóa, 1: Hoạt động)
    std::cout << ">> Nhap Trang thai moi (1: Hoat dong, 0: Khoa, Enter de giu nguyen): ";
    char tempTT[10];
    std::cin.getline(tempTT, sizeof(tempTT));
    xoaKhoangTrangDauCuoi(tempTT);
    if (strlen(tempTT) > 0) {
        if (tempTT[0] == '1') dg.trangThai = THE_HOAT_DONG;
        else if (tempTT[0] == '0') dg.trangThai = THE_KHOA;
    }

    baoThanhCong("Hieu chinh thong tin doc gia thanh cong!");
    return true;
}



// CHỨC NĂNG B: IN DANH SÁCH ĐỘC GIẢ


// In thông tin 1 độc giả dưới dạng dòng bảng
void inMotDocGia(const TheDocGia* dg) {
    if (dg == nullptr) return;

    SetColor(MAU_BORDER);  std::cout << "| "; ResetColor();
    SetColor(MAU_VAN_BAN); std::cout << std::setw(8) << std::right << dg->maThe; ResetColor();
    SetColor(MAU_BORDER);  std::cout << " | "; ResetColor();
    SetColor(MAU_VAN_BAN); std::cout << std::setw(18) << std::left << dg->ho; ResetColor();
    SetColor(MAU_BORDER);  std::cout << " | "; ResetColor();
    SetColor(MAU_VAN_BAN); std::cout << std::setw(10) << std::left << dg->ten; ResetColor();
    SetColor(MAU_BORDER);  std::cout << " | "; ResetColor();
    SetColor(MAU_VAN_BAN); std::cout << std::setw(6) << std::left << dg->phai; ResetColor();
    SetColor(MAU_BORDER);  std::cout << " | "; ResetColor();
    
    if (dg->trangThai == THE_HOAT_DONG) {
        SetColor(10); // Màu xanh
        std::cout << std::setw(12) << std::left << "Hoat dong";
    } else {
        SetColor(12); // Màu đỏ
        std::cout << std::setw(12) << std::left << "Bi khoa";
    }
    ResetColor();
    SetColor(MAU_BORDER);  std::cout << " |\n"; ResetColor();
}

// B1: In danh sách độc giả theo MÃ THẺ TĂNG DẦN (Duyệt LNR)
static void inLNR(TreeDocGia root) {
    if (root == nullptr) return;
    inLNR(root->pLeft);
    inMotDocGia(&(root->data));
    inLNR(root->pRight);
}

void inDocGiaTheoMaTangDan(TreeDocGia root) {
    inTieuDeTrang("DANH SACH DOC GIA THEO MA TANG DAN");
    if (root == nullptr) {
        baoCanhBao("Danh sach doc gia dang rong!");
        return;
    }

    inVienBangDocGia();
    inLNR(root);
    inVienBangDocGia();
}

// B2: Chuyển cây BST sang mảng tạm để sắp xếp theo Tên + Họ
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

// Sắp xếp mảng tạm theo TÊN + HỌ tăng dần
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
            const TheDocGia* temp = dsTam->nodes[i];
            dsTam->nodes[i] = dsTam->nodes[minIdx];
            dsTam->nodes[minIdx] = temp;
        }
    }
}

// B2: In danh sách độc giả theo TÊN + HỌ TĂNG DẦN
void inDocGiaTheoTenHoTangDan(TreeDocGia root) {
    inTieuDeTrang("DANH SACH DOC GIA THEO TEN HO TANG DAN");
    if (root == nullptr) {
        baoCanhBao("Danh sach doc gia dang rong!");
        return;
    }

    DanhSachDocGiaTam* dsTam = new DanhSachDocGiaTam();
    chuyenCaySangDanhSachTam(root, dsTam);
    sapXepDanhSachTamTheoTenHo(dsTam);

    inVienBangDocGia();
    for (int i = 0; i < dsTam->n; ++i) {
        inMotDocGia(dsTam->nodes[i]);
    }
    inVienBangDocGia();

    delete dsTam; // Giải phóng bộ nhớ mảng tạm
}

