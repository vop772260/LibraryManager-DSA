#include <iostream>
#include "Library/Config.h"
#include "Library/Structs.h"
#include "Library/DateTime.h"
#include "DauSach/DauSach.h"
#include "DocGia/DocGia.h"
#include "MuonTra/MuonTra.h"
#include "UI/UI.h"

int main() {
    TreeDocGia rootDocGia;
    khoiTaoTree(rootDocGia);

    DanhSachDauSach dsDauSach;
    khoiTaoDanhSachDauSach(dsDauSach);

    // 1. Nap du lieu tu file khi khoi dong chuong trinh
    docFileDauSach(dsDauSach, FILE_DATA_DAUSACH);
    docFileDocGia(rootDocGia, FILE_DATA_DOCGIA);

    // 2. Chay chuong trinh
    chayChuongTrinh(rootDocGia, dsDauSach);

    // 3. Luu du lieu ra file khi thoat chuong trinh
    ghiFileDauSach(dsDauSach, FILE_DATA_DAUSACH);
    ghiFileDocGia(rootDocGia, FILE_DATA_DOCGIA);

    giaiPhongTreeDocGia(rootDocGia);
    giaiPhongDanhSachDauSach(dsDauSach);

    return 0;
}
