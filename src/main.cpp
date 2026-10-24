#include "Library/Config.h"
#include "Library/Structs.h"
#include "Library/DateTime.h"
#include "DauSach/DauSach.h"
#include "DocGia/DocGia.h"
#include "MuonTra/MuonTra.h"
#include "UI/UI.h"
#include <filesystem>

int main() {
    TreeDocGia rootDocGia;
    khoiTaoTree(rootDocGia);

    DanhSachDauSach dsDauSach;
    khoiTaoDanhSachDauSach(dsDauSach);

    std::filesystem::create_directories("data");
    if (!std::filesystem::exists(FILE_DATA_DAUSACH)) ghiFileDauSach(dsDauSach, FILE_DATA_DAUSACH);
    if (!std::filesystem::exists(FILE_DATA_DANHMUCSACH)) ghiFileDanhMucSach(dsDauSach, FILE_DATA_DANHMUCSACH);
    if (!std::filesystem::exists(FILE_DATA_DOCGIA)) ghiFileDocGia(rootDocGia, FILE_DATA_DOCGIA);
    if (!std::filesystem::exists(FILE_DATA_MUONTRA)) ghiFileMuonTra(rootDocGia, FILE_DATA_MUONTRA);

    // 1. Nap du lieu tu 4 file rieng biet khi khoi dong chuong trinh
    docFileDauSach(dsDauSach, FILE_DATA_DAUSACH);
    docFileDanhMucSach(dsDauSach, FILE_DATA_DANHMUCSACH);
    docFileDocGia(rootDocGia, FILE_DATA_DOCGIA);
    docFileMuonTra(rootDocGia, dsDauSach, FILE_DATA_MUONTRA);

    // 2. Chay chuong trinh
    chayChuongTrinh(rootDocGia, dsDauSach);

    // 3. Luu du lieu ra 4 file rieng biet khi thoat chuong trinh
    ghiFileDauSach(dsDauSach, FILE_DATA_DAUSACH);
    ghiFileDanhMucSach(dsDauSach, FILE_DATA_DANHMUCSACH);
    ghiFileDocGia(rootDocGia, FILE_DATA_DOCGIA);
    ghiFileMuonTra(rootDocGia, FILE_DATA_MUONTRA);

    giaiPhongTreeDocGia(rootDocGia);
    giaiPhongDanhSachDauSach(dsDauSach);

    return 0;
}

#ifdef _WIN32
#include <windows.h>

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    return main();
}
#endif
