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
    if (!std::filesystem::exists(FILE_DATA_DOCGIA)) ghiFileDocGia(rootDocGia, FILE_DATA_DOCGIA);

    // Nạp dữ liệu từ hai file theo nhóm
    docFileDauSach(dsDauSach, FILE_DATA_DAUSACH);
    docFileDocGia(rootDocGia, dsDauSach, FILE_DATA_DOCGIA);

    // 2. Chay chuong trinh
    chayChuongTrinh(rootDocGia, dsDauSach);

    // Lưu dữ liệu vào hai file theo nhóm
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
