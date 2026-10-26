#pragma once

#include <new>
#include <cstring>
#include <cstdlib>
#include "Config.h"
#include "DateTime.h"
#include "StringUtil.h"

// ============================================================================
// File: Structs.h - Định nghĩa các cấu trúc dữ liệu chính cho hệ thống quản lý thư viện
// ============================================================================

struct DanhMucSach {
    char maSach[MAX_MASACH];  // Mã sách duy nhất
    int trangThai;            // 0: Cho mượn được, 1: Đã cho mượn, 2: Đã thanh lý
    char viTri[MAX_VITRI];    // Vị trí trên kệ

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

// Tạo Node Danh mục sách mới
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

// Giải phóng toàn bộ danh sách liên kết đơn Danh mục sách
inline void giaiPhongDMS(NodeDanhMucSach*& conTroDau) {
    while (conTroDau != nullptr) {
        NodeDanhMucSach* nutTam = conTroDau;
        conTroDau = conTroDau->pNext;
        delete nutTam;
    }
    conTroDau = nullptr;
}

// Đếm tổng số cuốn sách thuộc 1 đầu sách
inline int demSoLuongDMS(NodeDanhMucSach* conTroDau) {
    int soLuong = 0;
    for (NodeDanhMucSach* nutHienTai = conTroDau; nutHienTai != nullptr; nutHienTai = nutHienTai->pNext) {
        soLuong++;
    }
    return soLuong;
}

// Đếm số lượng cuốn sách hiện có thể cho mượn (trangThai == 0)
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
// 2. DANH SÁCH MƯỢN TRẢ (MUONTRA)
// ============================================================================

struct MuonTra {
    char maSach[MAX_MASACH];  // Mã sách mà độc giả đã mượn
    Date ngayMuon;            // Ngày mượn
    Date ngayTra;             // Ngày trả (rỗng nếu chưa trả)
    int trangThai;            // 0: Đang mượn, 1: Đã trả, 2: Làm mất sách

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

// Tạo Node Mượn Trả mới
inline NodeMuonTra* taoNodeMuonTra(const MuonTra& thongTinMuonTra) {
    NodeMuonTra* nutMoi = new (std::nothrow) NodeMuonTra;
    if (nutMoi != nullptr) {
        nutMoi->data = thongTinMuonTra;
        nutMoi->pNext = nullptr;
    }
    return nutMoi;
}

// Giải phóng danh sách liên kết đơn Mượn Trả
inline void giaiPhongMuonTra(NodeMuonTra*& conTroDau) {
    while (conTroDau != nullptr) {
        NodeMuonTra* nutTam = conTroDau;
        conTroDau = conTroDau->pNext;
        delete nutTam;
    }
    conTroDau = nullptr;
}

// Đếm số lượng sách độc giả hiện đang mượn (trạng thái = 0)
inline int demSachDangMuon(NodeMuonTra* conTroDau) {
    int soLuong = 0;
    for (NodeMuonTra* nutHienTai = conTroDau; nutHienTai != nullptr; nutHienTai = nutHienTai->pNext) {
        if (nutHienTai->data.trangThai == MUON_DANG_MUON) {
            soLuong++;
        }
    }
    return soLuong;
}

// Kiểm tra độc giả có sách nào đang mượn bị quá hạn (> 7 ngày) không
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
// 3. ĐẦU SÁCH
// ============================================================================

struct DauSach {
    char ISBN[MAX_ISBN];          // Mã ISBN duy nhất của đầu sách
    char tenSach[MAX_TENSACH];    // Tên sách (dùng để sắp xếp danh sách)
    int soTrang;                  // Số trang sách
    char tacGia[MAX_TACGIA];      // Tác giả
    int namXuatBan;               // Năm xuất bản
    char theLoai[MAX_THELOAI];    // Thể loại sách
    NodeDanhMucSach* dms;         // Con trỏ trỏ đến DSLK đơn các cuốn sách cụ thể
    int soLuotMuon;               // Tổng số lượt mượn sách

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
    int n;                        // Số lượng đầu sách hiện tại (0 <= n <= MAX_DAUSACH)
    DauSach* nodes[MAX_DAUSACH];  // Mảng con trỏ

