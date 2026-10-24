#include "DauSach.h"
#include <fstream>
#include <algorithm>
#include <cctype>
#include <sstream>
#include <string>
#include <unordered_set>

bool docFileDauSach(DanhSachDauSach& ds, const char* fileName) {
    std::ifstream file(fileName);
    if (!file.is_open()) return false;

    DauSach* dauSachHienTai = nullptr;
    NodeDanhMucSach** cuonSachTiepTheo = nullptr;
    std::unordered_set<std::string> isbnDaDoc;
    for (int i = 0; i < ds.n; ++i) {
        std::string isbn = ds.nodes[i]->ISBN;
        std::transform(isbn.begin(), isbn.end(), isbn.begin(), [](unsigned char c) { return (char)std::tolower(c); });
        isbnDaDoc.insert(isbn);
    }
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string loai, fields[7], token;
        std::getline(ss, loai, '|');
        int idx = 0;
        while (std::getline(ss, token, '|') && idx < 7) fields[idx++] = token;

        if (loai == "D") {
            dauSachHienTai = nullptr;
            cuonSachTiepTheo = nullptr;
        }
        if (loai == "D" && idx == 7 && ds.n < MAX_DAUSACH) {
            DauSach* p = taoDauSach(fields[0].c_str(), fields[1].c_str(),
                std::atoi(fields[2].c_str()), fields[3].c_str(),
                std::atoi(fields[4].c_str()), fields[5].c_str());
            if (p) {
                std::string isbn = p->ISBN;
                std::transform(isbn.begin(), isbn.end(), isbn.begin(), [](unsigned char c) { return (char)std::tolower(c); });
                if (isbnDaDoc.insert(isbn).second) {
                    p->soLuotMuon = std::atoi(fields[6].c_str());
                    ds.nodes[ds.n++] = p;
                    dauSachHienTai = p;
                    cuonSachTiepTheo = &p->dms;
                } else delete p;
            }
        } else if (loai == "C" && idx == 3 && dauSachHienTai) {
            NodeDanhMucSach* p = taoNodeDanhMucSach(fields[0].c_str(),
                std::atoi(fields[1].c_str()), fields[2].c_str());
            if (p) {
                *cuonSachTiepTheo = p;
                cuonSachTiepTheo = &p->pNext;
            }
        } else {
            dauSachHienTai = nullptr;
        }
    }
    std::stable_sort(ds.nodes, ds.nodes + ds.n, [](const DauSach* a, const DauSach* b) {
        return std::strcmp(a->tenSach, b->tenSach) < 0;
    });
    return !file.bad();
}

bool ghiFileDauSach(const DanhSachDauSach& ds, const char* fileName) {
    std::ofstream file(fileName);
    if (!file.is_open()) return false;

    for (int i = 0; i < ds.n; ++i) {
        const DauSach* p = ds.nodes[i];
        if (!p) continue;
        file << "D|" << p->ISBN << "|" << p->tenSach << "|" << p->soTrang << "|"
             << p->tacGia << "|" << p->namXuatBan << "|" << p->theLoai << "|"
             << p->soLuotMuon << '\n';
        for (NodeDanhMucSach* q = p->dms; q; q = q->pNext)
            file << "C|" << q->data.maSach << "|" << q->data.trangThai << "|"
                 << q->data.viTri << '\n';
    }
    file.close();
    return file.good();
}
