#include "DocGia.h"
#include "../MuonTra/MuonTra.h"
#include <cstdio>
#include <cstring>
#include <cstdlib>

bool docFileDocGia(TreeDocGia& nutGoc, const char* tenTepTin) {
    FILE* file = fopen(tenTepTin, "r");
    if (!file) {
        khoiTaoDanhSachMaThe();
        return false;
    }

    char line[1024];
    if (!docDongTepTin(file, line, sizeof(line))) {
        khoiTaoDanhSachMaThe();
        fclose(file);
        return true;
    }

    int soDocGia = std::atoi(line);
    if (soDocGia < 0) {
        khoiTaoDanhSachMaThe();
        fclose(file);
        return false;
    }

    // Doc hang thu 2: Trang thai bo cap ma the tu dong
    if (!docTrangThaiMaThe(file)) {
        fclose(file);
        return false;
    }

    int c;
    while ((c = fgetc(file)) != EOF && c != '\n') {}

    for (int i = 0; i < soDocGia; ++i) {
        if (!docDongTepTin(file, line, sizeof(line))) {
            fclose(file);
            return false;
        }

        char* cacTruongThongTin[6];
        int chiSoTruong = tachCacTruongChuoi(line, cacTruongThongTin, 6, '|');
        if (chiSoTruong != 6) {
            fclose(file);
            return false;
        }

        int soLuotMuon = std::atoi(cacTruongThongTin[5]);
        if (soLuotMuon < 0) {
            fclose(file);
            return false;
        }

        TheDocGia theDocGia;
        theDocGia.maThe = std::atoi(cacTruongThongTin[0]);
        saoChepChuoi(theDocGia.ho, cacTruongThongTin[1], MAX_HO);
        saoChepChuoi(theDocGia.ten, cacTruongThongTin[2], MAX_TEN);
        saoChepChuoi(theDocGia.phai, cacTruongThongTin[3], MAX_PHAI);
        theDocGia.trangThai = std::atoi(cacTruongThongTin[4]);
        theDocGia.dsMuonTra = nullptr;
        NodeDocGia* nutDocGia = taoNodeDocGia(theDocGia);
        if (!nutDocGia || !themDocGiaVaoCay(&nutGoc, nutDocGia)) {
            delete nutDocGia;
            nutDocGia = nullptr;
        }

        if (nutDocGia) {
            if (!docDanhSachMuonTraFile(file, nutDocGia->data.dsMuonTra, soLuotMuon)) {
                fclose(file);
                return false;
            }
        } else {
            // Neu khong tao duoc node doc gia, bo qua cac dong muon tra
            char dongBoQua[1024];
            for (int j = 0; j < soLuotMuon; ++j) {
                if (!docDongTepTin(file, dongBoQua, sizeof(dongBoQua))) break;
            }
        }
    }

    capNhatMaxSoNutDocGia(nutGoc);

    fclose(file);
    return true;
}

static void ghiCayDocGiaNLR(TreeDocGia nutGoc, FILE* file) {
    if (!nutGoc) return;
    const TheDocGia& theDocGia = nutGoc->data;
    int soLuotMuon = 0;
    for (NodeMuonTra* nutMuonTra = theDocGia.dsMuonTra; nutMuonTra; nutMuonTra = nutMuonTra->pNext) ++soLuotMuon;
    fprintf(file, "%d|%s|%s|%s|%d|%d\n", theDocGia.maThe, theDocGia.ho, theDocGia.ten,
            theDocGia.phai, theDocGia.trangThai, soLuotMuon);
    ghiDanhSachMuonTraFile(file, theDocGia.dsMuonTra);
    ghiCayDocGiaNLR(nutGoc->pLeft, file);
    ghiCayDocGiaNLR(nutGoc->pRight, file);
}

bool ghiFileDocGia(TreeDocGia nutGoc, const char* tenTepTin) {
    FILE* file = fopen(tenTepTin, "w");
    if (!file) return false;

    khoiTaoDanhSachMaThe();

    // Hang 1: So luong doc gia
    fprintf(file, "%d\n", demSoLuongDocGia(nutGoc));

    // Hang 2: Trang thai bo cap ma the tu dong
    ghiTrangThaiMaThe(file);

    ghiCayDocGiaNLR(nutGoc, file);
    fclose(file);
    return true;
}
