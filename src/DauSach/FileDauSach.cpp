#include "DauSach.h"
#include <cstdio>
#include <cstring>
#include <cstdlib>

bool docFileDauSach(DanhSachDauSach& dsDauSach, const char* tenTepTin) {
    FILE* file = fopen(tenTepTin, "r");
    if (!file) return false;

    char line[1024];
    if (!docDongTepTin(file, line, sizeof(line))) {
        fclose(file);
        return true;
    }

    int soDauSach = std::atoi(line);
    if (soDauSach < 0) {
        fclose(file);
        return false;
    }

    for (int i = 0; i < soDauSach; ++i) {
        if (!docDongTepTin(file, line, sizeof(line))) {
            fclose(file);
            return false;
        }

        char* cacTruongThongTin[8];
        int chiSoTruong = tachCacTruongChuoi(line, cacTruongThongTin, 8, '|');
        if (chiSoTruong != 8) {
            fclose(file);
            return false;
        }

        int soCuon = std::atoi(cacTruongThongTin[7]);
        if (soCuon < 0) {
            fclose(file);
            return false;
        }

        DauSach* dauSachMoi = nullptr;
        if (dsDauSach.n < MAX_DAUSACH && !isbnDaTonTai(dsDauSach, cacTruongThongTin[0])) {
            dauSachMoi = taoDauSach(cacTruongThongTin[0], cacTruongThongTin[1],
                std::atoi(cacTruongThongTin[2]), cacTruongThongTin[3],
                std::atoi(cacTruongThongTin[4]), cacTruongThongTin[5]);
            if (dauSachMoi) {
                dauSachMoi->soLuotMuon = std::atoi(cacTruongThongTin[6]);
                if (!themDauSachCoThuTu(dsDauSach, dauSachMoi)) {
                    giaiPhongDMS(dauSachMoi->dms);
                    delete dauSachMoi;
                    dauSachMoi = nullptr;
                }
            }
        }

        NodeDanhMucSach** conTroCuonTiepTheo = dauSachMoi ? &dauSachMoi->dms : nullptr;
        for (int j = 0; j < soCuon; ++j) {
            if (!docDongTepTin(file, line, sizeof(line))) {
                fclose(file);
                return false;
            }
            if (!conTroCuonTiepTheo) continue;

            char* truongThongTinCuon[3];
            int chiSoCuon = tachCacTruongChuoi(line, truongThongTinCuon, 3, '|');
            if (chiSoCuon == 3) {
                NodeDanhMucSach* nutDanhMucMoi = taoNodeDanhMucSach(truongThongTinCuon[0],
                    std::atoi(truongThongTinCuon[1]), truongThongTinCuon[2]);
                if (nutDanhMucMoi) {
                    *conTroCuonTiepTheo = nutDanhMucMoi;
                    conTroCuonTiepTheo = &nutDanhMucMoi->pNext;
                }
            }
        }
    }

    fclose(file);
    huyChiMuc();
    return true;
}

bool ghiFileDauSach(const DanhSachDauSach& dsDauSach, const char* tenTepTin) {
    FILE* file = fopen(tenTepTin, "w");
    if (!file) return false;

    fprintf(file, "%d\n", dsDauSach.n);
    for (int i = 0; i < dsDauSach.n; ++i) {
        const DauSach* dauSach = dsDauSach.nodes[i];
        if (!dauSach) continue;
        fprintf(file, "%s|%s|%d|%s|%d|%s|%d|%d\n",
                dauSach->ISBN, dauSach->tenSach, dauSach->soTrang,
                dauSach->tacGia, dauSach->namXuatBan, dauSach->theLoai,
                dauSach->soLuotMuon, demSoLuongDMS(dauSach->dms));
        for (NodeDanhMucSach* nutDMS = dauSach->dms; nutDMS; nutDMS = nutDMS->pNext) {
            fprintf(file, "%s|%d|%s\n", nutDMS->data.maSach, nutDMS->data.trangThai, nutDMS->data.viTri);
        }
    }

    fclose(file);
    return true;
}
