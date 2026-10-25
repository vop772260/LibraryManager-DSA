#include "MuonTra.h"

// Tim luot muon dang muon theo ma sach
NodeMuonTra* timMuonTraDangMuon(NodeMuonTra* pHead, const char* maSach) {
    if (maSach == nullptr || maSach[0] == '\0') return nullptr;
    for (NodeMuonTra* p = pHead; p != nullptr; p = p->pNext) {
        if (p->data.trangThai == MUON_DANG_MUON && soSanhKhongPhanBietHoaThuong(p->data.maSach, maSach) == 0) {
            return p;
        }
    }
    return nullptr;
}

// Them luot muon vao dau danh sach lien ket
void themMuonTraVaoDau(NodeMuonTra*& pHead, const MuonTra& mt) {
    NodeMuonTra* pNew = taoNodeMuonTra(mt);
    if (pNew == nullptr) return;
    pNew->pNext = pHead;
    pHead = pNew;
}

// Kiem tra dieu kien muon sach cua doc gia
bool kiemTraDieuKienMuon(const TheDocGia& dg, const Date& ngayHienTai, char* lyDoLoi, int maxLen) {
    if (dg.trangThai == THE_KHOA) {
        if (lyDoLoi && maxLen > 0) {
            saoChepChuoi(lyDoLoi, "Thẻ độc giả đang bị KHÓA, không thể mượn sách!", maxLen);
        }
        return false;
    }

    if (coSachQuaHan(dg.dsMuonTra, ngayHienTai)) {
        if (lyDoLoi && maxLen > 0) {
            saoChepChuoi(lyDoLoi, "Độc giả đang giữ sách quá hạn (> 7 ngày), không thể mượn thêm!", maxLen);
        }
        return false;
    }

    if (demSachDangMuon(dg.dsMuonTra) >= SO_SACH_MUON_TOI_DA) {
        if (lyDoLoi && maxLen > 0) {
            saoChepChuoi(lyDoLoi, "Độc giả đã mượn tối đa 3 cuốn sách, không thể mượn thêm!", maxLen);
        }
        return false;
    }

    return true;
}

// Thu thap doc gia muon sach qua han tu cay BST (moi doc gia chi ghi nhan 1 lan voi so ngay qua han lon nhat)
void thuThapDocGiaQuaHan(TreeDocGia root, const DanhSachDauSach& dsDauSach, const Date& ngayHT, DanhSachQuaHan& dsQuaHan) {
    if (root == nullptr) return;

    thuThapDocGiaQuaHan(root->pLeft, dsDauSach, ngayHT, dsQuaHan);

    NodeMuonTra* pMaxQuaHan = nullptr;
    int maxQuaHan = 0;

    for (NodeMuonTra* p = root->data.dsMuonTra; p != nullptr; p = p->pNext) {
        if (p->data.trangThai == MUON_DANG_MUON) {
            int quaHan = tinhSoNgayQuaHan(p->data.ngayMuon, ngayHT);
            if (quaHan > 0 && quaHan > maxQuaHan) {
                maxQuaHan = quaHan;
                pMaxQuaHan = p;
            }
        }
    }

    if (pMaxQuaHan != nullptr && dsQuaHan.n < MAX_DOCGIA) {
        DocGiaQuaHan& item = dsQuaHan.nodes[dsQuaHan.n++];
        item.maThe = root->data.maThe;
        snprintf(item.hoTen, sizeof(item.hoTen), "%s %s", root->data.ho, root->data.ten);
        saoChepChuoi(item.phai, root->data.phai, MAX_PHAI);
        saoChepChuoi(item.maSach, pMaxQuaHan->data.maSach, MAX_MASACH);
        layTenSachTheoMa(dsDauSach, pMaxQuaHan->data.maSach, item.tenSach, MAX_TENSACH);
        item.ngayMuon = pMaxQuaHan->data.ngayMuon;
        item.soNgayQuaHan = maxQuaHan;
    }

    thuThapDocGiaQuaHan(root->pRight, dsDauSach, ngayHT, dsQuaHan);
}

