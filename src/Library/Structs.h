#pragma once

#include <iostream>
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
    NodeDanhMucSach* p = new (std::nothrow) NodeDanhMucSach;
    if (p != nullptr) {
        p->data = dms;
        p->pNext = nullptr;
    }
    return p;
}

inline NodeDanhMucSach* taoNodeDanhMucSach(const char* maSach, int trangThai, const char* viTri) {
    NodeDanhMucSach* p = new (std::nothrow) NodeDanhMucSach;
    if (p != nullptr) {
        saoChepChuoi(p->data.maSach, maSach, MAX_MASACH);
        p->data.trangThai = trangThai;
        saoChepChuoi(p->data.viTri, viTri, MAX_VITRI);
        p->pNext = nullptr;
    }
    return p;
}

// Giải phóng toàn bộ danh sách liên kết đơn Danh mục sách
inline void giaiPhongDMS(NodeDanhMucSach*& pHead) {
    while (pHead != nullptr) {
        NodeDanhMucSach* temp = pHead;
        pHead = pHead->pNext;
        delete temp;
    }
    pHead = nullptr;
}

// Đếm tổng số cuốn sách thuộc 1 đầu sách
inline int demSoLuongDMS(NodeDanhMucSach* pHead) {
    int count = 0;
    for (NodeDanhMucSach* p = pHead; p != nullptr; p = p->pNext) {
        count++;
    }
    return count;
}

// Đếm số lượng cuốn sách hiện có thể cho mượn (trangThai == 0)
inline int demSoLuongCoTheMuon(NodeDanhMucSach* pHead) {
    int count = 0;
    for (NodeDanhMucSach* p = pHead; p != nullptr; p = p->pNext) {
        if (p->data.trangThai == SACH_CHO_MUON) {
            count++;
        }
    }
    return count;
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
inline NodeMuonTra* taoNodeMuonTra(const MuonTra& mt) {
    NodeMuonTra* p = new (std::nothrow) NodeMuonTra;
    if (p != nullptr) {
        p->data = mt;
        p->pNext = nullptr;
    }
    return p;
}

inline NodeMuonTra* taoNodeMuonTra(const char* maSach, const Date& ngayMuon, const Date& ngayTra, int trangThai) {
    NodeMuonTra* p = new (std::nothrow) NodeMuonTra;
    if (p != nullptr) {
        saoChepChuoi(p->data.maSach, maSach, MAX_MASACH);
        p->data.ngayMuon = ngayMuon;
        p->data.ngayTra = ngayTra;
        p->data.trangThai = trangThai;
        p->pNext = nullptr;
    }
    return p;
}

// Giải phóng danh sách liên kết đơn Mượn Trả
inline void giaiPhongMuonTra(NodeMuonTra*& pHead) {
    while (pHead != nullptr) {
        NodeMuonTra* temp = pHead;
        pHead = pHead->pNext;
        delete temp;
    }
    pHead = nullptr;
}

// Đếm số lượng sách độc giả hiện đang mượn (trạng thái = 0)
inline int demSachDangMuon(NodeMuonTra* pHead) {
    int count = 0;
    for (NodeMuonTra* p = pHead; p != nullptr; p = p->pNext) {
        if (p->data.trangThai == MUON_DANG_MUON) {
            count++;
        }
    }
    return count;
}

// Kiểm tra độc giả có sách nào đang mượn bị quá hạn (> 7 ngày) không
inline bool coSachQuaHan(NodeMuonTra* pHead, const Date& ngayHienTai) {
    for (NodeMuonTra* p = pHead; p != nullptr; p = p->pNext) {
        if (p->data.trangThai == MUON_DANG_MUON) {
            if (tinhSoNgayQuaHan(p->data.ngayMuon, ngayHienTai) > 0) {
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
    int soLuotMuon;               // Tổng số lượt mượn (phục vụ chức năng j: In 10 sách mượn nhiều nhất)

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
inline void khoiTaoDanhSachDauSach(DanhSachDauSach& ds) {
    ds.n = 0;
    for (int i = 0; i < MAX_DAUSACH; ++i) {
        ds.nodes[i] = nullptr;
    }
}

// Cấp phát một đầu sách mới
inline DauSach* taoDauSach(const char* isbn, const char* ten, int soTrang,
                           const char* tacGia, int nxb, const char* theLoai) {
    DauSach* ds = new (std::nothrow) DauSach;
    if (ds != nullptr) {
        saoChepChuoi(ds->ISBN, isbn, MAX_ISBN);
        saoChepChuoi(ds->tenSach, ten, MAX_TENSACH);
        ds->soTrang = soTrang;
        saoChepChuoi(ds->tacGia, tacGia, MAX_TACGIA);
        ds->namXuatBan = nxb;
        saoChepChuoi(ds->theLoai, theLoai, MAX_THELOAI);
        ds->dms = nullptr;
        ds->soLuotMuon = 0;
    }
    return ds;
}

// Giải phóng toàn bộ bộ nhớ của Danh sách đầu sách và các DMS liên kết
inline void giaiPhongDanhSachDauSach(DanhSachDauSach& ds) {
    for (int i = 0; i < ds.n; ++i) {
        if (ds.nodes[i] != nullptr) {
            giaiPhongDMS(ds.nodes[i]->dms);
            delete ds.nodes[i];
            ds.nodes[i] = nullptr;
        }
    }
    ds.n = 0;
}


// ============================================================================
// 4. DANH SÁCH THẺ ĐỘC GIẢ
// ============================================================================

struct TheDocGia {
    int maThe;                    // Mã thẻ số nguyên tự động tăng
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
inline void khoiTaoTree(TreeDocGia& root) {
    root = nullptr;
}

// Cấp phát một Node độc giả mới
inline NodeDocGia* taoNodeDocGia(const TheDocGia& dg) {
    NodeDocGia* p = new (std::nothrow) NodeDocGia;
    if (p != nullptr) {
        p->data = dg;
        p->pLeft = nullptr;
        p->pRight = nullptr;
    }
    return p;
}

// Giải phóng toàn bộ cây BST độc giả và danh sách mượn trả của từng độc giả
inline void giaiPhongTreeDocGia(TreeDocGia& root) {
    if (root == nullptr) return;
    giaiPhongTreeDocGia(root->pLeft);
    giaiPhongTreeDocGia(root->pRight);
    giaiPhongMuonTra(root->data.dsMuonTra);
    delete root;
    root = nullptr;
}

// Đếm tổng số lượng độc giả trong cây
inline int demSoLuongDocGia(TreeDocGia root) {
    if (root == nullptr) return 0;
    return 1 + demSoLuongDocGia(root->pLeft) + demSoLuongDocGia(root->pRight);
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
