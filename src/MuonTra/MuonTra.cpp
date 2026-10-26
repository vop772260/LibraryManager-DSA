#include "MuonTra.h"
#include "../Library/SortUtil.h"

// Tim luot muon dang muon theo ma sach
NodeMuonTra* timMuonTraDangMuon(NodeMuonTra* danhSachMuonTra, const char* maSach) {
    if (maSach == nullptr || maSach[0] == '\0') return nullptr;
    for (NodeMuonTra* nutHienTai = danhSachMuonTra; nutHienTai != nullptr; nutHienTai = nutHienTai->pNext) {
        if (nutHienTai->data.trangThai == MUON_DANG_MUON && soSanhKhongPhanBietHoaThuong(nutHienTai->data.maSach, maSach) == 0) {
            return nutHienTai;
        }
    }
    return nullptr;
}

// Them luot muon vao dau danh sach lien ket
bool themMuonTraVaoDau(NodeMuonTra*& danhSachMuonTra, const MuonTra& thongTinMuonTra) {
    NodeMuonTra* nutMoi = taoNodeMuonTra(thongTinMuonTra);
    if (nutMoi == nullptr) return false;
    nutMoi->pNext = danhSachMuonTra;
    danhSachMuonTra = nutMoi;
    return true;
}

// Kiem tra dieu kien muon sach cua doc gia
bool kiemTraDieuKienMuon(const TheDocGia& theDocGia, const Date& ngayHienTai, char* thongBaoLoi, int doDaiLoiToiDa) {
    khoiTaoThongBaoLoi(thongBaoLoi, doDaiLoiToiDa);

    if (theDocGia.trangThai == THE_KHOA) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Thẻ độc giả đang bị KHÓA, không thể mượn sách!");
        return false;
    }

    // Chan muon neu doc gia dang co sach bao mat chua giai quyet boi thuong
    for (NodeMuonTra* nutHienTai = theDocGia.dsMuonTra; nutHienTai != nullptr; nutHienTai = nutHienTai->pNext) {
        if (nutHienTai->data.trangThai == MUON_LAM_MAT) {
            ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Độc giả đang có sách báo mất chưa thanh toán bồi hoàn, không thể mượn thêm!");
            return false;
        }
    }

    if (coSachQuaHan(theDocGia.dsMuonTra, ngayHienTai)) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Độc giả đang giữ sách quá hạn (> 7 ngày), không thể mượn thêm!");
        return false;
    }

    if (demSachDangMuon(theDocGia.dsMuonTra) >= SO_SACH_MUON_TOI_DA) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Độc giả đã mượn tối đa 3 cuốn sách, không thể mượn thêm!");
        return false;
    }

    return true;
}

int layDanhSachMuonHienTai(const TheDocGia& theDocGia, MuonTra dsMuonHienTai[], int soLuongToiDa) {
    if (soLuongToiDa <= 0 || dsMuonHienTai == nullptr) return 0;
    int dem = 0;
    for (NodeMuonTra* nut = theDocGia.dsMuonTra; nut != nullptr && dem < soLuongToiDa; nut = nut->pNext) {
        if (nut->data.trangThai == MUON_DANG_MUON || nut->data.trangThai == MUON_LAM_MAT) {
            dsMuonHienTai[dem++] = nut->data;
        }
    }
    return dem;
}

int layDanhSachMaSachDangMuon(const TheDocGia& theDocGia, char dsMaSach[][MAX_MASACH], int soLuongToiDa) {
    if (soLuongToiDa <= 0 || dsMaSach == nullptr) return 0;
    int dem = 0;
    for (NodeMuonTra* nut = theDocGia.dsMuonTra; nut != nullptr && dem < soLuongToiDa; nut = nut->pNext) {
        if (nut->data.trangThai == MUON_DANG_MUON || nut->data.trangThai == MUON_LAM_MAT) {
            saoChepChuoi(dsMaSach[dem++], nut->data.maSach, MAX_MASACH);
        }
    }
    return dem;
}