// Sap xep danh sach doc gia qua han giam dan theo so ngay qua han
void sapXepDocGiaQuaHanGiamDan(DanhSachQuaHan& dsQuaHan) {
    for (int i = 0; i < dsQuaHan.n - 1; ++i) {
        int maxIdx = i;
        for (int j = i + 1; j < dsQuaHan.n; ++j) {
            if (dsQuaHan.nodes[j].soNgayQuaHan > dsQuaHan.nodes[maxIdx].soNgayQuaHan) {
                maxIdx = j;
            } else if (dsQuaHan.nodes[j].soNgayQuaHan == dsQuaHan.nodes[maxIdx].soNgayQuaHan) {
                if (dsQuaHan.nodes[j].maThe < dsQuaHan.nodes[maxIdx].maThe) {
                    maxIdx = j;
                }
            }
        }
        if (maxIdx != i) {
            DocGiaQuaHan temp = dsQuaHan.nodes[i];
            dsQuaHan.nodes[i] = dsQuaHan.nodes[maxIdx];
            dsQuaHan.nodes[maxIdx] = temp;
        }
    }
}

// Nghiep vu: Muon sach
bool thucHienMuonSach(TreeDocGia rootDocGia, DanhSachDauSach& dsDauSach, int maThe, const char* maSach, const Date& ngayMuon, char* thongBaoLoi, int maxLen) {
    auto setLoi = [&](const char* msg) {
        if (thongBaoLoi && maxLen > 0) saoChepChuoi(thongBaoLoi, msg, maxLen);
    };

    if (rootDocGia == nullptr) {
        setLoi("Hệ thống chưa có độc giả nào!");
        return false;
    }
    if (dsDauSach.n == 0) {
        setLoi("Thư viện chưa có đầu sách nào!");
        return false;
    }

    NodeDocGia* pNodeDG = timKiemDocGia(rootDocGia, maThe);
    if (pNodeDG == nullptr) {
        setLoi("Mã thẻ độc giả không tồn tại!");
        return false;
    }

    TheDocGia& dg = pNodeDG->data;
    Date today = layNgayHienTai();
    if (soSanhNgay(ngayMuon, today) > 0) {
        setLoi("Ngày mượn không thể lớn hơn ngày hiện tại!");
        return false;
    }

    if (!kiemTraDieuKienMuon(dg, ngayMuon, thongBaoLoi, maxLen)) {
        return false;
    }

    char cleanMaSach[MAX_MASACH];
    saoChepChuoi(cleanMaSach, maSach, MAX_MASACH);
    xoaKhoangTrangDauCuoi(cleanMaSach);
    chuanHoaMa(cleanMaSach);

    if (cleanMaSach[0] == '\0') {
        setLoi("Mã sách không được để trống!");
        return false;
    }

    NodeDanhMucSach* pDMS = nullptr;
    DauSach* pDauSach = timDauSachTheoMaSach(dsDauSach, cleanMaSach, pDMS);

    if (pDauSach == nullptr || pDMS == nullptr) {
        setLoi("Mã sách không tồn tại trong thư viện!");
        return false;
    }

    if (pDMS->data.trangThai == SACH_DA_MUON) {
        setLoi("Sách này đã có độc giả khác mượn!");
        return false;
    }

    if (pDMS->data.trangThai == SACH_THANH_LY) {
        setLoi("Sách này đã thanh lý, không thể cho mượn!");
        return false;
    }

    // Kiem tra doc gia da dang muon cuon sach nao thuoc cung dau sach nay chua
    for (NodeMuonTra* p = dg.dsMuonTra; p != nullptr; p = p->pNext) {
        if (p->data.trangThai == MUON_DANG_MUON) {
            NodeDanhMucSach* dummyDMS = nullptr;
            DauSach* dsDangMuon = timDauSachTheoMaSach(dsDauSach, p->data.maSach, dummyDMS);
            if (dsDangMuon != nullptr && dsDangMuon == pDauSach) {
                setLoi("Độc giả đang mượn 1 cuốn thuộc đầu sách này rồi!");
                return false;
            }
        }
    }

    // Ghi nhan muon sach vao danh sach (them vao dau)
    MuonTra mt;
    saoChepChuoi(mt.maSach, pDMS->data.maSach, MAX_MASACH);
    mt.ngayMuon = ngayMuon;
    mt.ngayTra = Date(0, 0, 0);
    mt.trangThai = MUON_DANG_MUON;

    themMuonTraVaoDau(dg.dsMuonTra, mt);
    pDMS->data.trangThai = SACH_DA_MUON;
    pDauSach->soLuotMuon++;

    return true;
}

