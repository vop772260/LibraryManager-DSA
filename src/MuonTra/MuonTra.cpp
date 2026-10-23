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

// Them luot muon vao cuoi danh sach lien ket
void themMuonTraVaoCuoi(NodeMuonTra*& pHead, const MuonTra& mt) {
    NodeMuonTra* pNew = taoNodeMuonTra(mt);
    if (pNew == nullptr) return;

    if (pHead == nullptr) {
        pHead = pNew;
        return;
    }

    NodeMuonTra* p = pHead;
    while (p->pNext != nullptr) {
        p = p->pNext;
    }
    p->pNext = pNew;
}

// Kiem tra dieu kien muon sach cua doc gia
bool kiemTraDieuKienMuon(const TheDocGia& dg, const Date& ngayHienTai, char* lyDoLoi, int maxLen) {
    if (dg.trangThai == THE_KHOA) {
        if (lyDoLoi && maxLen > 0) {
            saoChepChuoi(lyDoLoi, "The doc gia dang bi KHOA, khong the muon sach!", maxLen);
        }
        return false;
    }

    if (coSachQuaHan(dg.dsMuonTra, ngayHienTai)) {
        if (lyDoLoi && maxLen > 0) {
            saoChepChuoi(lyDoLoi, "Doc gia dang giu sach qua han (> 7 ngay), khong the muon them!", maxLen);
        }
        return false;
    }

    if (demSachDangMuon(dg.dsMuonTra) >= SO_SACH_MUON_TOI_DA) {
        if (lyDoLoi && maxLen > 0) {
            saoChepChuoi(lyDoLoi, "Doc gia da muon toi da 3 cuon sach, khong the muon them!", maxLen);
        }
        return false;
    }

    return true;
}

