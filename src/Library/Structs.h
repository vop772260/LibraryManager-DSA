#pragma once

#include <new>
#include <cstring>
#include <cstdlib>
#include "Config.h"
#include "DateTime.h"
#include "StringUtil.h"

// ============================================================================
// File: Structs.h - Dinh nghia cac cau truc du lieu chinh cho he thong quan ly thu vien
// ============================================================================

struct DanhMucSach {
    char maSach[MAX_MASACH];  // Ma sach duy nhat
    int trangThai;            // 0: Cho muon duoc, 1: Da cho muon, 2: Da thanh ly
    char viTri[MAX_VITRI];    // Vi tri tren ke

    DanhMucSach() {
        maSach[0] = '\0';
        trangThai = SACH_CHO_MUON;
        viTri[0] = '\0';
    }
};

struct NodeDanhMucSach {
    DanhMucSach data;
    NodeDanhMucSach* pNext;

    NodeDanhMucSach() : pNext(nullptr) {}
};

typedef NodeDanhMucSach* DanhSachDanhMucSach;

// Tao Node Danh muc sach moi
inline NodeDanhMucSach* taoNodeDanhMucSach(const DanhMucSach& dms) {
    NodeDanhMucSach* nutMoi = new (std::nothrow) NodeDanhMucSach;
    if (nutMoi != nullptr) {
        nutMoi->data = dms;
        nutMoi->pNext = nullptr;
    }
    return nutMoi;
}

inline NodeDanhMucSach* taoNodeDanhMucSach(const char* maSach, int trangThai, const char* viTri) {
    NodeDanhMucSach* nutMoi = new (std::nothrow) NodeDanhMucSach;
    if (nutMoi != nullptr) {
        saoChepChuoi(nutMoi->data.maSach, maSach, MAX_MASACH);
        nutMoi->data.trangThai = trangThai;
        saoChepChuoi(nutMoi->data.viTri, viTri, MAX_VITRI);
        nutMoi->pNext = nullptr;
    }
    return nutMoi;
}

// Giai phong toan bo danh sach lien ket don Danh muc sach
inline void giaiPhongDMS(NodeDanhMucSach*& conTroDau) {
    while (conTroDau != nullptr) {
        NodeDanhMucSach* nutTam = conTroDau;
        conTroDau = conTroDau->pNext;
        delete nutTam;
    }
    conTroDau = nullptr;
}

// Dem tong so cuon sach thuoc 1 dau sach
inline int demSoLuongDMS(NodeDanhMucSach* conTroDau) {
    int soLuong = 0;
    for (NodeDanhMucSach* nutHienTai = conTroDau; nutHienTai != nullptr; nutHienTai = nutHienTai->pNext) {
        soLuong++;
    }
    return soLuong;
}

// Dem so luong cuon sach hien co the cho muon (trangThai == 0)
inline int demSoLuongCoTheMuon(NodeDanhMucSach* conTroDau) {
    int soLuong = 0;
    for (NodeDanhMucSach* nutHienTai = conTroDau; nutHienTai != nullptr; nutHienTai = nutHienTai->pNext) {
        if (nutHienTai->data.trangThai == SACH_CHO_MUON) {
            soLuong++;
        }
    }
    return soLuong;
}


// ============================================================================
// 2. DANH SACH MUON TRA (MUONTRA)
// ============================================================================

struct MuonTra {
    char maSach[MAX_MASACH];  // Ma sach ma doc gia da muon
    Date ngayMuon;            // Ngay muon
    Date ngayTra;             // Ngay tra (rong neu chua tra)
    int trangThai;            // 0: Dang muon, 1: Da tra, 2: Lam mat sach

    MuonTra() {
        maSach[0] = '\0';
        trangThai = MUON_DANG_MUON;
    }
};

struct NodeMuonTra {
    MuonTra data;
    NodeMuonTra* pNext;

    NodeMuonTra() : pNext(nullptr) {}
};

typedef NodeMuonTra* DanhSachMuonTra;

// Tao Node Muon Tra moi
inline NodeMuonTra* taoNodeMuonTra(const MuonTra& thongTinMuonTra) {
    NodeMuonTra* nutMoi = new (std::nothrow) NodeMuonTra;
    if (nutMoi != nullptr) {
        nutMoi->data = thongTinMuonTra;
        nutMoi->pNext = nullptr;
    }
    return nutMoi;
}