// Nghiep vu: Tra sach
bool thucHienTraSach(TreeDocGia rootDocGia, DanhSachDauSach& dsDauSach, int maThe, const char* maSach, const Date& ngayTra, int& quaHan, char* thongBaoLoi, int maxLen) {
    auto setLoi = [&](const char* msg) {
        if (thongBaoLoi && maxLen > 0) saoChepChuoi(thongBaoLoi, msg, maxLen);
    };

    quaHan = 0;
    if (rootDocGia == nullptr) {
        setLoi("Hệ thống chưa có độc giả nào!");
        return false;
    }

    NodeDocGia* pNodeDG = timKiemDocGia(rootDocGia, maThe);
    if (pNodeDG == nullptr) {
        setLoi("Mã thẻ độc giả không tồn tại!");
        return false;
    }

    TheDocGia& dg = pNodeDG->data;
    char cleanMaSach[MAX_MASACH];
    saoChepChuoi(cleanMaSach, maSach, MAX_MASACH);
    xoaKhoangTrangDauCuoi(cleanMaSach);
    chuanHoaMa(cleanMaSach);

    NodeMuonTra* pMT = timMuonTraDangMuon(dg.dsMuonTra, cleanMaSach);
    if (pMT == nullptr) {
        setLoi("Không tìm thấy sách trong danh sách đang mượn của độc giả!");
        return false;
    }

    Date today = layNgayHienTai();
    if (soSanhNgay(ngayTra, today) > 0) {
        setLoi("Ngày trả không thể lớn hơn ngày hiện tại!");
        return false;
    }

    if (soSanhNgay(ngayTra, pMT->data.ngayMuon) < 0) {
        setLoi("Ngày trả không thể trước ngày mượn!");
        return false;
    }

    pMT->data.ngayTra = ngayTra;
    pMT->data.trangThai = MUON_DA_TRA;

    NodeDanhMucSach* pDMS = nullptr;
    timDauSachTheoMaSach(dsDauSach, pMT->data.maSach, pDMS);
    if (pDMS != nullptr) {
        pDMS->data.trangThai = SACH_CHO_MUON;
    }

    quaHan = tinhSoNgayQuaHan(pMT->data.ngayMuon, ngayTra);
    return true;
}

// Nghiep vu: Bao lam mat sach
bool thucHienBaoMatSach(TreeDocGia rootDocGia, DanhSachDauSach& dsDauSach, int maThe, const char* maSach, const Date& ngayBaoMat, char* thongBaoLoi, int maxLen) {
    auto setLoi = [&](const char* msg) {
        if (thongBaoLoi && maxLen > 0) saoChepChuoi(thongBaoLoi, msg, maxLen);
    };

    if (rootDocGia == nullptr) {
        setLoi("Hệ thống chưa có độc giả nào!");
        return false;
    }

    NodeDocGia* pNodeDG = timKiemDocGia(rootDocGia, maThe);
    if (pNodeDG == nullptr) {
        setLoi("Mã thẻ độc giả không tồn tại!");
        return false;
    }

    TheDocGia& dg = pNodeDG->data;
    char cleanMaSach[MAX_MASACH];
    saoChepChuoi(cleanMaSach, maSach, MAX_MASACH);
    xoaKhoangTrangDauCuoi(cleanMaSach);
    chuanHoaMa(cleanMaSach);

    NodeMuonTra* pMT = timMuonTraDangMuon(dg.dsMuonTra, cleanMaSach);
    if (pMT == nullptr) {
        setLoi("Không tìm thấy sách trong danh sách đang mượn của độc giả!");
        return false;
    }

    Date today = layNgayHienTai();
    if (soSanhNgay(ngayBaoMat, today) > 0) {
        setLoi("Ngày báo mất không thể lớn hơn ngày hiện tại!");
        return false;
    }

    pMT->data.ngayTra = ngayBaoMat;
    pMT->data.trangThai = MUON_LAM_MAT;

    NodeDanhMucSach* pDMS = nullptr;
    timDauSachTheoMaSach(dsDauSach, pMT->data.maSach, pDMS);
    if (pDMS != nullptr) {
        pDMS->data.trangThai = SACH_THANH_LY;
    }

    return true;
}
