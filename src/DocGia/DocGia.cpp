#include "DocGia.h"
#include "../Library/SortUtil.h"

// 1. TÌM KIẾM ĐỘC GIẢ THEO MÃ THẺ TRÊN CÂY BST

NodeDocGia* timKiemDocGia(TreeDocGia nutGoc, int maTheCanTim) {
    if (nutGoc == nullptr) return nullptr;
    if (nutGoc->data.maThe == maTheCanTim) return nutGoc;

    if (maTheCanTim < nutGoc->data.maThe) {
        return timKiemDocGia(nutGoc->pLeft, maTheCanTim);
    } else {
        return timKiemDocGia(nutGoc->pRight, maTheCanTim);
    }
}

// 2. PHÁT SINH SỐ NGUYÊN THEO TRUNG VỊ TỪNG TẦNG (LEVEL-ORDER)
struct KhoangGiaTri {
    int giaTriDau;
    int giaTriCuoi;
};

int* sinhSoNguyenTuDong(int giaTriNhoNhat, int giaTriLonNhat) {
    int tongSo = giaTriLonNhat - giaTriNhoNhat + 1;
    if (tongSo <= 0) return nullptr;

    int* danhSachSo = new int[tongSo];
    KhoangGiaTri* hangDoi = new KhoangGiaTri[tongSo];
    int dauHangDoi = 0;
    int cuoiHangDoi = 0;
    int chiSoMang = 0;

    hangDoi[cuoiHangDoi++] = {giaTriNhoNhat, giaTriLonNhat};

    while (dauHangDoi < cuoiHangDoi) {
        KhoangGiaTri khoangHienTai = hangDoi[dauHangDoi++];
        int giaTriGiua = khoangHienTai.giaTriDau + (khoangHienTai.giaTriCuoi - khoangHienTai.giaTriDau) / 2;
        danhSachSo[chiSoMang++] = giaTriGiua;

        if (khoangHienTai.giaTriDau <= giaTriGiua - 1) {
            hangDoi[cuoiHangDoi++] = {khoangHienTai.giaTriDau, giaTriGiua - 1};
        }
        if (giaTriGiua + 1 <= khoangHienTai.giaTriCuoi) {
            hangDoi[cuoiHangDoi++] = {giaTriGiua + 1, khoangHienTai.giaTriCuoi};
        }
    }

    delete[] hangDoi;
    return danhSachSo;
}

// 3. QUẢN LÝ MẢNG MÃ THẺ VÀ PHÁT SINH MÃ THẺ TỰ ĐỘNG
int dsMaTheTrungVi[MAX_DOCGIA] = {0};
int conTroMaThe = 0;
bool daKhoiTaoDsMaThe = false;

void khoiTaoDanhSachMaThe() {
    if (daKhoiTaoDsMaThe) return;
    int* danhSachPhatSinh = sinhSoNguyenTuDong(1, MAX_DOCGIA);
    if (danhSachPhatSinh != nullptr) {
        for (int i = 0; i < MAX_DOCGIA; ++i) {
            dsMaTheTrungVi[i] = danhSachPhatSinh[i];
        }
        delete[] danhSachPhatSinh;
    }
    conTroMaThe = 0;
    daKhoiTaoDsMaThe = true;
}

bool conMaTheKhaDung() {
    khoiTaoDanhSachMaThe();
    return conTroMaThe < MAX_DOCGIA;
}

int taoMaTheTuDong(TreeDocGia nutGoc) {
    khoiTaoDanhSachMaThe();
    if (conTroMaThe >= MAX_DOCGIA) {
        return -1;
    }

    while (conTroMaThe < MAX_DOCGIA) {
        int maTheUngVien = dsMaTheTrungVi[conTroMaThe++];
        if (timKiemDocGia(nutGoc, maTheUngVien) == nullptr) {
            return maTheUngVien;
        }
    }

    return -1;
}

// -----------------------------------------------------------------------------
// CÁC THUẬT TOÁN TRÊN CÂY NHỊ PHÂN TÌM KIẾM (BST)
// -----------------------------------------------------------------------------

void caySangMang(TreeDocGia nutGoc, NodeDocGia* mangDocGia[], int& soLuong) {
    if (nutGoc == nullptr) return;
    caySangMang(nutGoc->pLeft, mangDocGia, soLuong);
    mangDocGia[soLuong++] = nutGoc;
    caySangMang(nutGoc->pRight, mangDocGia, soLuong);
}

