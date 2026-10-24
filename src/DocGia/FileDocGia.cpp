#include "DocGia.h"
#include "../DauSach/DauSach.h"
#include <fstream>
#include <sstream>
#include <string>

bool docFileDocGia(TreeDocGia& root, DanhSachDauSach& dsDauSach, const char* fileName) {
    std::ifstream file(fileName);
    if (!file.is_open()) return false;

    std::string line;
    if (!std::getline(file, line)) return file.eof();
    int soDocGia = std::atoi(line.c_str());
    if (soDocGia < 0) return false;

    for (int i = 0; i < soDocGia; ++i) {
        if (!std::getline(file, line)) return false;
        if (!line.empty() && line.back() == '\r') line.pop_back();

        std::stringstream ss(line);
        std::string fields[6], token;
        int idx = 0;
        while (std::getline(ss, token, '|') && idx < 6) fields[idx++] = token;
        if (idx != 6) return false;

        int soLuotMuon = std::atoi(fields[5].c_str());
        if (soLuotMuon < 0) return false;
        TheDocGia dg;
        dg.maThe = std::atoi(fields[0].c_str());
        saoChepChuoi(dg.ho, fields[1].c_str(), MAX_HO);
        saoChepChuoi(dg.ten, fields[2].c_str(), MAX_TEN);
        saoChepChuoi(dg.phai, fields[3].c_str(), MAX_PHAI);
        dg.trangThai = std::atoi(fields[4].c_str());
        dg.dsMuonTra = nullptr;
        NodeDocGia* pDG = taoNodeDocGia(dg);
        if (!pDG || !themDocGiaVaoCay(&root, pDG)) {
            delete pDG;
            pDG = nullptr;
        }

        NodeMuonTra** luotTiepTheo = pDG ? &pDG->data.dsMuonTra : nullptr;
        for (int j = 0; j < soLuotMuon; ++j) {
            if (!std::getline(file, line)) return false;
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (!luotTiepTheo) continue;

            std::stringstream luotStream(line);
            std::string luotFields[4];
            idx = 0;
            while (std::getline(luotStream, token, '|') && idx < 4) luotFields[idx++] = token;
            if (idx != 4) continue;
            MuonTra mt;
            saoChepChuoi(mt.maSach, luotFields[0].c_str(), MAX_MASACH);
            docNgayTuChuoi(luotFields[1].c_str(), mt.ngayMuon);
            docNgayTuChuoi(luotFields[2].c_str(), mt.ngayTra);
            mt.trangThai = std::atoi(luotFields[3].c_str());
            NodeMuonTra* pMuonTra = taoNodeMuonTra(mt);
            if (pMuonTra) {
                *luotTiepTheo = pMuonTra;
                luotTiepTheo = &pMuonTra->pNext;
            }

            NodeDanhMucSach* pDMS = nullptr;
            timDauSachTheoMaSach(dsDauSach, mt.maSach, pDMS);
            if (pDMS) {
                if (mt.trangThai == MUON_DANG_MUON) pDMS->data.trangThai = SACH_DA_MUON;
                else if (mt.trangThai == MUON_LAM_MAT) pDMS->data.trangThai = SACH_THANH_LY;
            }
        }
    }
    return !file.bad();
}

static void ghiCayDocGiaNLR(TreeDocGia root, std::ofstream& file) {
    if (!root) return;
    const TheDocGia& dg = root->data;
    int soLuotMuon = 0;
    for (NodeMuonTra* p = dg.dsMuonTra; p; p = p->pNext) ++soLuotMuon;
    file << dg.maThe << "|" << dg.ho << "|" << dg.ten << "|"
         << dg.phai << "|" << dg.trangThai << "|" << soLuotMuon << '\n';
    for (NodeMuonTra* p = dg.dsMuonTra; p; p = p->pNext) {
        char strMuon[20], strTra[20];
        dinhDangNgay(p->data.ngayMuon, strMuon, sizeof(strMuon));
        dinhDangNgay(p->data.ngayTra, strTra, sizeof(strTra));
        file << p->data.maSach << "|" << strMuon << "|" << strTra
             << "|" << p->data.trangThai << '\n';
    }
    ghiCayDocGiaNLR(root->pLeft, file);
    ghiCayDocGiaNLR(root->pRight, file);
}

bool ghiFileDocGia(TreeDocGia root, const char* fileName) {
    std::ofstream file(fileName);
    if (!file.is_open()) return false;
    file << demSoDocGia(root) << '\n';
    ghiCayDocGiaNLR(root, file);
    file.close();
    return file.good();
}