// Giai phong danh sach lien ket don Muon Tra
inline void giaiPhongMuonTra(NodeMuonTra*& conTroDau) {
    while (conTroDau != nullptr) {
        NodeMuonTra* nutTam = conTroDau;
        conTroDau = conTroDau->pNext;
        delete nutTam;
    }
    conTroDau = nullptr;
}

// Dem so luong sach doc gia hien dang muon (trang thai = 0)
inline int demSachDangMuon(NodeMuonTra* conTroDau) {
    int soLuong = 0;
    for (NodeMuonTra* nutHienTai = conTroDau; nutHienTai != nullptr; nutHienTai = nutHienTai->pNext) {
        if (nutHienTai->data.trangThai == MUON_DANG_MUON) {
            soLuong++;
        }
    }
    return soLuong;
}

// Kiem tra doc gia co sach nao dang muon bi qua han (> 7 ngay) khong
inline bool coSachQuaHan(NodeMuonTra* conTroDau, const Date& ngayHienTai) {
    for (NodeMuonTra* nutHienTai = conTroDau; nutHienTai != nullptr; nutHienTai = nutHienTai->pNext) {
        if (nutHienTai->data.trangThai == MUON_DANG_MUON) {
            if (tinhSoNgayQuaHan(nutHienTai->data.ngayMuon, ngayHienTai) > 0) {
                return true;
            }
        }
    }
    return false;
}


// ============================================================================
// 3. DAU SACH
// ============================================================================

struct DauSach {
    char ISBN[MAX_ISBN];          // Ma ISBN duy nhat cua dau sach
    char tenSach[MAX_TENSACH];    // Ten sach (dung de sap xep danh sach)
    int soTrang;                  // So trang sach
    char tacGia[MAX_TACGIA];      // Tac gia
    int namXuatBan;               // Nam xuat ban
    char theLoai[MAX_THELOAI];    // The loai sach
    NodeDanhMucSach* dms;         // Con tro tro den DSLK don cac cuon sach cu the
    int soLuotMuon;               // Tong so luot muon sach

    DauSach() {
        ISBN[0] = '\0';
        tenSach[0] = '\0';
        soTrang = 0;
        tacGia[0] = '\0';
        namXuatBan = 0;
        theLoai[0] = '\0';
        dms = nullptr;
        soLuotMuon = 0;
    }
};

struct DanhSachDauSach {
    int n;                        // So luong dau sach hien tai (0 <= n <= MAX_DAUSACH)
    DauSach* nodes[MAX_DAUSACH];  // Mang con tro

    DanhSachDauSach() : n(0) {
        for (int i = 0; i < MAX_DAUSACH; ++i) {
            nodes[i] = nullptr;
        }
    }
};

// Khoi tao danh sach dau sach
inline void khoiTaoDanhSachDauSach(DanhSachDauSach& danhSach) {
    danhSach.n = 0;
    for (int i = 0; i < MAX_DAUSACH; ++i) {
        danhSach.nodes[i] = nullptr;
    }
}

// Cap phat mot dau sach moi
inline DauSach* taoDauSach(const char* isbn, const char* ten, int soTrang,
                           const char* tacGia, int namXuatBan, const char* theLoai) {
    DauSach* dauSachMoi = new (std::nothrow) DauSach;
    if (dauSachMoi != nullptr) {
        saoChepChuoi(dauSachMoi->ISBN, isbn, MAX_ISBN);
        saoChepChuoi(dauSachMoi->tenSach, ten, MAX_TENSACH);
        dauSachMoi->soTrang = soTrang;
        saoChepChuoi(dauSachMoi->tacGia, tacGia, MAX_TACGIA);
        dauSachMoi->namXuatBan = namXuatBan;
        saoChepChuoi(dauSachMoi->theLoai, theLoai, MAX_THELOAI);
        dauSachMoi->dms = nullptr;
        dauSachMoi->soLuotMuon = 0;
    }
    return dauSachMoi;
}

// Giai phong toan bo bo nho cua Danh sach dau sach va cac DMS lien ket
inline void giaiPhongDanhSachDauSach(DanhSachDauSach& danhSach) {
    for (int i = 0; i < danhSach.n; ++i) {
        if (danhSach.nodes[i] != nullptr) {
            giaiPhongDMS(danhSach.nodes[i]->dms);
            delete danhSach.nodes[i];
            danhSach.nodes[i] = nullptr;
        }
    }
    danhSach.n = 0;
}

// Dem tong so ban sao va so ban sao cho muon duoc cua mot dau sach
inline int demSoLuongBanSao(const DauSach* dauSach) {
    return dauSach ? demSoLuongDMS(dauSach->dms) : 0;
}