NodeDocGia* mangSangCay(NodeDocGia* mangDocGia[], int chiSoDau, int chiSoCuoi) {
    if (chiSoDau > chiSoCuoi) return nullptr;
    int chiSoGiua = (chiSoDau + chiSoCuoi) / 2;
    NodeDocGia* nutGoc = mangDocGia[chiSoGiua];
    nutGoc->pLeft = mangSangCay(mangDocGia, chiSoDau, chiSoGiua - 1);
    nutGoc->pRight = mangSangCay(mangDocGia, chiSoGiua + 1, chiSoCuoi);
    return nutGoc;
}

void canBangCay(TreeDocGia& nutGoc) {
    if (nutGoc == nullptr) return;
    NodeDocGia** mangDocGia = new (std::nothrow) NodeDocGia*[MAX_DOCGIA];
    if (mangDocGia == nullptr) return;
    int soLuong = 0;
    caySangMang(nutGoc, mangDocGia, soLuong);
    nutGoc = mangSangCay(mangDocGia, 0, soLuong - 1);
    delete[] mangDocGia;
}

// Chiều cao tối đa cho phép theo số lượng nút (với alpha = 2/3: hMax ~ floor(log_{1.5}(N)))
static int tinhChieuCaoToiDaChoPhep(int tongSoNut) {
    if (tongSoNut <= 1) return 1;
    int log2N = 0;
    int tam = tongSoNut;
    while (tam > 1) {
        tam /= 2;
        log2N++;
    }
    // Với alpha = 2/3, chiều cao tối đa cho phép ~ 1.7 * log2(N) + 2
    return (log2N * 17) / 10 + 2;
}

// Chèn đệ quy vào BST và tự động tìm nút Dê thế tội (Scapegoat) để tái cân bằng nhánh khi độ sâu vượt ngưỡng
static bool chenScapegoatDeQuy(TreeDocGia& nutGoc, NodeDocGia* nutDocGiaMoi, int doSauHienTai, int chieuCaoToiDa, int& doSauNutMoi, bool& daCanBang) {
    if (nutGoc == nullptr) {
        nutGoc = nutDocGiaMoi;
        doSauNutMoi = doSauHienTai;
        return true;
    }

    bool chenThanhCong = false;
    if (nutDocGiaMoi->data.maThe < nutGoc->data.maThe) {
        chenThanhCong = chenScapegoatDeQuy(nutGoc->pLeft, nutDocGiaMoi, doSauHienTai + 1, chieuCaoToiDa, doSauNutMoi, daCanBang);
    } else if (nutDocGiaMoi->data.maThe > nutGoc->data.maThe) {
        chenThanhCong = chenScapegoatDeQuy(nutGoc->pRight, nutDocGiaMoi, doSauHienTai + 1, chieuCaoToiDa, doSauNutMoi, daCanBang);
    } else {
        return false; // Trùng mã thẻ độc giả
    }

    if (!chenThanhCong) return false;

    // Khi quay lui: Nếu độ sâu chèn vượt ngưỡng và chưa có tổ tiên nào nhận làm Dê thế tội
    if (doSauNutMoi > chieuCaoToiDa && !daCanBang) {
        int soNutConTrai = demSoLuongDocGia(nutGoc->pLeft);
        int soNutConPhai = demSoLuongDocGia(nutGoc->pRight);
        int tongSoNutCayCon = soNutConTrai + soNutConPhai + 1;

        // Tiêu chuẩn mất cân bằng tỉ lệ 2/3 (Scapegoat property): một nhánh con chiếm > 2/3 tổng số nút
        if (3 * soNutConTrai > 2 * tongSoNutCayCon || 3 * soNutConPhai > 2 * tongSoNutCayCon) {
            canBangCay(nutGoc);
            daCanBang = true; // Đã cân bằng xong cây con tại nút Dê thế tội
        }
    }

    return true;
}

bool themDocGiaVaoCay(TreeDocGia* conTroGoc, NodeDocGia* nutDocGiaMoi) {
    if (conTroGoc == nullptr || nutDocGiaMoi == nullptr) return false;

    int tongSoNutHienTai = demSoLuongDocGia(*conTroGoc);
    int chieuCaoToiDa = tinhChieuCaoToiDaChoPhep(tongSoNutHienTai + 1);

    int doSauNutMoi = 0;
    bool daCanBang = false;

    return chenScapegoatDeQuy(*conTroGoc, nutDocGiaMoi, 0, chieuCaoToiDa, doSauNutMoi, daCanBang);
}

// QUẢN LÝ THẺ ĐỘC GIẢ (THÊM / XÓA / HIỆU CHỈNH)

