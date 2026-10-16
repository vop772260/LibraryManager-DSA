#include "MuonTra.h"

// f. Muon sach
bool muonSach(TreeDocGia rootDocGia, DanhSachDauSach& dsDauSach) {
    inTieuDeTrang("MUON SACH");

    if (rootDocGia == nullptr) {
        baoLoi("He thong chua co doc gia nao!");
        return false;
    }

    if (dsDauSach.n == 0) {
        baoLoi("Thu vien hien chua co dau sach nao!");
        return false;
    }

    SetColor(MAU_TIEU_DE);
    std::cout << ">> Nhap ma the doc gia: ";
    ResetColor();
    int maThe = 0;
    if (!(std::cin >> maThe)) {
        std::cin.clear();
        std::string s;
        std::getline(std::cin, s);
        baoLoi("Ma the phai la so nguyen!");
        return false;
    }
    std::cin.ignore(1000, '\n');

    NodeDocGia* pNodeDG = timKiemDocGia(rootDocGia, maThe);
    if (pNodeDG == nullptr) {
        baoLoi("Ma the doc gia khong ton tai tren he thong!");
        return false;
    }

    TheDocGia& dg = pNodeDG->data;
    inThongTinDocGiaCard(dg);
    inDanhSachSachDangMuon(dg, dsDauSach);

    Date ngayHT = layNgayHienTai();
    char lyDo[150];
    if (!kiemTraDieuKienMuon(dg, ngayHT, lyDo, sizeof(lyDo))) {
        baoLoi(lyDo);
        return false;
    }

    SetColor(MAU_TIEU_DE);
    std::cout << "\n>> Nhap ma sach muon muon (nhap 0 de huy): ";
    ResetColor();
    char maSach[MAX_MASACH];
    std::cin.getline(maSach, MAX_MASACH);
    xoaKhoangTrangDauCuoi(maSach);
    chuanHoaMa(maSach);

    if (strcmp(maSach, "0") == 0 || maSach[0] == '\0') {
        std::cout << "Da huy thao tac muon sach.\n";
        return false;
    }

    NodeDanhMucSach* pDMS = nullptr;
    DauSach* pDauSach = timDauSachTheoMaSach(dsDauSach, maSach, pDMS);

    if (pDauSach == nullptr || pDMS == nullptr) {
        baoLoi("Ma sach khong ton tai trong thu vien!");
        return false;
    }

    if (pDMS->data.trangThai == SACH_DA_MUON) {
        baoLoi("Sach nay da co doc gia khac muon!");
        return false;
    }

    if (pDMS->data.trangThai == SACH_THANH_LY) {
        baoLoi("Sach nay da thanh ly, khong the cho muon!");
        return false;
    }

    // Kiem tra doc gia da dang muon cuon sach thuoc cung dau sach nay chua
    for (NodeMuonTra* p = dg.dsMuonTra; p != nullptr; p = p->pNext) {
        if (p->data.trangThai == MUON_DANG_MUON) {
            NodeDanhMucSach* dummyDMS = nullptr;
            DauSach* dsDangMuon = timDauSachTheoMaSach(dsDauSach, p->data.maSach, dummyDMS);
            if (dsDangMuon != nullptr && dsDangMuon == pDauSach) {
                baoLoi("Doc gia dang muon 1 cuon thuoc dau sach nay roi, khong the muon them cuon cung tua!");
                return false;
            }
        }
    }

    // Ngay muon mac dinh la ngay hien tai
    Date ngayMuon = ngayHT;
    char strHT[15];
    dinhDangNgay(ngayHT, strHT, sizeof(strHT));
    SetColor(MAU_TIEU_DE);
    std::cout << ">> Ngay muon [mac dinh: " << strHT << ", Enter de dong y hoac nhap dd/mm/yyyy]: ";
    ResetColor();
    char strNgayNhap[30];
    std::cin.getline(strNgayNhap, sizeof(strNgayNhap));
    xoaKhoangTrangDauCuoi(strNgayNhap);
    if (strNgayNhap[0] != '\0') {
        Date dCustom;
        if (docNgayTuChuoi(strNgayNhap, dCustom)) {
            ngayMuon = dCustom;
        } else {
            baoCanhBao("Dinh dang ngay khong dung, su dung ngay hien tai.");
            ngayMuon = ngayHT;
        }
    }

    // Ghi nhan muon sach
    MuonTra mt;
    saoChepChuoi(mt.maSach, pDMS->data.maSach, MAX_MASACH);
    mt.ngayMuon = ngayMuon;
    mt.ngayTra = Date(0, 0, 0);
    mt.trangThai = MUON_DANG_MUON;

    themMuonTraVaoCuoi(dg.dsMuonTra, mt);
    pDMS->data.trangThai = SACH_DA_MUON;
    pDauSach->soLuotMuon++;

    Date hanTra = congNgay(ngayMuon, SO_NGAY_MUON_TOI_DA);
    char strMuon[15], strHan[15];
    dinhDangNgay(ngayMuon, strMuon, sizeof(strMuon));
    dinhDangNgay(hanTra, strHan, sizeof(strHan));

    baoThanhCong("Muon sach thanh cong!");
    std::cout << "  - Doc gia:   " << dg.ho << " " << dg.ten << " (Ma the: " << dg.maThe << ")\n";
    std::cout << "  - Dau sach:  " << pDauSach->tenSach << " (ISBN: " << pDauSach->ISBN << ")\n";
    std::cout << "  - Ma sach:   " << pDMS->data.maSach << " | Vi tri: " << pDMS->data.viTri << "\n";
    std::cout << "  - Ngay muon: " << strMuon << " | Han tra: " << strHan << " (toi da 7 ngay)\n";

    return true;
}

