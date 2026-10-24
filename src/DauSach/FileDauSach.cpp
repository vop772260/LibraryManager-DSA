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

    std::unordered_set<std::string> isbnDaDoc;
    for (int i = 0; i < ds.n; ++i) {
        std::string isbn = ds.nodes[i]->ISBN;
        std::transform(isbn.begin(), isbn.end(), isbn.begin(), [](unsigned char c) { return (char)std::tolower(c); });
        isbnDaDoc.insert(isbn);
    }
    std::string line;
    if (!std::getline(file, line)) return file.eof();
    int soDauSach = std::atoi(line.c_str());
    if (soDauSach < 0) return false;

    for (int i = 0; i < soDauSach; ++i) {
        if (!std::getline(file, line)) return false;
        if (!line.empty() && line.back() == '\r') line.pop_back();

        std::stringstream ss(line);
        std::string fields[8], token;
        int idx = 0;
        while (std::getline(ss, token, '|') && idx < 8) fields[idx++] = token;
        if (idx != 8) return false;

        int soCuon = std::atoi(fields[7].c_str());
        if (soCuon < 0) return false;
        DauSach* pDS = nullptr;
        if (ds.n < MAX_DAUSACH) {
            pDS = taoDauSach(fields[0].c_str(), fields[1].c_str(),
                std::atoi(fields[2].c_str()), fields[3].c_str(),
                std::atoi(fields[4].c_str()), fields[5].c_str());
            if (pDS) {
                std::string isbn = pDS->ISBN;
                std::transform(isbn.begin(), isbn.end(), isbn.begin(), [](unsigned char c) { return (char)std::tolower(c); });
                if (isbnDaDoc.insert(isbn).second) {
                    pDS->soLuotMuon = std::atoi(fields[6].c_str());
                    ds.nodes[ds.n++] = pDS;
                } else {
                    delete pDS;
                    pDS = nullptr;
                }
            }
        }

        NodeDanhMucSach** cuonTiepTheo = pDS ? &pDS->dms : nullptr;
        for (int j = 0; j < soCuon; ++j) {
            if (!std::getline(file, line)) return false;
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (!cuonTiepTheo) continue;

            std::stringstream cuonStream(line);
            std::string cuonFields[3];
            idx = 0;
            while (std::getline(cuonStream, token, '|') && idx < 3) cuonFields[idx++] = token;
            if (idx == 3) {
                NodeDanhMucSach* p = taoNodeDanhMucSach(cuonFields[0].c_str(),
                    std::atoi(cuonFields[1].c_str()), cuonFields[2].c_str());
                if (p) {
                    *cuonTiepTheo = p;
                    cuonTiepTheo = &p->pNext;
                }
            }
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

    file << ds.n << '\n';
    for (int i = 0; i < ds.n; ++i) {
        const DauSach* p = ds.nodes[i];
        if (!p) continue;
        file << p->ISBN << "|" << p->tenSach << "|" << p->soTrang << "|"
             << p->tacGia << "|" << p->namXuatBan << "|" << p->theLoai << "|"
             << p->soLuotMuon << "|" << demSoLuongDMS(p->dms) << '\n';
        for (NodeDanhMucSach* q = p->dms; q; q = q->pNext)
            file << q->data.maSach << "|" << q->data.trangThai << "|"
                 << q->data.viTri << '\n';
    }
    file.close();
    return file.good();
}
