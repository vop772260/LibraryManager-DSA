#include "DauSach.h"
#include <fstream>
#include <sstream>

// ============================================================================
// ĐỌC / GHI DANH MỤC SÁCH (TẬP TIN ĐỘC LẬP: danhmucsach.txt)
// Định dạng từng dòng: ISBN|Mã Sách|Trạng Thái|Vị Trí
// ============================================================================

bool docFileDanhMucSach(DanhSachDauSach& ds, const char* fileName) {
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
        std::string fields[4];
        int idx = 0;
        while (std::getline(ss, token, '|') && idx < 4) {
            fields[idx++] = token;
        }

        if (idx >= 4) {
            const char* isbn = fields[0].c_str();
            const char* maSach = fields[1].c_str();
            int trangThai = std::atoi(fields[2].c_str());
            const char* viTri = fields[3].c_str();

            DauSach* pDS = timDauSachTheoISBN(ds, isbn);
            if (pDS != nullptr) {
                // Kiểm tra tránh trùng mã sách trong danh mục của đầu sách này
                if (timDMSTheoMaSach(pDS->dms, maSach) == nullptr) {
                    NodeDanhMucSach* pDMS = taoNodeDanhMucSach(maSach, trangThai, viTri);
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
            }
        }
    }
    file.close();
    return true;
}

bool ghiFileDanhMucSach(const DanhSachDauSach& ds, const char* fileName) {
    std::ofstream file(fileName);
    if (!file.is_open()) return false;

    for (int i = 0; i < ds.n; ++i) {
        if (ds.nodes[i] != nullptr) {
            const DauSach* p = ds.nodes[i];
            for (NodeDanhMucSach* q = p->dms; q != nullptr; q = q->pNext) {
                file << p->ISBN << "|"
                     << q->data.maSach << "|"
                     << q->data.trangThai << "|"
                     << q->data.viTri << "\n";
            }
        }
    }
    file.close();
    return true;
}