// g. Tra sach / Bao mat sach
bool traHoacMatSach(TreeDocGia rootDocGia, DanhSachDauSach& dsDauSach) {
    inTieuDeTrang("TRA SACH / BAO MAT SACH");

    if (rootDocGia == nullptr) {
        baoLoi("He thong chua co doc gia nao!");
        return false;
    }

    SetColor(MAU_TIEU_DE);
    std::cout << ">> Nhap ma the doc gia: ";
    ResetColor();
    int maThe = 0;
    if (!(std::cin >> maThe)) {
        std::cin.clear();
        std::string s;
        std::getline(std::cin, s);
        baoLoi("Ma the phai la so nguyen!");
        return false;
    }
    std::cin.ignore(1000, '\n');

    NodeDocGia* pNodeDG = timKiemDocGia(rootDocGia, maThe);
    if (pNodeDG == nullptr) {
        baoLoi("Ma the doc gia khong ton tai tren he thong!");
        return false;
    }

    TheDocGia& dg = pNodeDG->data;
    inThongTinDocGiaCard(dg);

    if (demSachDangMuon(dg.dsMuonTra) == 0) {
        baoLoi("Doc gia nay hien tai khong co sach nao dang muon!");
        return false;
    }

    inDanhSachSachDangMuon(dg, dsDauSach);

    SetColor(MAU_TIEU_DE);
    std::cout << "\n>> Nhap STT hoac Ma sach can xu ly (nhap 0 de huy): ";
    ResetColor();
    char input[MAX_MASACH];
    std::cin.getline(input, sizeof(input));
    xoaKhoangTrangDauCuoi(input);

    if (strcmp(input, "0") == 0 || input[0] == '\0') {
        std::cout << "Da huy thao tac tra sach.\n";
        return false;
    }

    NodeMuonTra* pMT = nullptr;

    // Kiem tra neu nguoi dung nhap STT (1, 2, 3...)
    if (laChuoiSo(input)) {
        int stt = chuyenChuoiSangSo(input);
        int cur = 0;
        for (NodeMuonTra* p = dg.dsMuonTra; p != nullptr; p = p->pNext) {
            if (p->data.trangThai == MUON_DANG_MUON) {
                cur++;
                if (cur == stt) {
                    pMT = p;
                    break;
                }
            }
        }
    }

    // Neu khong khop STT thi tim theo ma sach
    if (pMT == nullptr) {
        chuanHoaMa(input);
        pMT = timMuonTraDangMuon(dg.dsMuonTra, input);
    }

    if (pMT == nullptr) {
        baoLoi("Khong tim thay sach can xu ly trong danh sach dang muon!");
        return false;
    }

    NodeDanhMucSach* pDMS = nullptr;
    DauSach* pDauSach = timDauSachTheoMaSach(dsDauSach, pMT->data.maSach, pDMS);

    const char* const DS_THAO_TAC[3] = {
        "Tra sach",
        "Bao lam mat sach",
        "Huy bo"
    };

    int luaChon = chonMenuPhu("THAO TAC XU LY", DS_THAO_TAC, 3, 56);

    if (luaChon == -1 || luaChon == 2) {
        std::cout << "\n  Da huy thao tac xu ly.\n";
        return false;
    }

    Date ngayHT = layNgayHienTai();

    if (luaChon == 0) {
        Date ngayTra = ngayHT;
        char strHT[15];
        dinhDangNgay(ngayHT, strHT, sizeof(strHT));
        SetColor(MAU_TIEU_DE);
        std::cout << "\n>> Ngay tra [mac dinh: " << strHT << ", Enter de dong y hoac nhap dd/mm/yyyy]: ";
        ResetColor();
        char strNgayNhap[30];
        std::cin.getline(strNgayNhap, sizeof(strNgayNhap));
        xoaKhoangTrangDauCuoi(strNgayNhap);
        if (strNgayNhap[0] != '\0') {
            Date dCustom;
            if (docNgayTuChuoi(strNgayNhap, dCustom)) {
                if (soSanhNgay(dCustom, pMT->data.ngayMuon) < 0) {
                    baoLoi("Ngay tra khong the truoc ngay muon!");
                    return false;
                }
                ngayTra = dCustom;
            } else {
                baoCanhBao("Dinh dang ngay khong hop le, su dung ngay hien tai.");
                ngayTra = ngayHT;
            }
        }

        pMT->data.ngayTra = ngayTra;
        pMT->data.trangThai = MUON_DA_TRA;

        if (pDMS != nullptr) {
            pDMS->data.trangThai = SACH_CHO_MUON;
        }

        int quaHan = tinhSoNgayQuaHan(pMT->data.ngayMuon, ngayTra);
        char strTra[15];
        dinhDangNgay(ngayTra, strTra, sizeof(strTra));

        if (quaHan > 0) {
            baoCanhBao("Tra sach thanh cong nhung bi QUA HAN!");
            std::cout << "  - Sach: " << (pDauSach ? pDauSach->tenSach : pMT->data.maSach) << "\n";
            std::cout << "  - Ngay tra: " << strTra << "\n";
            std::cout << "  - So ngay qua han: " << quaHan << " ngay (Quy dinh: " << SO_NGAY_MUON_TOI_DA << " ngay)\n";
        } else {
            baoThanhCong("Tra sach dung han thanh cong!");
            std::cout << "  - Sach: " << (pDauSach ? pDauSach->tenSach : pMT->data.maSach) << "\n";
            std::cout << "  - Ngay tra: " << strTra << "\n";
        }
        return true;
    } else if (luaChon == 1) {
        pMT->data.ngayTra = ngayHT;
        pMT->data.trangThai = MUON_LAM_MAT;

        if (pDMS != nullptr) {
            pDMS->data.trangThai = SACH_THANH_LY;
        }

        baoCanhBao("Da ghi nhan lam mat sach!");
        std::cout << "  - Cuon sach [" << pMT->data.maSach << "] da chuyen trang thai sang DA THANH LY.\n";
        return true;
    } else {
        std::cout << "Da huy thao tac.\n";
        return false;
    }
}