    DanhSachDauSach() : n(0) {
        for (int i = 0; i < MAX_DAUSACH; ++i) {
            nodes[i] = nullptr;
        }
    }
};

// Khởi tạo danh sách đầu sách
inline void khoiTaoDanhSachDauSach(DanhSachDauSach& danhSach) {
    danhSach.n = 0;
    for (int i = 0; i < MAX_DAUSACH; ++i) {
        danhSach.nodes[i] = nullptr;
    }
}

// Cấp phát một đầu sách mới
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

// Giải phóng toàn bộ bộ nhớ của Danh sách đầu sách và các DMS liên kết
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

// Đếm tổng số bản sao và số bản sao cho mượn được của một đầu sách
inline int demSoLuongBanSao(const DauSach* dauSach) {
    return dauSach ? demSoLuongDMS(dauSach->dms) : 0;
}

inline int demSoLuongChoMuonDuoc(const DauSach* dauSach) {
    return dauSach ? demSoLuongCoTheMuon(dauSach->dms) : 0;
}


// ============================================================================
// 4. DANH SÁCH THẺ ĐỘC GIẢ
// ============================================================================

struct TheDocGia {
    int maThe;                    // Mã thẻ số nguyên sinh tự động
    char ho[MAX_HO];              // Họ và tên đệm
    char ten[MAX_TEN];            // Tên độc giả
    char phai[MAX_PHAI];          // "Nam" hoặc "Nu"
    int trangThai;                // 0: Thẻ bị khóa, 1: Thẻ hoạt động
    NodeMuonTra* dsMuonTra;       // Con trỏ trỏ đến DSLK đơn các cuốn sách mượn trả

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

// Khởi tạo Cây độc giả
inline void khoiTaoTree(TreeDocGia& nutGoc) {
    nutGoc = nullptr;
}

// Cấp phát một Node độc giả mới
inline NodeDocGia* taoNodeDocGia(const TheDocGia& theDocGia) {
    NodeDocGia* nutMoi = new (std::nothrow) NodeDocGia;
    if (nutMoi != nullptr) {
        nutMoi->data = theDocGia;
        nutMoi->pLeft = nullptr;
        nutMoi->pRight = nullptr;
    }
    return nutMoi;
}

// Giải phóng toàn bộ cây BST độc giả và danh sách mượn trả của từng độc giả
inline void giaiPhongTreeDocGia(TreeDocGia& nutGoc) {
    if (nutGoc == nullptr) return;
    giaiPhongTreeDocGia(nutGoc->pLeft);
    giaiPhongTreeDocGia(nutGoc->pRight);
    giaiPhongMuonTra(nutGoc->data.dsMuonTra);
    delete nutGoc;
    nutGoc = nullptr;
}

// Đếm tổng số lượng độc giả trong cây
inline int demSoLuongDocGia(TreeDocGia nutGoc) {
    if (nutGoc == nullptr) return 0;
    return 1 + demSoLuongDocGia(nutGoc->pLeft) + demSoLuongDocGia(nutGoc->pRight);
}

// Đếm số lượng sách độc giả hiện đang mượn
inline int demSachDangMuon(const TheDocGia& theDocGia) {
    return demSachDangMuon(theDocGia.dsMuonTra);
}

inline int demSachDangMuonDocGia(const TheDocGia& theDocGia) {
    return demSachDangMuon(theDocGia.dsMuonTra);
}


// ============================================================================
// 5. CÁC CẤU TRÚC PHỤ TRỢ
// ============================================================================

// --- 5.1 Cấu trúc mảng con trỏ độc giả tạm thời (Dùng cho sắp xếp & in ấn) ---
struct DanhSachDocGiaTam {
    int n;
    TheDocGia* nodes[MAX_DOCGIA];

    DanhSachDocGiaTam() : n(0) {}
};

// --- 5.2 Cấu trúc danh sách độc giả mượn sách quá hạn ---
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

// --- 5.3 Cấu trúc thống kê sách mượn nhiều nhất ---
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
