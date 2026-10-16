#include "UI.h"
#include "../MuonTra/MuonTra.h"

// In toan bo khung giao dien va cac muc menu lan dau hoac khi quay lai
void inMenuChinh() {
    anConTro(true);

    gotoxy(2, 1);
    inDuongVien(CHIEU_RONG_KHUNG, '=');

    gotoxy(2, 2);
    SetColor(MAU_BORDER);
    std::cout << "|";
    ResetColor();

    SetColor(MAU_TIEU_DE);
    std::string title = "HE THONG QUAN LY THU VIEN";
    int padL = (CHIEU_RONG_KHUNG - (int)title.length()) / 2;
    int padR = CHIEU_RONG_KHUNG - (int)title.length() - padL;
    std::cout << std::string(padL, ' ') << title << std::string(padR, ' ');
    ResetColor();

    SetColor(MAU_BORDER);
    std::cout << "|";
    ResetColor();

    gotoxy(2, 3);
    inDuongVien(CHIEU_RONG_KHUNG, '=');

    gotoxy(2, 4);
    SetColor(MAU_BORDER);
    std::cout << "|";
    ResetColor();

    SetColor(MAU_HINT);
    std::string hint = "  [LEN]/[XUONG]: Di chuyen  |  [ENTER]: Chon  |  [ESC]: Thoat chuong trinh";
    int hintPad = CHIEU_RONG_KHUNG - (int)hint.length();
    std::cout << hint << (hintPad > 0 ? std::string(hintPad, ' ') : "");
    ResetColor();

    SetColor(MAU_BORDER);
    std::cout << "|";
    ResetColor();

    gotoxy(2, 5);
    inDuongVien(CHIEU_RONG_KHUNG, '-');

    // In 10 muc menu (muc dau tien duoc chon mac dinh)
    for (int i = 0; i < SO_MUC_MENU; ++i) {
        inDongMenu(i, i == 0);
    }

    gotoxy(2, 6 + SO_MUC_MENU);
    inDuongVien(CHIEU_RONG_KHUNG, '=');
    std::cout.flush();
}

// Vong lap dieu huong menu bang phim mui ten, chi co ESC moi thoat (tra ve -1)
int chonMenu() {
#ifdef _WIN32
    FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
#endif
    int viTri = 0;
    while (true) {
        int phim = layPhim();
        if (phim == KEY_UP) {
            int viTriCu = viTri;
            viTri = (viTri - 1 + SO_MUC_MENU) % SO_MUC_MENU;
            inDongMenu(viTriCu, false);
            inDongMenu(viTri, true);
        } else if (phim == KEY_DOWN) {
            int viTriCu = viTri;
            viTri = (viTri + 1) % SO_MUC_MENU;
            inDongMenu(viTriCu, false);
            inDongMenu(viTri, true);
        } else if (phim == KEY_ENTER) {
            return viTri;
        } else if (phim == KEY_ESC) {
            return -1; // Chi co phim ESC moi thoat
        }
    }
}

// Vong lap dieu khien chuong trinh:
// Chi xoa man hinh khi chuyen giao dien (Menu <-> Chuc nang)
void chayChuongTrinh(TreeDocGia& rootDocGia, DanhSachDauSach& dsDauSach) {
    while (true) {
        xoaManHinh();
        inMenuChinh();

        int luaChon = chonMenu();
        anConTro(false);

        // Chi co phim ESC moi thoat chuong trinh
        if (luaChon == -1) {
            xoaManHinh();
            inTieuDeTrang("TAM BIET VA HEN GAP LAI!", CHIEU_RONG_KHUNG);
            return;
        }

        // Chuyen sang man hinh chuc nang -> xoa man hinh
        xoaManHinh();

        switch (luaChon) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                baoCanhBao("Chua trien khai");
                tamDung();
                break;
            case 5:
                muonSach(rootDocGia, dsDauSach);
                tamDung();
                break;
            case 6:
                traHoacMatSach(rootDocGia, dsDauSach);
                tamDung();
                break;
            case 7:
                lietKeSachDangMuon(rootDocGia, dsDauSach);
                tamDung();
                break;
            case 8:
                inDocGiaQuaHanGiamDan(rootDocGia, dsDauSach);
                tamDung();
                break;
            case 9:
                inTop10SachMuonNhieuNhat(dsDauSach);
                tamDung();
                break;
        }
    }
}
