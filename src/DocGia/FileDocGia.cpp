#include "DocGia.h"
#include <cstdio>
#include <cstring>
#include <cstdlib>

static void timMaxIndexMaThe(TreeDocGia nutGoc, int& chiSoLonNhat) {
    if (nutGoc == nullptr) return;
    int maThe = nutGoc->data.maThe;
    for (int i = 0; i < MAX_DOCGIA; ++i) {
        if (dsMaTheTrungVi[i] == maThe) {
            if (i > chiSoLonNhat) chiSoLonNhat = i;
            break;
        }
    }
    timMaxIndexMaThe(nutGoc->pLeft, chiSoLonNhat);
    timMaxIndexMaThe(nutGoc->pRight, chiSoLonNhat);
}

static int tachCacTruongDocGia(char* dong, char* cacTruong[], int maxTruong, char delim = '|') {
    if (dong == nullptr || cacTruong == nullptr || maxTruong <= 0) return 0;
    int soTruong = 0;
    cacTruong[soTruong++] = dong;
    for (int i = 0; dong[i] != '\0'; ++i) {
        if (dong[i] == delim) {
            dong[i] = '\0';
            if (soTruong < maxTruong) {
                cacTruong[soTruong++] = dong + i + 1;
            }
        }
    }
    return soTruong;
}

static bool docDongTepTin(FILE* f, char* buffer, int maxLen) {
    if (!fgets(buffer, maxLen, f)) return false;
    int len = (int)strlen(buffer);
    while (len > 0 && (buffer[len - 1] == '\r' || buffer[len - 1] == '\n')) {
        buffer[--len] = '\0';
    }
    return true;
}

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

    // Doc hang thu 2: so dau tien la con tro, sau do la toan bo mang ma the
    bool daDocHang2 = false;
    char lineDauTienDocGia[1024] = {0};
    bool coLineDauTienDocGia = false;

    char* line2 = new (std::nothrow) char[131072];
    if (line2 && docDongTepTin(file, line2, 131072)) {
        // Kiem tra neu file kieu cu khong co hang 2 ma la dong thong tin doc gia (chua '|')
        if (strchr(line2, '|') != nullptr) {
            saoChepChuoi(lineDauTienDocGia, line2, sizeof(lineDauTienDocGia));
            coLineDauTienDocGia = true;
        } else {
            char* p = line2;
            char* endptr = nullptr;
            long conTro = strtol(p, &endptr, 10);
            if (endptr != p) {
                p = endptr;
                int count = 0;
                while (count < MAX_DOCGIA) {
                    long val = strtol(p, &endptr, 10);
                    if (endptr == p) break;
                    dsMaTheTrungVi[count++] = (int)val;
                    p = endptr;
                }
                if (count == MAX_DOCGIA) {
                    conTroMaThe = (conTro >= 0 && conTro <= MAX_DOCGIA) ? (int)conTro : 0;
                    daKhoiTaoDsMaThe = true;
                    daDocHang2 = true;
                }
            }
        }
    }
    delete[] line2;

    if (!daDocHang2) {
        khoiTaoDanhSachMaThe();
    }

    for (int i = 0; i < soDocGia; ++i) {
        if (coLineDauTienDocGia) {
            saoChepChuoi(line, lineDauTienDocGia, sizeof(line));
            coLineDauTienDocGia = false;
        } else {
            if (!docDongTepTin(file, line, sizeof(line))) {
                fclose(file);
                return false;
            }
        }

        char* cacTruongThongTin[6];
        int chiSoTruong = tachCacTruongDocGia(line, cacTruongThongTin, 6, '|');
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

        NodeMuonTra** luotTiepTheo = nutDocGia ? &nutDocGia->data.dsMuonTra : nullptr;
        for (int j = 0; j < soLuotMuon; ++j) {
            if (!docDongTepTin(file, line, sizeof(line))) {
                fclose(file);
                return false;
            }
            if (!luotTiepTheo) continue;

            char* cacTruongLuotMuon[4];
            int chiSoMT = tachCacTruongDocGia(line, cacTruongLuotMuon, 4, '|');
            if (chiSoMT != 4) continue;

            MuonTra thongTinMuonTra;
            saoChepChuoi(thongTinMuonTra.maSach, cacTruongLuotMuon[0], MAX_MASACH);
            docNgayTuChuoi(cacTruongLuotMuon[1], thongTinMuonTra.ngayMuon);
            docNgayTuChuoi(cacTruongLuotMuon[2], thongTinMuonTra.ngayTra);
            thongTinMuonTra.trangThai = std::atoi(cacTruongLuotMuon[3]);
            NodeMuonTra* nutMuonTra = taoNodeMuonTra(thongTinMuonTra);
            if (nutMuonTra) {
                *luotTiepTheo = nutMuonTra;
                luotTiepTheo = &nutMuonTra->pNext;
            }
        }
    }

    if (!daDocHang2) {
        int chiSoLonNhat = -1;
        timMaxIndexMaThe(nutGoc, chiSoLonNhat);
        conTroMaThe = chiSoLonNhat + 1;
        if (conTroMaThe < 0) conTroMaThe = 0;
        if (conTroMaThe > MAX_DOCGIA) conTroMaThe = MAX_DOCGIA;
    }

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
    for (NodeMuonTra* nutMuonTra = theDocGia.dsMuonTra; nutMuonTra; nutMuonTra = nutMuonTra->pNext) {
        char chuoiNgayMuon[20], chuoiNgayTra[20];
        dinhDangNgay(nutMuonTra->data.ngayMuon, chuoiNgayMuon, sizeof(chuoiNgayMuon));
        dinhDangNgay(nutMuonTra->data.ngayTra, chuoiNgayTra, sizeof(chuoiNgayTra));
        fprintf(file, "%s|%s|%s|%d\n", nutMuonTra->data.maSach, chuoiNgayMuon, chuoiNgayTra,
                nutMuonTra->data.trangThai);
    }
    ghiCayDocGiaNLR(nutGoc->pLeft, file);
    ghiCayDocGiaNLR(nutGoc->pRight, file);
}

bool ghiFileDocGia(TreeDocGia nutGoc, const char* tenTepTin) {
    FILE* file = fopen(tenTepTin, "w");
    if (!file) return false;

    khoiTaoDanhSachMaThe();

    // Hang 1: So luong doc gia
    fprintf(file, "%d\n", demSoLuongDocGia(nutGoc));

    // Hang 2: So dau tien la con tro, sau do la toan bo mang ma the trung vi
    fprintf(file, "%d", conTroMaThe);
    for (int i = 0; i < MAX_DOCGIA; ++i) {
        fprintf(file, " %d", dsMaTheTrungVi[i]);
    }
    fprintf(file, "\n");

    ghiCayDocGiaNLR(nutGoc, file);
    fclose(file);
    return true;
}