bool laSachBaoMat(const TheDocGia& theDocGia, const char* maSach) {
    if (maSach == nullptr || maSach[0] == '\0') return false;
    for (NodeMuonTra* nut = theDocGia.dsMuonTra; nut != nullptr; nut = nut->pNext) {
        if (nut->data.trangThai == MUON_LAM_MAT && strcmp(nut->data.maSach, maSach) == 0) {
            return true;
        }
    }
    return false;
}

// Thu thap doc gia muon sach qua han tu cay BST (moi doc gia chi ghi nhan 1 lan voi so ngay qua han lon nhat)
void thuThapDocGiaQuaHan(TreeDocGia nutGocDocGia, const DanhSachDauSach& dsDauSach, const Date& ngayHienTai, DanhSachQuaHan& dsQuaHan) {
    dsQuaHan.n = 0;
    if (nutGocDocGia == nullptr) return;

    duyetCayDocGia(nutGocDocGia, [&](const TheDocGia& theDocGia) {
        NodeMuonTra* nutMuonTraQuaHanNhat = nullptr;
        int soNgayQuaHanLonNhat = 0;

        for (NodeMuonTra* nutHienTai = theDocGia.dsMuonTra; nutHienTai != nullptr; nutHienTai = nutHienTai->pNext) {
            if (nutHienTai->data.trangThai == MUON_DANG_MUON) {
                int soNgayQuaHan = tinhSoNgayQuaHan(nutHienTai->data.ngayMuon, ngayHienTai);
                if (soNgayQuaHan > 0 && soNgayQuaHan > soNgayQuaHanLonNhat) {
                    soNgayQuaHanLonNhat = soNgayQuaHan;
                    nutMuonTraQuaHanNhat = nutHienTai;
                }
            }
        }

        if (nutMuonTraQuaHanNhat != nullptr && dsQuaHan.n < MAX_DOCGIA) {
            DocGiaQuaHan& phanTuQuaHan = dsQuaHan.nodes[dsQuaHan.n++];
            phanTuQuaHan.maThe = theDocGia.maThe;
            snprintf(phanTuQuaHan.hoTen, sizeof(phanTuQuaHan.hoTen), "%s %s", theDocGia.ho, theDocGia.ten);
            saoChepChuoi(phanTuQuaHan.phai, theDocGia.phai, MAX_PHAI);
            saoChepChuoi(phanTuQuaHan.maSach, nutMuonTraQuaHanNhat->data.maSach, MAX_MASACH);
            phanTuQuaHan.tenSach[0] = '\0';
            if (!layTenSachTheoMa(dsDauSach, nutMuonTraQuaHanNhat->data.maSach, phanTuQuaHan.tenSach, MAX_TENSACH)) {
                saoChepChuoi(phanTuQuaHan.tenSach, "[Sách không xác định]", MAX_TENSACH);
            }
            phanTuQuaHan.ngayMuon = nutMuonTraQuaHanNhat->data.ngayMuon;
            phanTuQuaHan.soNgayQuaHan = soNgayQuaHanLonNhat;
        }
    });
}

// Doi soat dong bo du lieu muon tra: cap nhat so luot muon va trang thai cac cuon sach trong kho
void doiSoatDuLieuHeThong(TreeDocGia nutGocDocGia, DanhSachDauSach& dsDauSach) {
    khoiTaoTrangThaiKho(dsDauSach);
    duyetCayDocGia(nutGocDocGia, [&](const TheDocGia& theDocGia) {
        for (NodeMuonTra* nutMuonTra = theDocGia.dsMuonTra; nutMuonTra != nullptr; nutMuonTra = nutMuonTra->pNext) {
            tangLuotMuon(dsDauSach, nutMuonTra->data.maSach);
            if (nutMuonTra->data.trangThai == MUON_DANG_MUON) {
                muonSachTheoMa(dsDauSach, nutMuonTra->data.maSach);
            } else if (nutMuonTra->data.trangThai == MUON_LAM_MAT) {
                thanhLySachTheoMa(dsDauSach, nutMuonTra->data.maSach);
            }
        }
    });
}