// h. Liet ke danh sach cac ma sach, ten sach ma 1 doc gia co so the X dang muon
void lietKeSachDangMuon(TreeDocGia rootDocGia, const DanhSachDauSach& dsDauSach, int maThe) {
    if (rootDocGia == nullptr) {
        baoLoi("He thong chua co doc gia nao!");
        return;
    }

    if (maThe <= 0) {
        inTieuDeTrang("DANH SACH SACH DOC GIA DANG MUON");
        SetColor(MAU_TIEU_DE);
        std::cout << ">> Nhap ma the doc gia: ";
        ResetColor();
        if (!(std::cin >> maThe)) {
            std::cin.clear();
            std::string s;
            std::getline(std::cin, s);
            baoLoi("Ma the phai la so nguyen!");
            return;
        }
        std::cin.ignore(1000, '\n');
    }

    NodeDocGia* pNodeDG = timKiemDocGia(rootDocGia, maThe);
    if (pNodeDG == nullptr) {
        baoLoi("Ma the doc gia khong ton tai tren he thong!");
        return;
    }

    TheDocGia& dg = pNodeDG->data;
    inThongTinDocGiaCard(dg);
    inDanhSachSachDangMuon(dg, dsDauSach);
}

// i. In danh sach doc gia muon sach qua han theo thu tu thoi gian qua han giam dan
void inDocGiaQuaHanGiamDan(TreeDocGia rootDocGia, const DanhSachDauSach& dsDauSach) {
    inTieuDeTrang("DANH SACH DOC GIA MUON SACH QUA HAN");

    if (rootDocGia == nullptr) {
        baoCanhBao("He thong chua co doc gia nao.");
        return;
    }

    Date ngayHT = layNgayHienTai();
    char strHT[15];
    dinhDangNgay(ngayHT, strHT, sizeof(strHT));
    SetColor(MAU_TIEU_DE);
    std::cout << "  (Ngay hien tai: " << strHT << " - Han muon toi da: " << SO_NGAY_MUON_TOI_DA << " ngay)\n\n";
    ResetColor();

    DanhSachQuaHan* dsQuaHan = new (std::nothrow) DanhSachQuaHan();
    if (dsQuaHan == nullptr) {
        baoLoi("Khong du bo nho he thong de thu thap thong tin qua han!");
        return;
    }
    dsQuaHan->n = 0;
    thuThapDocGiaQuaHan(rootDocGia, dsDauSach, ngayHT, *dsQuaHan);

    if (dsQuaHan->n == 0) {
        baoThanhCong("Hien tai khong co doc gia nao muon sach qua han.");
        delete dsQuaHan;
        return;
    }

    // Sap xep giam dan theo soNgayQuaHan (neu bang nhau thi theo ma the tang dan)
    for (int i = 0; i < dsQuaHan->n - 1; ++i) {
        int maxIdx = i;
        for (int j = i + 1; j < dsQuaHan->n; ++j) {
            if (dsQuaHan->nodes[j].soNgayQuaHan > dsQuaHan->nodes[maxIdx].soNgayQuaHan) {
                maxIdx = j;
            } else if (dsQuaHan->nodes[j].soNgayQuaHan == dsQuaHan->nodes[maxIdx].soNgayQuaHan) {
                if (dsQuaHan->nodes[j].maThe < dsQuaHan->nodes[maxIdx].maThe) {
                    maxIdx = j;
                }
            }
        }
        if (maxIdx != i) {
            DocGiaQuaHan temp = dsQuaHan->nodes[i];
            dsQuaHan->nodes[i] = dsQuaHan->nodes[maxIdx];
            dsQuaHan->nodes[maxIdx] = temp;
        }
    }

    // In bang ket qua
    inVienBang(VIEN_BANG_QUA_HAN);
    std::cout << "| "; ResetColor();
    SetColor(MAU_TIEU_DE); std::cout << "STT"; ResetColor();
    SetColor(MAU_BORDER);  std::cout << " |  "; ResetColor();
    SetColor(MAU_TIEU_DE); std::cout << "Ma The"; ResetColor();
    SetColor(MAU_BORDER);  std::cout << "  |        "; ResetColor();
    SetColor(MAU_TIEU_DE); std::cout << "Ho Ten"; ResetColor();
    SetColor(MAU_BORDER);  std::cout << "        |  "; ResetColor();
    SetColor(MAU_TIEU_DE); std::cout << "Phai"; ResetColor();
    SetColor(MAU_BORDER);  std::cout << "  |       "; ResetColor();
    SetColor(MAU_TIEU_DE); std::cout << "Ma Sach"; ResetColor();
    SetColor(MAU_BORDER);  std::cout << "        |              "; ResetColor();
    SetColor(MAU_TIEU_DE); std::cout << "Ten Sach"; ResetColor();
    SetColor(MAU_BORDER);  std::cout << "              | "; ResetColor();
    SetColor(MAU_TIEU_DE); std::cout << "Ngay Muon"; ResetColor();
    SetColor(MAU_BORDER);  std::cout << "  | "; ResetColor();
    SetColor(MAU_TIEU_DE); std::cout << "Ngay Qua Han"; ResetColor();
    SetColor(MAU_BORDER);  std::cout << " |\n"; ResetColor();
    inVienBang(VIEN_BANG_QUA_HAN);

    for (int i = 0; i < dsQuaHan->n; ++i) {
        const DocGiaQuaHan& item = dsQuaHan->nodes[i];
        char strNgay[15];
        dinhDangNgay(item.ngayMuon, strNgay, sizeof(strNgay));

        SetColor(MAU_BORDER);  std::cout << "| "; ResetColor();
        SetColor(MAU_VAN_BAN); std::cout << std::setw(3) << std::right << (i + 1); ResetColor();
        SetColor(MAU_BORDER);  std::cout << " | "; ResetColor();
        SetColor(MAU_VAN_BAN); std::cout << std::setw(8) << std::right << item.maThe; ResetColor();
        SetColor(MAU_BORDER);  std::cout << " | "; ResetColor();
        SetColor(MAU_VAN_BAN); std::cout << std::setw(20) << std::left << item.hoTen; ResetColor();
        SetColor(MAU_BORDER);  std::cout << " | "; ResetColor();
        SetColor(MAU_VAN_BAN); std::cout << std::setw(6) << std::left << item.phai; ResetColor();
        SetColor(MAU_BORDER);  std::cout << " | "; ResetColor();
        SetColor(MAU_VAN_BAN); std::cout << std::setw(20) << std::left << item.maSach; ResetColor();
        SetColor(MAU_BORDER);  std::cout << " | "; ResetColor();
        SetColor(MAU_VAN_BAN); std::cout << std::setw(34) << std::left << item.tenSach; ResetColor();
        SetColor(MAU_BORDER);  std::cout << " | "; ResetColor();
        SetColor(MAU_VAN_BAN); std::cout << std::setw(10) << std::left << strNgay; ResetColor();
        SetColor(MAU_BORDER);  std::cout << " | "; ResetColor();
        SetColor(12);
        std::cout << std::setw(12) << std::right << item.soNgayQuaHan;
        ResetColor();
        SetColor(MAU_BORDER);  std::cout << " |\n"; ResetColor();
    }

    inVienBang(VIEN_BANG_QUA_HAN);
    SetColor(MAU_TIEU_DE);
    std::cout << "  Tong so luot sach qua han: " << dsQuaHan->n << "\n";
    ResetColor();

    delete dsQuaHan;
}