inline int demSoLuongChoMuonDuoc(const DauSach* dauSach) {
    return dauSach ? demSoLuongCoTheMuon(dauSach->dms) : 0;
}


// ============================================================================
// 4. DANH SACH THE DOC GIA
// ============================================================================

struct TheDocGia {
    int maThe;                    // Ma the so nguyen sinh tu dong
    char ho[MAX_HO];              // Ho va ten dem
    char ten[MAX_TEN];            // Ten doc gia
    char phai[MAX_PHAI];          // "Nam" hoac "Nu"
    int trangThai;                // 0: The bi khoa, 1: The hoat dong
    NodeMuonTra* dsMuonTra;       // Con tro tro den DSLK don cac cuon sach muon tra

    TheDocGia() {
        maThe = 0;
        ho[0] = '\0';
        ten[0] = '\0';
        saoChepChuoi(phai, "Nam", MAX_PHAI);
        trangThai = THE_HOAT_DONG;
        dsMuonTra = nullptr;
    }
};

struct NodeDocGia {
    TheDocGia data;
    NodeDocGia* pLeft;
    NodeDocGia* pRight;

    NodeDocGia() : pLeft(nullptr), pRight(nullptr) {}
};

typedef NodeDocGia* TreeDocGia;

// Khoi tao Cay doc gia
inline void khoiTaoTree(TreeDocGia& nutGoc) {
    nutGoc = nullptr;
}

// Cap phat mot Node doc gia moi
inline NodeDocGia* taoNodeDocGia(const TheDocGia& theDocGia) {
    NodeDocGia* nutMoi = new (std::nothrow) NodeDocGia;
    if (nutMoi != nullptr) {
        nutMoi->data = theDocGia;
        nutMoi->pLeft = nullptr;
        nutMoi->pRight = nullptr;
    }
    return nutMoi;
}

// Giai phong toan bo cay BST doc gia va danh sach muon tra cua tung doc gia
inline void giaiPhongTreeDocGia(TreeDocGia& nutGoc) {
    if (nutGoc == nullptr) return;
    giaiPhongTreeDocGia(nutGoc->pLeft);
    giaiPhongTreeDocGia(nutGoc->pRight);
    giaiPhongMuonTra(nutGoc->data.dsMuonTra);
    delete nutGoc;
    nutGoc = nullptr;
}

// Dem tong so luong doc gia trong cay
inline int demSoLuongDocGia(TreeDocGia nutGoc) {
    if (nutGoc == nullptr) return 0;
    return 1 + demSoLuongDocGia(nutGoc->pLeft) + demSoLuongDocGia(nutGoc->pRight);
}

// Dem so luong sach doc gia hien dang muon
inline int demSachDangMuon(const TheDocGia& theDocGia) {
    return demSachDangMuon(theDocGia.dsMuonTra);
}

inline int demSachDangMuonDocGia(const TheDocGia& theDocGia) {
    return demSachDangMuon(theDocGia.dsMuonTra);
}


// ============================================================================
// 5. CAC CAU TRUC PHU TRO
// ============================================================================

// --- 5.1 Cau truc mang con tro doc gia tam thoi (Dung cho sap xep & in an) ---
struct DanhSachDocGiaTam {
    int n;
    TheDocGia* nodes[MAX_DOCGIA];

    DanhSachDocGiaTam() : n(0) {}
};

// --- 5.2 Cau truc danh sach doc gia muon sach qua han ---
struct DocGiaQuaHan {
    int maThe;
    char hoTen[MAX_HO + MAX_TEN + 2];
    char phai[MAX_PHAI];
    char maSach[MAX_MASACH];
    char tenSach[MAX_TENSACH];
    Date ngayMuon;
    int soNgayQuaHan;
};

struct DanhSachQuaHan {
    int n;
    DocGiaQuaHan nodes[MAX_DOCGIA];

    DanhSachQuaHan() : n(0) {}
};

// --- 5.3 Cau truc thong ke sach muon nhieu nhat ---
struct ThongKeSach {
    char ISBN[MAX_ISBN];
    char tenSach[MAX_TENSACH];
    char tacGia[MAX_TACGIA];
    char theLoai[MAX_THELOAI];
    int soLuotMuon;
};

struct DanhSachThongKeSach {
    int n;
    ThongKeSach nodes[MAX_DAUSACH];

    DanhSachThongKeSach() : n(0) {}
};
