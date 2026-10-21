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

// 1. Hàm thêm mới độc giả (dữ liệu được truyền vào qua tham số)
//    Trả về true nếu thêm thành công; maTheOut (có thể nullptr) nhận mã thẻ vừa phát sinh.
bool nhapVaoDocGia(TreeDocGia* pRoot, const char* ho, const char* ten, const char* phai, int* maTheOut) {
    if (ho == nullptr || ten == nullptr || phai == nullptr) return false;

    // Tự động sinh mã thẻ không trùng
    int maThe = taoMaTheTuDong(*pRoot);
    if (maThe == -1) {
        return false; // Hết mã thẻ khả dụng
    }

    TheDocGia dg;
    dg.maThe = maThe;
    dg.dsMuonTra = nullptr; // Khởi tạo con trỏ mượn trả ban đầu rỗng

    // Họ
    saoChepChuoi(dg.ho, ho, MAX_HO);
    xoaKhoangTrangDauCuoi(dg.ho);
    chuanHoaHoTen(dg.ho);

    // Tên
    saoChepChuoi(dg.ten, ten, MAX_TEN);
    xoaKhoangTrangDauCuoi(dg.ten);
    chuanHoaHoTen(dg.ten);

    if (strlen(dg.ho) == 0 || strlen(dg.ten) == 0) {
        return false; // Họ và Tên không được để rỗng
    }

    // RÀNG BUỘC: Phái chỉ nhận 'Nam' hoặc 'Nu'
    saoChepChuoi(dg.phai, phai, MAX_PHAI);
    xoaKhoangTrangDauCuoi(dg.phai);
    chuanHoaHoTen(dg.phai);

    if (strcmp(dg.phai, "Nam") != 0 && strcmp(dg.phai, "Nu") != 0) {
        return false;
    }

    // RÀNG BUỘC: Thẻ mới mặc định hoạt động (1)
    dg.trangThai = THE_HOAT_DONG; // 1: Hoạt động (được mượn sách)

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
        // Đã tìm thấy nút độc giả cần xóa
        NodeDocGia* pDel = *pRoot;

        // RÀNG BUỘC: Độc giả đang mượn sách thì KHÔNG CHO XÓA
        for (NodeMuonTra* pMT = pDel->data.dsMuonTra; pMT != nullptr; pMT = pMT->pNext) {
            if (pMT->data.trangThai == MUON_DANG_MUON) {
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
//    Chuỗi rỗng ("") hoặc nullptr = giữ nguyên; trangThai < 0 = giữ nguyên.
//    trangThai hợp lệ: 0 (THE_KHOA) hoặc 1 (THE_HOAT_DONG).
bool hieuChinhDocGia(TreeDocGia root, int maThe, const char* ho, const char* ten, const char* phai, int trangThai) {
    NodeDocGia* pNode = timKiemDocGia(root, maThe);
    if (pNode == nullptr) {
        return false; // Không tìm thấy độc giả
    }

    // Kiểm tra Phái trước khi sửa bất kỳ trường nào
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

    // Hiệu chỉnh Họ
    if (ho != nullptr) {
        char tempHo[MAX_HO];
        saoChepChuoi(tempHo, ho, MAX_HO);
        xoaKhoangTrangDauCuoi(tempHo);
        if (strlen(tempHo) > 0) {
            chuanHoaHoTen(tempHo);
            saoChepChuoi(dg.ho, tempHo, MAX_HO);
        }
    }

    // Hiệu chỉnh Tên
    if (ten != nullptr) {
        char tempTen[MAX_TEN];
        saoChepChuoi(tempTen, ten, MAX_TEN);
        xoaKhoangTrangDauCuoi(tempTen);
        if (strlen(tempTen) > 0) {
            chuanHoaHoTen(tempTen);
            saoChepChuoi(dg.ten, tempTen, MAX_TEN);
        }
    }

    // Hiệu chỉnh Phái
    if (strlen(tempPhai) > 0) {
        saoChepChuoi(dg.phai, tempPhai, MAX_PHAI);
    }

    // Hiệu chỉnh Trạng thái thẻ (0: Khóa, 1: Hoạt động)
    if (trangThai == 1) dg.trangThai = THE_HOAT_DONG;
    else if (trangThai == 0) dg.trangThai = THE_KHOA;

    return true;
}

// CHỨC NĂNG B: LẤY DANH SÁCH ĐỘC GIẢ (chỉ xử lý dữ liệu, không in ra màn hình)

// B1: Duyệt LNR cây BST -> mảng tạm có thứ tự MÃ THẺ TĂNG DẦN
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

// B2: Sắp xếp mảng tạm theo TÊN + HỌ tăng dần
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
