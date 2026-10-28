#include "Library/Structs.h"
#include "DauSach/DauSach.h"
#include "DocGia/DocGia.h"
#include "MuonTra/MuonTra.h"
#include "UI/UI.h"

#include <cstdio>
#include <cstring>

#ifdef _WIN32
    #include <windows.h>
    #include <direct.h>
    static void chuyenThuMucUngDung() {
        char path[MAX_PATH];
        if (GetModuleFileNameA(NULL, path, MAX_PATH) > 0) {
            char* lastSlash = strrchr(path, '\\');
            if (!lastSlash) lastSlash = strrchr(path, '/');
            if (lastSlash) {
                *lastSlash = '\0';
                _chdir(path);
            }
        }
    }
    static void taoThuMucData() {
        _mkdir("data");
    }
#else
    #include <unistd.h>
    #include <sys/stat.h>
    #include <sys/types.h>
    static void chuyenThuMucUngDung() {
        char path[1024];
        ssize_t len = readlink("/proc/self/exe", path, sizeof(path) - 1);
        if (len > 0) {
            path[len] = '\0';
            char* lastSlash = strrchr(path, '/');
            if (lastSlash) {
                *lastSlash = '\0';
                chdir(path);
            }
        }
    }
    static void taoThuMucData() {
        mkdir("data", 0755);
    }
#endif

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