// j. In 10 sach co so luot muon nhieu nhat
void inTop10SachMuonNhieuNhat(const DanhSachDauSach& dsDauSach) {
    inTieuDeTrang("TOP 10 DAU SACH MUON NHIEU NHAT");

    if (dsDauSach.n == 0) {
        baoLoi("Thu vien chua co dau sach nao!");
        return;
    }

    DauSach* dsTam[MAX_DAUSACH];
    for (int i = 0; i < dsDauSach.n; ++i) {
        dsTam[i] = dsDauSach.nodes[i];
    }

    // Sap xep giam dan theo soLuotMuon (neu bang nhau thi ten sach tang dan)
    for (int i = 0; i < dsDauSach.n - 1; ++i) {
        int maxIdx = i;
        for (int j = i + 1; j < dsDauSach.n; ++j) {
            if (dsTam[j]->soLuotMuon > dsTam[maxIdx]->soLuotMuon) {
                maxIdx = j;
            } else if (dsTam[j]->soLuotMuon == dsTam[maxIdx]->soLuotMuon) {
                if (soSanhKhongPhanBietHoaThuong(dsTam[j]->tenSach, dsTam[maxIdx]->tenSach) < 0) {
                    maxIdx = j;
                }
            }
        }
        if (maxIdx != i) {
            DauSach* temp = dsTam[i];
            dsTam[i] = dsTam[maxIdx];
            dsTam[maxIdx] = temp;
        }
    }

    int limit = (dsDauSach.n < TOP_SACH_MUON) ? dsDauSach.n : TOP_SACH_MUON;

    inVienBang(VIEN_BANG_TOP10);
    std::cout << "| "; ResetColor();
    SetColor(MAU_TIEU_DE); std::cout << "TOP"; ResetColor();
    SetColor(MAU_BORDER);  std::cout << " |     "; ResetColor();
    SetColor(MAU_TIEU_DE); std::cout << "ISBN"; ResetColor();
    SetColor(MAU_BORDER);  std::cout << "      |              "; ResetColor();
    SetColor(MAU_TIEU_DE); std::cout << "Ten Sach"; ResetColor();
    SetColor(MAU_BORDER);  std::cout << "              |       "; ResetColor();
    SetColor(MAU_TIEU_DE); std::cout << "Tac Gia"; ResetColor();
    SetColor(MAU_BORDER);  std::cout << "        |      "; ResetColor();
    SetColor(MAU_TIEU_DE); std::cout << "The Loai"; ResetColor();
    SetColor(MAU_BORDER);  std::cout << "      | "; ResetColor();
    SetColor(MAU_TIEU_DE); std::cout << "Nam XB"; ResetColor();
    SetColor(MAU_BORDER);  std::cout << " | "; ResetColor();
    SetColor(MAU_TIEU_DE); std::cout << "Tong So Cuon"; ResetColor();
    SetColor(MAU_BORDER);  std::cout << "  | "; ResetColor();
    SetColor(MAU_TIEU_DE); std::cout << "So Luot Muon"; ResetColor();
    SetColor(MAU_BORDER);  std::cout << "   |\n"; ResetColor();
    inVienBang(VIEN_BANG_TOP10);

    for (int i = 0; i < limit; ++i) {
        const DauSach* ds = dsTam[i];
        int tongSoCuon = demSoLuongDMS(ds->dms);

        SetColor(MAU_BORDER);  std::cout << "| "; ResetColor();
        SetColor(MAU_VAN_BAN); std::cout << std::setw(3) << std::right << (i + 1); ResetColor();
        SetColor(MAU_BORDER);  std::cout << " | "; ResetColor();
        SetColor(MAU_VAN_BAN); std::cout << std::setw(13) << std::left << ds->ISBN; ResetColor();
        SetColor(MAU_BORDER);  std::cout << " | "; ResetColor();
        SetColor(MAU_VAN_BAN); std::cout << std::setw(34) << std::left << ds->tenSach; ResetColor();
        SetColor(MAU_BORDER);  std::cout << " | "; ResetColor();
        SetColor(MAU_VAN_BAN); std::cout << std::setw(20) << std::left << ds->tacGia; ResetColor();
        SetColor(MAU_BORDER);  std::cout << " | "; ResetColor();
        SetColor(MAU_VAN_BAN); std::cout << std::setw(18) << std::left << ds->theLoai; ResetColor();
        SetColor(MAU_BORDER);  std::cout << " | "; ResetColor();
        SetColor(MAU_VAN_BAN); std::cout << std::setw(6) << std::right << ds->namXuatBan; ResetColor();
        SetColor(MAU_BORDER);  std::cout << " | "; ResetColor();
        SetColor(MAU_VAN_BAN); std::cout << std::setw(13) << std::right << tongSoCuon; ResetColor();
        SetColor(MAU_BORDER);  std::cout << " | "; ResetColor();
        SetColor(10);
        std::cout << std::setw(14) << std::right << ds->soLuotMuon;
        ResetColor();
        SetColor(MAU_BORDER);  std::cout << " |\n"; ResetColor();
    }

    inVienBang(VIEN_BANG_TOP10);
}
