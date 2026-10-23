#include "DauSach.h"
#include <fstream>
#include <sstream>

// ============================================================================
// ĐỌC / GHI DANH SÁCH ĐẦU SÁCH (TẬP TIN ĐỘC LẬP: dausach.txt)
// Hàng 1: Tổng số đầu sách
// Từ hàng 2: ISBN|Tên Sách|Số Trang|Tác Giả|Năm XB|Thể Loại|Số Lượt Mượn
// ============================================================================

bool docFileDauSach(DanhSachDauSach& ds, const char* fileName) {
    std::ifstream file(fileName);
    if (!file.is_open()) return false;

    std::string line;
    bool isFirstLine = true;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) continue;

        if (isFirstLine) {
            isFirstLine = false;
            if (line.find('|') == std::string::npos) {
                continue;
            }
        }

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
                if (timDauSachTheoISBN(ds, isbn) != nullptr) {
                    continue;
                }

                DauSach* pDS = taoDauSach(isbn, ten, soTrang, tg, nxb, tl);
                if (pDS != nullptr) {
                    if (idx >= 7) {
                        pDS->soLuotMuon = std::atoi(fields[6].c_str());
                    }
                    pDS->dms = nullptr;
                    themDauSachCoThuTu(ds, pDS);
                }
            }
        }
    }
    file.close();
    return true;
}

bool ghiFileDauSach(const DanhSachDauSach& ds, const char* fileName) {
    std::ofstream file(fileName);
    if (!file.is_open()) return false;

    file << ds.n << "\n";

    for (int i = 0; i < ds.n; ++i) {
        if (ds.nodes[i] != nullptr) {
            const DauSach* p = ds.nodes[i];
            file << p->ISBN << "|"
                 << p->tenSach << "|"
                 << p->soTrang << "|"
                 << p->tacGia << "|"
                 << p->namXuatBan << "|"
                 << p->theLoai << "|"
                 << p->soLuotMuon << "\n";
        }
    }
    file.close();
    return true;
}
