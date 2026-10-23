#include "MuonTra.h"
#include "../DocGia/DocGia.h"
#include "../DauSach/DauSach.h"
#include <fstream>
#include <sstream>

// ============================================================================
// ĐỌC / GHI DANH SÁCH MƯỢN TRẢ (TẬP TIN ĐỘC LẬP: muontra.txt)
// Định dạng từng dòng: Mã Thẻ|Mã Sách|Ngày Mượn|Ngày Trả|Trạng Thái
// ============================================================================

bool docFileMuonTra(TreeDocGia root, DanhSachDauSach& dsDauSach, const char* fileName) {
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
        std::string fields[5];
        int idx = 0;
        while (std::getline(ss, token, '|') && idx < 5) {
            fields[idx++] = token;
        }

        if (idx >= 5) {
            int maThe = std::atoi(fields[0].c_str());
            const char* maSach = fields[1].c_str();
            const char* strMuon = fields[2].c_str();
            const char* strTra = fields[3].c_str();
            int trangThai = std::atoi(fields[4].c_str());

            NodeDocGia* pNode = timKiemDocGia(root, maThe);
            if (pNode != nullptr) {
                MuonTra mt;
                saoChepChuoi(mt.maSach, maSach, MAX_MASACH);
                docNgayTuChuoi(strMuon, mt.ngayMuon);
                docNgayTuChuoi(strTra, mt.ngayTra);
                mt.trangThai = trangThai;

                themMuonTraVaoCuoi(pNode->data.dsMuonTra, mt);

                // Đồng bộ trạng thái cuốn sách trong Danh Mục Sách
                NodeDanhMucSach* pDMS = nullptr;
                timDauSachTheoMaSach(dsDauSach, mt.maSach, pDMS);
                if (pDMS != nullptr) {
                    if (mt.trangThai == MUON_DANG_MUON) {
                        pDMS->data.trangThai = SACH_DA_MUON;
                    } else if (mt.trangThai == MUON_LAM_MAT) {
                        pDMS->data.trangThai = SACH_THANH_LY;
                    }
                }
            }
        }
    }
    file.close();
    return true;
}

static void ghiMuonTraCuaCayDocGia(TreeDocGia root, std::ofstream& file) {
    if (root == nullptr) return;
    ghiMuonTraCuaCayDocGia(root->pLeft, file);

    for (NodeMuonTra* p = root->data.dsMuonTra; p != nullptr; p = p->pNext) {
        char strMuon[20], strTra[20];
        dinhDangNgay(p->data.ngayMuon, strMuon, sizeof(strMuon));
        dinhDangNgay(p->data.ngayTra, strTra, sizeof(strTra));
        file << root->data.maThe << "|"
             << p->data.maSach << "|"
             << strMuon << "|"
             << strTra << "|"
             << p->data.trangThai << "\n";
    }

    ghiMuonTraCuaCayDocGia(root->pRight, file);
}

bool ghiFileMuonTra(TreeDocGia root, const char* fileName) {
    std::ofstream file(fileName);
    if (!file.is_open()) return false;

    ghiMuonTraCuaCayDocGia(root, file);
    file.close();
    return true;
}
