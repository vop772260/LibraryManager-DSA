#include "Library/Structs.h"
#include "DauSach/DauSach.h"
#include "DocGia/DocGia.h"
#include "MuonTra/MuonTra.h"
#include "UI/UI.h"
#include <filesystem>

int main() {
    const char* appDir = GetApplicationDirectory();
    if (appDir && appDir[0] != '\0') {
        std::error_code ec;
        std::filesystem::current_path(appDir, ec);
    }

    TreeDocGia rootDocGia;
    khoiTaoTree(rootDocGia);

    DanhSachDauSach dsDauSach;
    khoiTaoDanhSachDauSach(dsDauSach);

    std::filesystem::create_directories("data");
    if (!std::filesystem::exists(FILE_DATA_DAUSACH)) ghiFileDauSach(dsDauSach, FILE_DATA_DAUSACH);
    if (!std::filesystem::exists(FILE_DATA_DOCGIA)) ghiFileDocGia(rootDocGia, FILE_DATA_DOCGIA);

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