bool nhapVaoDocGia(TreeDocGia* conTroGoc, const char* hoDocGia, const char* tenDocGia, const char* phaiDocGia, int trangThai, int* maTheKetQua, char* thongBaoLoi, int doDaiLoiToiDa) {
    khoiTaoThongBaoLoi(thongBaoLoi, doDaiLoiToiDa);

    if (conTroGoc == nullptr) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Cây độc giả không hợp lệ!");
        return false;
    }

    if (hoDocGia == nullptr || tenDocGia == nullptr || phaiDocGia == nullptr) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Dữ liệu độc giả không được để trống!");
        return false;
    }

    if (trangThai != THE_HOAT_DONG && trangThai != THE_KHOA) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Trạng thái thẻ không hợp lệ (1: Hoạt động, 0: Bị khóa)!");
        return false;
    }

    TheDocGia theDocGiaMoi;
    theDocGiaMoi.dsMuonTra = nullptr;

    TachTenError err = tachHoVaTen(hoDocGia, tenDocGia, theDocGiaMoi.ho, MAX_HO, theDocGiaMoi.ten, MAX_TEN);
    if (err != TACH_TEN_OK) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, layThongBaoLoiTachTen(err));
        return false;
    }

    saoChepChuoi(theDocGiaMoi.phai, phaiDocGia, MAX_PHAI);
    xoaKhoangTrangDauCuoi(theDocGiaMoi.phai);
    chuanHoaHoTen(theDocGiaMoi.phai);

    if (strcmp(theDocGiaMoi.phai, "Nam") != 0 && strcmp(theDocGiaMoi.phai, "Nu") != 0) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Phái phải là 'Nam' hoặc 'Nu'!");
        return false;
    }

    int maTheMoi = taoMaTheTuDong(*conTroGoc);
    if (maTheMoi == -1) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Hệ thống đã hết mã thẻ khả dụng!");
        return false;
    }
    theDocGiaMoi.maThe = maTheMoi;
    theDocGiaMoi.trangThai = trangThai;

    NodeDocGia* nutDocGiaMoi = taoNodeDocGia(theDocGiaMoi);
    if (nutDocGiaMoi != nullptr && themDocGiaVaoCay(conTroGoc, nutDocGiaMoi)) {
        if (maTheKetQua != nullptr) *maTheKetQua = maTheMoi;
        return true;
    }
    if (nutDocGiaMoi != nullptr) delete nutDocGiaMoi;
    ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Không thể thêm độc giả vào cây BST!");
    return false;
}

static bool xoaDocGiaDeQuy(TreeDocGia* conTroGoc, int maTheCanXoa) {
    if (conTroGoc == nullptr || *conTroGoc == nullptr) return false;

    if (maTheCanXoa < (*conTroGoc)->data.maThe) {
        return xoaDocGiaDeQuy(&((*conTroGoc)->pLeft), maTheCanXoa);
    } else if (maTheCanXoa > (*conTroGoc)->data.maThe) {
        return xoaDocGiaDeQuy(&((*conTroGoc)->pRight), maTheCanXoa);
    } else {
        NodeDocGia* nutCanXoa = *conTroGoc;
        // Không cho phép xóa thẻ độc giả đã có lịch sử mượn trả (dsMuonTra != nullptr)
        if (nutCanXoa->data.dsMuonTra != nullptr) {
            return false;
        }

        if ((*conTroGoc)->pLeft == nullptr) {
            *conTroGoc = (*conTroGoc)->pRight;
            delete nutCanXoa;
        } else if ((*conTroGoc)->pRight == nullptr) {
            *conTroGoc = (*conTroGoc)->pLeft;
            delete nutCanXoa;
        } else {
            NodeDocGia* nutCha = *conTroGoc;
            NodeDocGia* nutTheMang = (*conTroGoc)->pRight;
            
            if (nutTheMang->pLeft == nullptr) {
                nutCanXoa->data = nutTheMang->data;
                nutCanXoa->pRight = nutTheMang->pRight;
                nutTheMang->data.dsMuonTra = nullptr;
                delete nutTheMang;
            } else {
                while (nutTheMang->pLeft != nullptr) {
                    nutCha = nutTheMang;
                    nutTheMang = nutTheMang->pLeft;
                }
                nutCanXoa->data = nutTheMang->data;
                nutCha->pLeft = nutTheMang->pRight;
                nutTheMang->data.dsMuonTra = nullptr;
                delete nutTheMang;
            }
        }
        return true;
    }
}