// Sap xep danh sach doc gia qua han giam dan theo so ngay qua han
static int soSanhQuaHanGiamDan(const DocGiaQuaHan& a, const DocGiaQuaHan& b) {
    if (a.soNgayQuaHan > b.soNgayQuaHan) return -1;
    if (a.soNgayQuaHan < b.soNgayQuaHan) return 1;
    if (a.maThe < b.maThe) return -1;
    if (a.maThe > b.maThe) return 1;
    return 0;
}

void sapXepDocGiaQuaHanGiamDan(DanhSachQuaHan& dsQuaHan) {
    if (dsQuaHan.n <= 1) return;
    quickSort(dsQuaHan.nodes, 0, dsQuaHan.n - 1, soSanhQuaHanGiamDan);
}

// Nghiep vu: Muon sach
bool thucHienMuonSach(TreeDocGia rootDocGia, DanhSachDauSach& dsDauSach, int maThe, const char* maSach, const Date& ngayMuon, char* thongBaoLoi, int doDaiLoiToiDa) {
    khoiTaoThongBaoLoi(thongBaoLoi, doDaiLoiToiDa);

    if (rootDocGia == nullptr) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Hệ thống chưa có độc giả nào!");
        return false;
    }
    if (dsDauSach.n == 0) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Thư viện chưa có đầu sách nào!");
        return false;
    }

    NodeDocGia* nutDocGia = timKiemDocGia(rootDocGia, maThe);
    if (nutDocGia == nullptr) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Mã thẻ độc giả không tồn tại!");
        return false;
    }

    TheDocGia& theDocGia = nutDocGia->data;
    if (!laNgayHopLe(ngayMuon)) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Ngày mượn không hợp lệ theo lịch chuẩn!");
        return false;
    }
    Date ngayHienTai = layNgayHienTai();
    if (soSanhNgay(ngayMuon, ngayHienTai) > 0) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Ngày mượn không thể lớn hơn ngày hiện tại!");
        return false;
    }

    if (!kiemTraDieuKienMuon(theDocGia, ngayHienTai, thongBaoLoi, doDaiLoiToiDa)) {
        return false;
    }

    char maSachChuanHoa[MAX_MASACH];
    chuanHoaVaSaoChepMa(maSachChuanHoa, maSach, MAX_MASACH);

    if (maSachChuanHoa[0] == '\0') {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Mã sách không được để trống!");
        return false;
    }

    NodeDanhMucSach* nutDanhMucSach = nullptr;
    DauSach* dauSach = timDauSachTheoMaSach(dsDauSach, maSachChuanHoa, nutDanhMucSach);

    if (dauSach == nullptr || nutDanhMucSach == nullptr) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Mã sách không tồn tại trong thư viện!");
        return false;
    }

    if (nutDanhMucSach->data.trangThai == SACH_DA_MUON) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Sách này đã có độc giả khác mượn!");
        return false;
    }

    if (nutDanhMucSach->data.trangThai == SACH_THANH_LY) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Sách này đã thanh lý, không thể cho mượn!");
        return false;
    }

    // Kiem tra doc gia co dang muon hoac bao mat cuon sach thuoc cung dau sach khong
    for (NodeMuonTra* nutHienTai = theDocGia.dsMuonTra; nutHienTai != nullptr; nutHienTai = nutHienTai->pNext) {
        if (nutHienTai->data.trangThai == MUON_DANG_MUON || nutHienTai->data.trangThai == MUON_LAM_MAT) {
            NodeDanhMucSach* nutDanhMucPhu = nullptr;
            DauSach* dauSachDangMuon = timDauSachTheoMaSach(dsDauSach, nutHienTai->data.maSach, nutDanhMucPhu);
            if (dauSachDangMuon != nullptr && dauSachDangMuon == dauSach) {
                if (nutHienTai->data.trangThai == MUON_DANG_MUON) {
                    ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Độc giả đang mượn 1 cuốn thuộc đầu sách này rồi!");
                } else {
                    ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Độc giả đã làm mất 1 cuốn thuộc đầu sách này và chưa giải quyết bồi thường!");
                }
                return false;
            }
        }
    }

    // Ghi nhan muon sach vao danh sach (them vao dau)
    MuonTra thongTinMuonTra;
    saoChepChuoi(thongTinMuonTra.maSach, nutDanhMucSach->data.maSach, MAX_MASACH);
    thongTinMuonTra.ngayMuon = ngayMuon;
    thongTinMuonTra.ngayTra = Date(0, 0, 0);
    thongTinMuonTra.trangThai = MUON_DANG_MUON;

    if (!themMuonTraVaoDau(theDocGia.dsMuonTra, thongTinMuonTra)) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Hệ thống không đủ bộ nhớ để ghi nhận lượt mượn!");
        return false;
    }
    muonSachTheoMa(dsDauSach, maSachChuanHoa);

    return true;
}

