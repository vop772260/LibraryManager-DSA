#include "Library/Structs.h"
#include "DauSach/DauSach.h"
#include "DocGia/DocGia.h"
#include "MuonTra/MuonTra.h"
#include "UI/UI.h"

#include <cstdio>
#include <cstring>

static void chuyenThuMucUngDung() {
    const char* appDir = GetApplicationDirectory();
    if (appDir && appDir[0] != '\0') {
        ChangeDirectory(appDir);
    }
}

static void taoThuMucData() {
    if (!DirectoryExists("data")) {
        MakeDirectory("data");
    }
}

static bool tepTonTai(const char* duongDan) {
    if (!duongDan || duongDan[0] == '\0') return false;
    FILE* f = fopen(duongDan, "rb");
    if (f) {
        fclose(f);
        return true;
    }
    return false;
}

int main() {
    chuyenThuMucUngDung();
    khoiTaoDanhSachMaThe();

    TreeDocGia rootDocGia;
    khoiTaoTree(rootDocGia);

    DanhSachDauSach dsDauSach;
    khoiTaoDanhSachDauSach(dsDauSach);

    taoThuMucData();
    if (!tepTonTai(FILE_DATA_DAUSACH)) ghiFileDauSach(dsDauSach, FILE_DATA_DAUSACH);
    if (!tepTonTai(FILE_DATA_DOCGIA)) ghiFileDocGia(rootDocGia, FILE_DATA_DOCGIA);

    // Nap du lieu he thong tu file
    docFileDauSach(dsDauSach, FILE_DATA_DAUSACH);
    docFileDocGia(rootDocGia, FILE_DATA_DOCGIA);
    doiSoatDuLieuHeThong(rootDocGia, dsDauSach);

    // Chay chuong trinh
    chayChuongTrinh(rootDocGia, dsDauSach);

    // Luu du lieu he thong vao file
    ghiFileDauSach(dsDauSach, FILE_DATA_DAUSACH);
    ghiFileDocGia(rootDocGia, FILE_DATA_DOCGIA);

    giaiPhongTreeDocGia(rootDocGia);
    giaiPhongDanhSachDauSach(dsDauSach);

    return 0;
}

#ifdef _WIN32
extern "C" int __stdcall WinMain(void*, void*, char*, int) {
    return main();
}
#endif