bool coTheXoaDocGia(TreeDocGia nutGoc, int maThe, char* thongBaoLoi, int doDaiLoiToiDa) {
    khoiTaoThongBaoLoi(thongBaoLoi, doDaiLoiToiDa);

    if (nutGoc == nullptr) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Hệ thống chưa có độc giả nào!");
        return false;
    }

    NodeDocGia* nut = timKiemDocGia(nutGoc, maThe);
    if (nut == nullptr) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Mã thẻ độc giả không tồn tại trong hệ thống!");
        return false;
    }

    if (nut->data.dsMuonTra != nullptr) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Độc giả này đã từng có lịch sử mượn trả trong hệ thống!\n"
                                                  "Quy định thư viện: Không được xóa thẻ độc giả đã có lịch sử.\n"
                                                  "Vui lòng chuyển trạng thái sang 'Bị khóa' để ngưng quyền mượn sách.");
        return false;
    }

    return true;
}

bool xoaDocGiaTheoMa(TreeDocGia* conTroGoc, int maTheCanXoa, char* thongBaoLoi, int doDaiLoiToiDa) {
    khoiTaoThongBaoLoi(thongBaoLoi, doDaiLoiToiDa);

    if (conTroGoc == nullptr || *conTroGoc == nullptr) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Hệ thống chưa có độc giả nào!");
        return false;
    }

    if (!coTheXoaDocGia(*conTroGoc, maTheCanXoa, thongBaoLoi, doDaiLoiToiDa)) {
        return false;
    }

    if (!xoaDocGiaDeQuy(conTroGoc, maTheCanXoa)) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Không thể xóa thẻ độc giả khỏi hệ thống!");
        return false;
    }

    return true;
}

bool hieuChinhDocGia(TreeDocGia nutGoc, int maTheCanSua, const char* hoMoi, const char* tenMoi, const char* phaiMoi, int trangThaiMoi, char* thongBaoLoi, int doDaiLoiToiDa) {
    khoiTaoThongBaoLoi(thongBaoLoi, doDaiLoiToiDa);

    NodeDocGia* nutDocGia = timKiemDocGia(nutGoc, maTheCanSua);
    if (nutDocGia == nullptr) {
        ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Mã thẻ độc giả không tồn tại!");
        return false; 
    }

    char phaiChuanHoa[MAX_PHAI];
    phaiChuanHoa[0] = '\0';
    if (phaiMoi != nullptr) {
        saoChepChuoi(phaiChuanHoa, phaiMoi, MAX_PHAI);
        xoaKhoangTrangDauCuoi(phaiChuanHoa);
        if (strlen(phaiChuanHoa) > 0) {
            chuanHoaHoTen(phaiChuanHoa);
            if (strcmp(phaiChuanHoa, "Nam") != 0 && strcmp(phaiChuanHoa, "Nu") != 0) {
                ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Phái phải là 'Nam' hoặc 'Nu'!");
                return false; 
            }
        }
    }

    TheDocGia& theDocGia = nutDocGia->data;

    if (hoMoi != nullptr || tenMoi != nullptr) {
        char hoChuanHoa[MAX_HO], tenChuanHoa[MAX_TEN];
        const char* hoDauVao = (hoMoi != nullptr && hoMoi[0] != '\0') ? hoMoi : theDocGia.ho;
        const char* tenDauVao = (tenMoi != nullptr && tenMoi[0] != '\0') ? tenMoi : theDocGia.ten;
        TachTenError err = tachHoVaTen(hoDauVao, tenDauVao, hoChuanHoa, MAX_HO, tenChuanHoa, MAX_TEN);
        if (err != TACH_TEN_OK) {
            ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, layThongBaoLoiTachTen(err));
            return false;
        }
        saoChepChuoi(theDocGia.ho, hoChuanHoa, MAX_HO);
        saoChepChuoi(theDocGia.ten, tenChuanHoa, MAX_TEN);
    }

    if (strlen(phaiChuanHoa) > 0) {
        saoChepChuoi(theDocGia.phai, phaiChuanHoa, MAX_PHAI);
    }

    if (trangThaiMoi == 1) theDocGia.trangThai = THE_HOAT_DONG;
    else if (trangThaiMoi == 0) theDocGia.trangThai = THE_KHOA;

    return true;
}

// TRUY XUẤT VÀ SẮP XẾP DANH SÁCH ĐỘC GIẢ

static void thuThapNodeSangMang(TreeDocGia nutGoc, DanhSachDocGiaTam* danhSachTam) {
    if (nutGoc == nullptr) return;
    thuThapNodeSangMang(nutGoc->pLeft, danhSachTam);
    if (danhSachTam->n < MAX_DOCGIA) {
        danhSachTam->nodes[danhSachTam->n++] = &(nutGoc->data);
    }
    thuThapNodeSangMang(nutGoc->pRight, danhSachTam);
}