// Nghiep vu: Tra sach
bool thucHienTraSach(TreeDocGia rootDocGia, DanhSachDauSach& dsDauSach, int maThe, const char* maSach, const Date& ngayTra, int& soNgayQuaHan, char* thongBaoLoi, int doDaiLoiToiDa) {
    khoiTaoThongBaoLoi(thongBaoLoi, doDaiLoiToiDa);

    soNgayQuaHan = 0;
    if (rootDocGia == nullptr) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Hệ thống chưa có độc giả nào!");
        return false;
    }

    NodeDocGia* nutDocGia = timKiemDocGia(rootDocGia, maThe);
    if (nutDocGia == nullptr) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Mã thẻ độc giả không tồn tại!");
        return false;
    }

    TheDocGia& theDocGia = nutDocGia->data;
    char maSachChuanHoa[MAX_MASACH];
    chuanHoaVaSaoChepMa(maSachChuanHoa, maSach, MAX_MASACH);

    NodeMuonTra* nutMuonTra = timMuonTraDangMuon(theDocGia.dsMuonTra, maSachChuanHoa);
    if (nutMuonTra == nullptr) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Không tìm thấy sách trong danh sách đang mượn của độc giả!");
        return false;
    }

    Date ngayHienTai = layNgayHienTai();
    if (!laNgayHopLe(ngayTra)) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Ngày trả không hợp lệ theo lịch chuẩn!");
        return false;
    }
    if (soSanhNgay(ngayTra, ngayHienTai) > 0) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Ngày trả không thể lớn hơn ngày hiện tại!");
        return false;
    }

    if (soSanhNgay(ngayTra, nutMuonTra->data.ngayMuon) < 0) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Ngày trả không thể trước ngày mượn!");
        return false;
    }

    nutMuonTra->data.ngayTra = ngayTra;
    nutMuonTra->data.trangThai = MUON_DA_TRA;

    traSachTheoMa(dsDauSach, maSachChuanHoa);

    soNgayQuaHan = tinhSoNgayQuaHan(nutMuonTra->data.ngayMuon, ngayTra);
    return true;
}

// Nghiep vu: Bao lam mat sach
bool thucHienBaoMatSach(TreeDocGia rootDocGia, DanhSachDauSach& dsDauSach, int maThe, const char* maSach, const Date& ngayBaoMat, char* thongBaoLoi, int doDaiLoiToiDa) {
    khoiTaoThongBaoLoi(thongBaoLoi, doDaiLoiToiDa);

    if (rootDocGia == nullptr) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Hệ thống chưa có độc giả nào!");
        return false;
    }

    NodeDocGia* nutDocGia = timKiemDocGia(rootDocGia, maThe);
    if (nutDocGia == nullptr) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Mã thẻ độc giả không tồn tại!");
        return false;
    }

    TheDocGia& theDocGia = nutDocGia->data;
    char maSachChuanHoa[MAX_MASACH];
    chuanHoaVaSaoChepMa(maSachChuanHoa, maSach, MAX_MASACH);

    NodeMuonTra* nutMuonTra = timMuonTraDangMuon(theDocGia.dsMuonTra, maSachChuanHoa);
    if (nutMuonTra == nullptr) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Không tìm thấy sách trong danh sách đang mượn của độc giả!");
        return false;
    }

    Date ngayHienTai = layNgayHienTai();
    if (!laNgayHopLe(ngayBaoMat)) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Ngày báo mất không hợp lệ theo lịch chuẩn!");
        return false;
    }
    if (soSanhNgay(ngayBaoMat, ngayHienTai) > 0) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Ngày báo mất không thể lớn hơn ngày hiện tại!");
        return false;
    }

    if (soSanhNgay(ngayBaoMat, nutMuonTra->data.ngayMuon) < 0) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Ngày báo mất không thể trước ngày mượn!");
        return false;
    }

    nutMuonTra->data.ngayTra = ngayBaoMat;
    nutMuonTra->data.trangThai = MUON_LAM_MAT;

    thanhLySachTheoMa(dsDauSach, maSachChuanHoa);

    return true;
}

