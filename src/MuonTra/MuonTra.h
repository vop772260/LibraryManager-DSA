#pragma once

#include <iostream>
#include <iomanip>
#include <cstdio>
#include "../Library/Config.h"
#include "../Library/Structs.h"
#include "../Library/DateTime.h"
#include "../Library/StringUtil.h"
#include "../DauSach/DauSach.h"
#include "../DocGia/DocGia.h"
#include "../UI/UI.h"

// Tim luot muon dang muon (trangThai == 0) theo ma sach
inline NodeMuonTra* timMuonTraDangMuon(NodeMuonTra* pHead, const char* maSach) {
    if (maSach == nullptr || maSach[0] == '\0') return nullptr;
    for (NodeMuonTra* p = pHead; p != nullptr; p = p->pNext) {
        if (p->data.trangThai == MUON_DANG_MUON && strcmp(p->data.maSach, maSach) == 0) {
            return p;
        }
    }
    return nullptr;
}

// Them luot muon vao cuoi danh sach lien ket
inline void themMuonTraVaoCuoi(NodeMuonTra*& pHead, const MuonTra& mt) {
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
inline bool kiemTraDieuKienMuon(const TheDocGia& dg, const Date& ngayHienTai, char* lyDoLoi, int maxLen) {
    if (dg.trangThai == THE_KHOA) {
        saoChepChuoi(lyDoLoi, "The doc gia dang bi KHOA, khong the muon sach!", maxLen);
        return false;
    }

    if (coSachQuaHan(dg.dsMuonTra, ngayHienTai)) {
        saoChepChuoi(lyDoLoi, "Doc gia dang giu sach qua han (> 7 ngay), khong the muon them!", maxLen);
        return false;
    }

    if (demSachDangMuon(dg.dsMuonTra) >= SO_SACH_MUON_TOI_DA) {
        saoChepChuoi(lyDoLoi, "Doc gia da muon toi da 3 cuon sach, khong the muon them!", maxLen);
        return false;
    }

    return true;
}

// In danh sach cac sach doc gia hien dang muon voi mau border tach rieng biet
inline void inDanhSachSachDangMuon(const TheDocGia& dg, const DanhSachDauSach& dsDauSach) {
    Date ngayHT = layNgayHienTai();
    int count = 0;

    std::cout << "\n";
    inVienBang(VIEN_BANG_DANG_MUON);
    std::cout << "| "; ResetColor();
    SetColor(MAU_TIEU_DE); std::cout << "STT"; ResetColor();
    SetColor(MAU_BORDER);  std::cout << " |       "; ResetColor();
    SetColor(MAU_TIEU_DE); std::cout << "Ma Sach"; ResetColor();
    SetColor(MAU_BORDER);  std::cout << "        |              "; ResetColor();
    SetColor(MAU_TIEU_DE); std::cout << "Ten Sach"; ResetColor();
    SetColor(MAU_BORDER);  std::cout << "              | "; ResetColor();
    SetColor(MAU_TIEU_DE); std::cout << "Ngay Muon"; ResetColor();
    SetColor(MAU_BORDER);  std::cout << "  | "; ResetColor();
    SetColor(MAU_TIEU_DE); std::cout << "So Ngay"; ResetColor();
    SetColor(MAU_BORDER);  std::cout << "  |     "; ResetColor();
    SetColor(MAU_TIEU_DE); std::cout << "Tinh Trang"; ResetColor();
    SetColor(MAU_BORDER);  std::cout << "     |\n"; ResetColor();
    inVienBang(VIEN_BANG_DANG_MUON);

    for (NodeMuonTra* p = dg.dsMuonTra; p != nullptr; p = p->pNext) {
        if (p->data.trangThai == MUON_DANG_MUON) {
            count++;
            char tenSach[MAX_TENSACH];
            layTenSachTheoMa(dsDauSach, p->data.maSach, tenSach, MAX_TENSACH);

            char strNgay[15];
            dinhDangNgay(p->data.ngayMuon, strNgay, sizeof(strNgay));

            int soNgayDaMuon = khoangCachNgay(p->data.ngayMuon, ngayHT);
            int quaHan = tinhSoNgayQuaHan(p->data.ngayMuon, ngayHT);

            char tinhTrang[30];
            if (quaHan > 0) {
                snprintf(tinhTrang, sizeof(tinhTrang), "Qua han %d ngay", quaHan);
            } else {
                saoChepChuoi(tinhTrang, "Trong han", sizeof(tinhTrang));
            }

            SetColor(MAU_BORDER);  std::cout << "| "; ResetColor();
            SetColor(MAU_VAN_BAN); std::cout << std::setw(3) << std::right << count; ResetColor();
            SetColor(MAU_BORDER);  std::cout << " | "; ResetColor();
            SetColor(MAU_VAN_BAN); std::cout << std::setw(20) << std::left << p->data.maSach; ResetColor();
            SetColor(MAU_BORDER);  std::cout << " | "; ResetColor();
            SetColor(MAU_VAN_BAN); std::cout << std::setw(34) << std::left << tenSach; ResetColor();
            SetColor(MAU_BORDER);  std::cout << " | "; ResetColor();
            SetColor(MAU_VAN_BAN); std::cout << std::setw(10) << std::left << strNgay; ResetColor();
            SetColor(MAU_BORDER);  std::cout << " | "; ResetColor();
            SetColor(MAU_VAN_BAN); std::cout << std::setw(8) << std::right << soNgayDaMuon; ResetColor();
            SetColor(MAU_BORDER);  std::cout << " | "; ResetColor();
            if (quaHan > 0) {
                SetColor(12);
                std::cout << std::setw(18) << std::left << tinhTrang;
            } else {
                SetColor(10);
                std::cout << std::setw(18) << std::left << tinhTrang;
            }
            ResetColor();
            SetColor(MAU_BORDER);  std::cout << " |\n"; ResetColor();
        }
    }

    if (count == 0) {
        SetColor(MAU_BORDER);
        std::cout << "|                 (Doc gia hien khong muon cuon sach nao)                                           |\n";
        ResetColor();
    }
    inVienBang(VIEN_BANG_DANG_MUON);
    SetColor(MAU_TIEU_DE);
    std::cout << "  Tong so sach dang muon: " << count << "/" << SO_SACH_MUON_TOI_DA << "\n";
    ResetColor();
}

// Ham de quy thu thap thong tin doc gia qua han tu cay BST
inline void thuThapDocGiaQuaHan(TreeDocGia root, const DanhSachDauSach& dsDauSach, const Date& ngayHT, DanhSachQuaHan& dsQuaHan) {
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

bool muonSach(TreeDocGia rootDocGia, DanhSachDauSach& dsDauSach);

bool traHoacMatSach(TreeDocGia rootDocGia, DanhSachDauSach& dsDauSach);

void lietKeSachDangMuon(TreeDocGia rootDocGia, const DanhSachDauSach& dsDauSach, int maThe = -1);

void inDocGiaQuaHanGiamDan(TreeDocGia rootDocGia, const DanhSachDauSach& dsDauSach);

void inTop10SachMuonNhieuNhat(const DanhSachDauSach& dsDauSach);