void chuyenCaySangDanhSachTam(TreeDocGia nutGoc, DanhSachDocGiaTam* danhSachTam) {
    if (danhSachTam == nullptr) return;
    danhSachTam->n = 0;
    thuThapNodeSangMang(nutGoc, danhSachTam);
}

static int soSanhDocGiaTheoTenHo(const TheDocGia* a, const TheDocGia* b) {
    int ketQuaTen = soSanhTiengViet(a->ten, b->ten, true);
    if (ketQuaTen != 0) return ketQuaTen;
    int ketQuaHo = soSanhTiengViet(a->ho, b->ho, true);
    if (ketQuaHo != 0) return ketQuaHo;
    if (a->maThe < b->maThe) return -1;
    if (a->maThe > b->maThe) return 1;
    return 0;
}

void sapXepDanhSachTamTheoTenHo(DanhSachDocGiaTam* danhSachTam) {
    if (danhSachTam == nullptr || danhSachTam->n <= 1) return;
    quickSort(danhSachTam->nodes, 0, danhSachTam->n - 1, soSanhDocGiaTheoTenHo);
}

static void timGoiYDocGiaDeQuy(TreeDocGia nutGoc, const char* tuKhoa, SuggestDocGia* danhSachGoiY, int soLuongToiDa, int& soLuongTimDuoc) {
    if (nutGoc == nullptr || soLuongTimDuoc >= soLuongToiDa) return;

    timGoiYDocGiaDeQuy(nutGoc->pLeft, tuKhoa, danhSachGoiY, soLuongToiDa, soLuongTimDuoc);
    if (soLuongTimDuoc >= soLuongToiDa) return;

    bool khopTuKhoa = false;
    char chuoiMaThe[16];
    snprintf(chuoiMaThe, sizeof(chuoiMaThe), "%d", nutGoc->data.maThe);

    char hoTenDayDu[MAX_HO + MAX_TEN + 2];
    snprintf(hoTenDayDu, sizeof(hoTenDayDu), "%s %s", nutGoc->data.ho, nutGoc->data.ten);

    if (tuKhoa == nullptr || tuKhoa[0] == '\0') {
        khopTuKhoa = true;
    } else {
        if (strstr(chuoiMaThe, tuKhoa) != nullptr || chuaChuoiConKhongPhanBietHoaThuong(hoTenDayDu, tuKhoa)) {
            khopTuKhoa = true;
        }
    }

    if (khopTuKhoa) {
        danhSachGoiY[soLuongTimDuoc].maThe = nutGoc->data.maThe;
        saoChepChuoi(danhSachGoiY[soLuongTimDuoc].hoTen, hoTenDayDu, sizeof(danhSachGoiY[soLuongTimDuoc].hoTen));
        danhSachGoiY[soLuongTimDuoc].trangThai = nutGoc->data.trangThai;
        danhSachGoiY[soLuongTimDuoc].soSachMuon = demSachDangMuon(nutGoc->data.dsMuonTra);
        soLuongTimDuoc++;
    }

    if (soLuongTimDuoc < soLuongToiDa) {
        timGoiYDocGiaDeQuy(nutGoc->pRight, tuKhoa, danhSachGoiY, soLuongToiDa, soLuongTimDuoc);
    }
}

void timGoiYDocGia(TreeDocGia nutGoc, const char* tuKhoa, SuggestDocGia* danhSachGoiY, int soLuongToiDa, int& soLuongTimDuoc) {
    soLuongTimDuoc = 0;
    if (soLuongToiDa <= 0 || danhSachGoiY == nullptr) return;
    timGoiYDocGiaDeQuy(nutGoc, tuKhoa, danhSachGoiY, soLuongToiDa, soLuongTimDuoc);
}

static void thongKeDocGiaDeQuy(TreeDocGia nut, ThongKeDocGia& ketQua) {
    if (nut == nullptr) return;
    ketQua.tongDocGia++;
    if (nut->data.trangThai == THE_HOAT_DONG) {
        ketQua.theHoatDong++;
    } else {
        ketQua.theBiKhoa++;
    }
    int dangMuon = demSachDangMuon(nut->data.dsMuonTra);
    if (dangMuon > 0) {
        ketQua.docGiaDangMuon++;
    }
    ketQua.tongSoSachDangMuon += dangMuon;

    thongKeDocGiaDeQuy(nut->pLeft, ketQua);
    thongKeDocGiaDeQuy(nut->pRight, ketQua);
}

void thongKeHeThongDocGia(TreeDocGia nutGoc, ThongKeDocGia& ketQua) {
    ketQua = ThongKeDocGia();
    thongKeDocGiaDeQuy(nutGoc, ketQua);
}