// Xu ly boi thuong sach da bao mat
bool thucHienBoiThuongMatSach(TreeDocGia rootDocGia, int maThe, const char* maSach, char* thongBaoLoi, int doDaiLoiToiDa) {
    khoiTaoThongBaoLoi(thongBaoLoi, doDaiLoiToiDa);

    if (rootDocGia == nullptr) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Hệ thống chưa có độc giả nào!");
        return false;
    }

    NodeDocGia* nutDocGia = timKiemDocGia(rootDocGia, maThe);
    if (nutDocGia == nullptr) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Mã thẻ độc giả không tồn tại!");
        return false;
    }

    char maSachChuanHoa[MAX_MASACH];
    chuanHoaVaSaoChepMa(maSachChuanHoa, maSach, MAX_MASACH);

    for (NodeMuonTra* nutHienTai = nutDocGia->data.dsMuonTra; nutHienTai != nullptr; nutHienTai = nutHienTai->pNext) {
        if (nutHienTai->data.trangThai == MUON_LAM_MAT && soSanhKhongPhanBietHoaThuong(nutHienTai->data.maSach, maSachChuanHoa) == 0) {
            nutHienTai->data.trangThai = MUON_DA_TRA; // Chuyen trang thai sang da tat toan
            return true;
        }
    }

    ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Không tìm thấy cuốn sách báo mất cần bồi thường!");
    return false;
}

// Kiem tra dau sach (theo ISBN) co bat ky ban sao nao tung phat sinh lich su muon tra trong cay doc gia khong
static bool docGiaCoChuaMaSachTheoISBN(NodeMuonTra* danhSachMuonTra, const char* isbn) {
    if (danhSachMuonTra == nullptr || isbn == nullptr || isbn[0] == '\0') return false;
    int doDaiIsbn = (int)strlen(isbn);
    for (NodeMuonTra* nutHienTai = danhSachMuonTra; nutHienTai != nullptr; nutHienTai = nutHienTai->pNext) {
        const char* viTriGachNoi = strrchr(nutHienTai->data.maSach, '-');
        if (viTriGachNoi != nullptr) {
            int doDaiTienTo = (int)(viTriGachNoi - nutHienTai->data.maSach);
            if (doDaiTienTo == doDaiIsbn && strncasecmp(nutHienTai->data.maSach, isbn, doDaiIsbn) == 0) {
                return true;
            }
        } else if (strcasecmp(nutHienTai->data.maSach, isbn) == 0) {
            return true;
        }
    }
    return false;
}

bool kiemTraDauSachCoTrongLichSu(TreeDocGia nutGocDocGia, const char* isbn) {
    if (nutGocDocGia == nullptr || isbn == nullptr || isbn[0] == '\0') return false;
    bool timThay = false;
    duyetCayDocGia(nutGocDocGia, [&](const TheDocGia& theDocGia) {
        if (!timThay && docGiaCoChuaMaSachTheoISBN(theDocGia.dsMuonTra, isbn)) {
            timThay = true;
        }
    });
    return timThay;
}
