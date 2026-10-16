#include "DocGia.h"
#include <fstream>
#include <sstream>

// Doc danh sach doc gia tu file va chen vao cay BST
bool docFileDocGia(TreeDocGia& root, const char* fileName) {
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
            TheDocGia dg;
            dg.maThe = std::atoi(fields[0].c_str());
            saoChepChuoi(dg.ho, fields[1].c_str(), MAX_HO);
            saoChepChuoi(dg.ten, fields[2].c_str(), MAX_TEN);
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

// Ham de quy duyet cay BST theo NLR (Pre-order) de ghi ra file:
// Ghi goc truoc roi den cay con trai, cay con phai giup bao toan cau truc can bang
// khi nap lai tu file vao cay, tranh suy bien thanh danh sach lien ket (khong ghi tang dan LNR)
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

// Ghi toan bo cay doc gia ra file theo thu tu NLR
bool ghiFileDocGia(TreeDocGia root, const char* fileName) {
    std::ofstream file(fileName);
    if (!file.is_open()) return false;
    ghiCayDocGiaNLR(root, file);
    file.close();
    return true;
}