// Thu thap doc gia muon sach qua han tu cay BST
void thuThapDocGiaQuaHan(TreeDocGia root, const DanhSachDauSach& dsDauSach, const Date& ngayHT, DanhSachQuaHan& dsQuaHan) {
    if (root == nullptr) return;

    thuThapDocGiaQuaHan(root->pLeft, dsDauSach, ngayHT, dsQuaHan);

    for (NodeMuonTra* p = root->data.dsMuonTra; p != nullptr; p = p->pNext) {
        if (p->data.trangThai == MUON_DANG_MUON) {
            int quaHan = tinhSoNgayQuaHan(p->data.ngayMuon, ngayHT);
            if (quaHan > 0 && dsQuaHan.n < MAX_DOCGIA) {
                DocGiaQuaHan& item = dsQuaHan.nodes[dsQuaHan.n++];
                item.maThe = root->data.maThe;
                snprintf(item.hoTen, sizeof(item.hoTen), "%s %s", root->data.ho, root->data.ten);
                saoChepChuoi(item.phai, root->data.phai, MAX_PHAI);
                saoChepChuoi(item.maSach, p->data.maSach, MAX_MASACH);
                layTenSachTheoMa(dsDauSach, p->data.maSach, item.tenSach, MAX_TENSACH);
                item.ngayMuon = p->data.ngayMuon;
                item.soNgayQuaHan = quaHan;
            }
        }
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
        setLoi("He thong chua co doc gia nao!");
        return false;
    }
    if (dsDauSach.n == 0) {
        setLoi("Thu vien chua co dau sach nao!");
        return false;
    }

    NodeDocGia* pNodeDG = timKiemDocGia(rootDocGia, maThe);
    if (pNodeDG == nullptr) {
        setLoi("Ma the doc gia khong ton tai!");
        return false;
    }

    TheDocGia& dg = pNodeDG->data;
    Date today = layNgayHienTai();
    if (soSanhNgay(ngayMuon, today) > 0) {
        setLoi("Ngay muon khong the lon hon ngay hien tai!");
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
        setLoi("Ma sach khong duoc de trong!");
        return false;
    }

    NodeDanhMucSach* pDMS = nullptr;
    DauSach* pDauSach = timDauSachTheoMaSach(dsDauSach, cleanMaSach, pDMS);

    if (pDauSach == nullptr || pDMS == nullptr) {
        setLoi("Ma sach khong ton tai trong thu vien!");
        return false;
    }

    if (pDMS->data.trangThai == SACH_DA_MUON) {
        setLoi("Sach nay da co doc gia khac muon!");
        return false;
    }

    if (pDMS->data.trangThai == SACH_THANH_LY) {
        setLoi("Sach nay da thanh ly, khong the cho muon!");
        return false;
    }

    // Kiem tra doc gia da dang muon cuon sach nao thuoc cung dau sach nay chua
    for (NodeMuonTra* p = dg.dsMuonTra; p != nullptr; p = p->pNext) {
        if (p->data.trangThai == MUON_DANG_MUON) {
            NodeDanhMucSach* dummyDMS = nullptr;
            DauSach* dsDangMuon = timDauSachTheoMaSach(dsDauSach, p->data.maSach, dummyDMS);
            if (dsDangMuon != nullptr && dsDangMuon == pDauSach) {
                setLoi("Doc gia dang muon 1 cuon thuoc dau sach nay roi!");
                return false;
            }
        }
    }

    // Ghi nhan muon sach vao danh sach
    MuonTra mt;
    saoChepChuoi(mt.maSach, pDMS->data.maSach, MAX_MASACH);
    mt.ngayMuon = ngayMuon;
    mt.ngayTra = Date(0, 0, 0);
    mt.trangThai = MUON_DANG_MUON;

    themMuonTraVaoCuoi(dg.dsMuonTra, mt);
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
        setLoi("He thong chua co doc gia nao!");
        return false;
    }

    NodeDocGia* pNodeDG = timKiemDocGia(rootDocGia, maThe);
    if (pNodeDG == nullptr) {
        setLoi("Ma the doc gia khong ton tai!");
        return false;
    }

    TheDocGia& dg = pNodeDG->data;
    char cleanMaSach[MAX_MASACH];
    saoChepChuoi(cleanMaSach, maSach, MAX_MASACH);
    xoaKhoangTrangDauCuoi(cleanMaSach);
    chuanHoaMa(cleanMaSach);

    NodeMuonTra* pMT = timMuonTraDangMuon(dg.dsMuonTra, cleanMaSach);
    if (pMT == nullptr) {
        setLoi("Khong tim thay sach trong danh sach dang muon cua doc gia!");
        return false;
    }

    Date today = layNgayHienTai();
    if (soSanhNgay(ngayTra, today) > 0) {
        setLoi("Ngay tra khong the lon hon ngay hien tai!");
        return false;
    }

    if (soSanhNgay(ngayTra, pMT->data.ngayMuon) < 0) {
        setLoi("Ngay tra khong the truoc ngay muon!");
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
        setLoi("He thong chua co doc gia nao!");
        return false;
    }

    NodeDocGia* pNodeDG = timKiemDocGia(rootDocGia, maThe);
    if (pNodeDG == nullptr) {
        setLoi("Ma the doc gia khong ton tai!");
        return false;
    }

    TheDocGia& dg = pNodeDG->data;
    char cleanMaSach[MAX_MASACH];
    saoChepChuoi(cleanMaSach, maSach, MAX_MASACH);
    xoaKhoangTrangDauCuoi(cleanMaSach);
    chuanHoaMa(cleanMaSach);

    NodeMuonTra* pMT = timMuonTraDangMuon(dg.dsMuonTra, cleanMaSach);
    if (pMT == nullptr) {
        setLoi("Khong tim thay sach trong danh sach dang muon cua doc gia!");
        return false;
    }

    Date today = layNgayHienTai();
    if (soSanhNgay(ngayBaoMat, today) > 0) {
        setLoi("Ngay bao mat khong the lon hon ngay hien tai!");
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
