#include "DauSach.h"
#include <fstream>
#include <sstream>

// Doc danh sach dau sach tu file
bool docFileDauSach(DanhSachDauSach& ds, const char* fileName) {
    std::ifstream file(fileName);
    if (!file.is_open()) return false;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string token;
        std::string fields[7];
        int idx = 0;
        while (std::getline(ss, token, '|') && idx < 7) {
            fields[idx++] = token;
        }

        if (idx >= 6) {
            char isbn[MAX_ISBN];
            char ten[MAX_TENSACH];
            char tg[MAX_TACGIA];
            char tl[MAX_THELOAI];

            saoChepChuoi(isbn, fields[0].c_str(), MAX_ISBN);
            saoChepChuoi(ten, fields[1].c_str(), MAX_TENSACH);
            int soTrang = std::atoi(fields[2].c_str());
            saoChepChuoi(tg, fields[3].c_str(), MAX_TACGIA);
            int nxb = std::atoi(fields[4].c_str());
            saoChepChuoi(tl, fields[5].c_str(), MAX_THELOAI);

            if (ds.n < MAX_DAUSACH) {
                DauSach* pDS = taoDauSach(isbn, ten, soTrang, tg, nxb, tl);
                if (pDS != nullptr) {
                    if (idx >= 7) {
                        pDS->soLuotMuon = std::atoi(fields[6].c_str());
                    }
                    // Tu dong tao 3 cuon sach cho dau sach
                    for (int c = 1; c <= 3; ++c) {
                        char maSach[MAX_MASACH];
                        char viTri[MAX_VITRI];
                        snprintf(maSach, sizeof(maSach), "%s-%02d", isbn, c);
                        snprintf(viTri, sizeof(viTri), "Ke %c-%02d", 'A' + (ds.n % 6), c);
                        NodeDanhMucSach* pDMS = taoNodeDanhMucSach(maSach, SACH_CHO_MUON, viTri);
                        if (pDMS != nullptr) {
                            if (pDS->dms == nullptr) {
                                pDS->dms = pDMS;
                            } else {
                                NodeDanhMucSach* temp = pDS->dms;
                                while (temp->pNext != nullptr) {
                                    temp = temp->pNext;
                                }
                                temp->pNext = pDMS;
                            }
                        }
                    }
                    ds.nodes[ds.n++] = pDS;
                }
            }
        }
    }
    file.close();
    return true;
}

// Ghi danh sach dau sach ra file
bool ghiFileDauSach(const DanhSachDauSach& ds, const char* fileName) {
    std::ofstream file(fileName);
    if (!file.is_open()) return false;

    for (int i = 0; i < ds.n; ++i) {
        if (ds.nodes[i] != nullptr) {
            const DauSach* p = ds.nodes[i];
            file << p->ISBN << "|"
                 << p->tenSach << "|"
                 << p->soTrang << "|"
                 << p->tacGia << "|"
                 << p->namXuatBan << "|"
                 << p->theLoai << "\n";
        }
    }
    file.close();
    return true;
}
