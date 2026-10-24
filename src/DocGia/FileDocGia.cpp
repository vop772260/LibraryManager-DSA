#include "DocGia.h"
#include "../MuonTra/MuonTra.h"
#include <fstream>
#include <sstream>
#include <string>

bool docFileDocGia(TreeDocGia& root, DanhSachDauSach& dsDauSach, const char* fileName) {
    std::ifstream file(fileName);
    if (!file.is_open()) return false;

    NodeDocGia* docGiaHienTai = nullptr;
    NodeMuonTra** luotMuonTiepTheo = nullptr;
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string loai, fields[5], token;
        std::getline(ss, loai, '|');
        int idx = 0;
        while (std::getline(ss, token, '|') && idx < 5) fields[idx++] = token;

        if (loai == "R" && idx == 5) {
            TheDocGia dg;
            dg.maThe = std::atoi(fields[0].c_str());
            saoChepChuoi(dg.ho, fields[1].c_str(), MAX_HO);
            saoChepChuoi(dg.ten, fields[2].c_str(), MAX_TEN);
            saoChepChuoi(dg.phai, fields[3].c_str(), MAX_PHAI);
            dg.trangThai = std::atoi(fields[4].c_str());
            dg.dsMuonTra = nullptr;
            NodeDocGia* p = taoNodeDocGia(dg);
            if (p && themDocGiaVaoCay(&root, p)) {
                docGiaHienTai = p;
                luotMuonTiepTheo = &p->data.dsMuonTra;
            } else {
                delete p;
                docGiaHienTai = nullptr;
                luotMuonTiepTheo = nullptr;
            }
        } else if (loai == "L" && idx == 4 && docGiaHienTai) {
            MuonTra mt;
            saoChepChuoi(mt.maSach, fields[0].c_str(), MAX_MASACH);
            docNgayTuChuoi(fields[1].c_str(), mt.ngayMuon);
            docNgayTuChuoi(fields[2].c_str(), mt.ngayTra);
            mt.trangThai = std::atoi(fields[3].c_str());
            NodeMuonTra* pMuonTra = taoNodeMuonTra(mt);
            if (pMuonTra) {
                *luotMuonTiepTheo = pMuonTra;
                luotMuonTiepTheo = &pMuonTra->pNext;
            }

            NodeDanhMucSach* pDMS = nullptr;
            timDauSachTheoMaSach(dsDauSach, mt.maSach, pDMS);
            if (pDMS) {
                if (mt.trangThai == MUON_DANG_MUON) pDMS->data.trangThai = SACH_DA_MUON;
                else if (mt.trangThai == MUON_LAM_MAT) pDMS->data.trangThai = SACH_THANH_LY;
            }
        } else {
            docGiaHienTai = nullptr;
            luotMuonTiepTheo = nullptr;
        }
    }
    return !file.bad();
}

static void ghiCayDocGiaNLR(TreeDocGia root, std::ofstream& file) {
    if (!root) return;
    const TheDocGia& dg = root->data;
    file << "R|" << dg.maThe << "|" << dg.ho << "|" << dg.ten << "|"
         << dg.phai << "|" << dg.trangThai << '\n';
    for (NodeMuonTra* p = dg.dsMuonTra; p; p = p->pNext) {
        char strMuon[20], strTra[20];
        dinhDangNgay(p->data.ngayMuon, strMuon, sizeof(strMuon));
        dinhDangNgay(p->data.ngayTra, strTra, sizeof(strTra));
        file << "L|" << p->data.maSach << "|" << strMuon << "|" << strTra
             << "|" << p->data.trangThai << '\n';
    }
    ghiCayDocGiaNLR(root->pLeft, file);
    ghiCayDocGiaNLR(root->pRight, file);
}

bool ghiFileDocGia(TreeDocGia root, const char* fileName) {
    std::ofstream file(fileName);
    if (!file.is_open()) return false;
    ghiCayDocGiaNLR(root, file);
    file.close();
    return file.good();
}
