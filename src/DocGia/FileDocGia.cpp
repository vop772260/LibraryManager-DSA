#include "DocGia.h"
#include <fstream>
#include <sstream>

// ============================================================================
// ĐỌC / GHI DANH SÁCH ĐỘC GIẢ (TẬP TIN ĐỘC LẬP: docgia.txt)
// Hàng 1: Tổng số độc giả
// Từ hàng 2: Mã Thẻ|Họ|Tên|Phái|Trạng Thái Thẻ (Theo thứ tự NLR)
// ============================================================================

bool docFileDocGia(TreeDocGia& root, const char* fileName) {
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

        // Nếu là dòng đầu tiên và không chứa '|' thì đó là tổng số độc giả
        if (isFirstLine) {
            isFirstLine = false;
            if (line.find('|') == std::string::npos) {
                continue;
            }
        }

        std::stringstream ss(line);
        std::string token;
        std::string fields[5];
        int idx = 0;
        while (std::getline(ss, token, '|') && idx < 5) {
            fields[idx++] = token;
        }

        if (idx >= 5) {
            TheDocGia dg;
            dg.maThe = std::atoi(fields[0].c_str());
            if (tachHoVaTen(fields[1].c_str(), fields[2].c_str(), dg.ho, MAX_HO, dg.ten, MAX_TEN) != TACH_TEN_OK) {
                saoChepChuoi(dg.ho, fields[1].c_str(), MAX_HO);
                saoChepChuoi(dg.ten, fields[2].c_str(), MAX_TEN);
            }
            saoChepChuoi(dg.phai, fields[3].c_str(), MAX_PHAI);
            dg.trangThai = std::atoi(fields[4].c_str());
            dg.dsMuonTra = nullptr;

            NodeDocGia* pNode = taoNodeDocGia(dg);
            if (pNode != nullptr) {
                themDocGiaVaoCay(&root, pNode);
            }
        }
    }
    file.close();
    return true;
}

// Ghi cây BST theo thứ tự NLR (Pre-order) để bảo toàn cấu trúc cây cân bằng khi nạp lại
static void ghiCayDocGiaNLR(TreeDocGia root, std::ofstream& file) {
    if (root == nullptr) return;
    file << root->data.maThe << "|"
         << root->data.ho << "|"
         << root->data.ten << "|"
         << root->data.phai << "|"
         << root->data.trangThai << "\n";
    ghiCayDocGiaNLR(root->pLeft, file);
    ghiCayDocGiaNLR(root->pRight, file);
}

bool ghiFileDocGia(TreeDocGia root, const char* fileName) {
    std::ofstream file(fileName);
    if (!file.is_open()) return false;

    // Hàng 1: Lưu tổng số độc giả
    file << demSoDocGia(root) << "\n";

    ghiCayDocGiaNLR(root, file);
    file.close();
    return true;
}
