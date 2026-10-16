#pragma once

#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <cstring>

#ifdef _WIN32
    #include <windows.h>
    #include <conio.h>
#else
    #include <termios.h>
    #include <unistd.h>
    #include <sys/select.h>
#endif

#include "../Library/Config.h"
#include "../Library/Structs.h"
#include "../Library/DateTime.h"
#include "../Library/StringUtil.h"

// Hang so giao dien dung chung
const int CHIEU_RONG_KHUNG = 84;
const int MAU_BORDER       = 11; // Mau Cyan cho khung vien
const int MAU_TIEU_DE      = 14; // Mau Vang sang cho tieu de
const int MAU_VAN_BAN      = 7;  // Mau mac dinh cho noi dung
const int MAU_HINT         = 10; // Mau Xanh la sang cho dong huong dan
const int MAU_CHON_BG      = 1;  // Mau nen xanh duong khi chon
const int MAU_CHON_TEXT    = 14; // Mau chu vang khi chon

const char* const VIEN_BANG_DANG_MUON = "+-----+----------------------+------------------------------------+------------+----------+--------------------+";
const char* const VIEN_BANG_QUA_HAN   = "+-----+----------+----------------------+--------+----------------------+------------------------------------+------------+--------------+";
const char* const VIEN_BANG_TOP10     = "+-----+---------------+------------------------------------+----------------------+--------------------+--------+---------------+----------------+";

// So luong chuc nang trong menu (10 chuc nang nghiep vu)
const int SO_MUC_MENU = 10;

// Danh sach 10 chuc nang nghiep vu
const char* const DANH_SACH_MENU[SO_MUC_MENU] = {
    "Nhap the doc gia",
    "In danh sach doc gia (Theo Ten+Ho hoac Ma the tang dan)",
    "Nhap thong tin dau sach va danh ma sach tu dong",
    "In danh sach cac dau sach theo tung the loai (Ten sach tang dan)",
    "Tim thong tin sach dua vao ten sach",
    "Muon sach",
    "Tra sach / Bao mat sach",
    "Liet ke sach 1 doc gia dang muon (Theo ma the)",
    "In danh sach doc gia muon sach qua han (Thoi gian giam dan)",
    "In 10 sach co so luot muon nhieu nhat"
};

// Di chuyen con tro console den vi tri (x, y)
inline void gotoxy(short x, short y) {
#ifdef _WIN32
    HANDLE hConsoleOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD Cursor_an_Pos = { x, y };
    SetConsoleCursorPosition(hConsoleOutput, Cursor_an_Pos);
#else
    std::cout << "\033[" << (y + 1) << ";" << (x + 1) << "H";
    std::cout.flush();
#endif
}

inline int wherex(void) {
#ifdef _WIN32
    HANDLE hConsoleOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO screen_buffer_info;
    GetConsoleScreenBufferInfo(hConsoleOutput, &screen_buffer_info);
    return screen_buffer_info.dwCursorPosition.X;
#else
    static int current_x = 0; 
    return current_x;
#endif
}

inline int wherey(void) {
#ifdef _WIN32
    HANDLE hConsoleOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO screen_buffer_info;
    GetConsoleScreenBufferInfo(hConsoleOutput, &screen_buffer_info);
    return screen_buffer_info.dwCursorPosition.Y;
#else
    static int current_y = 0;
    return current_y;
#endif
}

// Xoa tu vi tri con tro den cuoi dong hien tai
inline void clreol() {
#ifdef _WIN32
    COORD coord;
    DWORD written;
    CONSOLE_SCREEN_BUFFER_INFO info;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
    coord.X = info.dwCursorPosition.X;
    coord.Y = info.dwCursorPosition.Y;
    
    FillConsoleOutputCharacter(GetStdHandle(STD_OUTPUT_HANDLE), ' ', 
        info.dwSize.X - info.dwCursorPosition.X, coord, &written);
    gotoxy(info.dwCursorPosition.X, info.dwCursorPosition.Y);
#else
    std::cout << "\033[K";
    std::cout.flush();
#endif
}

// An hoac hien con tro nhap lieu console
inline void anConTro(bool an) {
#ifdef _WIN32
    HANDLE hConsoleOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsoleOutput, &cursorInfo);
    cursorInfo.bVisible = !an;
    SetConsoleCursorInfo(hConsoleOutput, &cursorInfo);
#else
    if (an) {
        std::cout << "\033[?25l";
    } else {
        std::cout << "\033[?25h";
    }
    std::cout.flush();
#endif
}

#ifdef _WIN32
// Luu va tra ve thuoc tinh goc cua console khi khoi dong chuong trinh
inline WORD layThuocTinhGoc() {
    static WORD s_goc = 0x07;
    static bool s_daLuu = false;
    if (!s_daLuu) {
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)) {
            s_goc = csbi.wAttributes;
        }
        s_daLuu = true;
    }
    return s_goc;
}

inline WORD layMauNenGoc() {
    return layThuocTinhGoc() & 0x00F0;
}
#endif

// Dat mau chu (Foreground) theo bang mau console chuan 0-15
inline void SetColor(int color) {
#ifdef _WIN32
    HANDLE hConsoleOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO screen_buffer_info;
    GetConsoleScreenBufferInfo(hConsoleOutput, &screen_buffer_info);
    WORD wAttributes = screen_buffer_info.wAttributes;
    color &= 0x000f;
    wAttributes &= 0xfff0;
    wAttributes |= color;
    SetConsoleTextAttribute(hConsoleOutput, wAttributes);
#else
    static const int winToAnsiFG[16] = {
        30, 34, 32, 36, 31, 35, 33, 37,
        90, 94, 92, 96, 91, 95, 93, 97
    };
    int c = color & 0x0F;
    std::cout << "\033[" << winToAnsiFG[c] << "m";
#endif
}

// Dat mau nen (Background) theo bang mau console chuan 0-15 (-1: khoi phuc mau nen goc)
inline void SetBGColor(int color) {
#ifdef _WIN32
    HANDLE hConsoleOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO screen_buffer_info;
    GetConsoleScreenBufferInfo(hConsoleOutput, &screen_buffer_info);
    WORD wAttributes = screen_buffer_info.wAttributes;
    if (color < 0) {
        wAttributes = (wAttributes & 0xff0f) | layMauNenGoc();
    } else {
        color &= 0x000f;
        color <<= 4;
        wAttributes &= 0xff0f;
        wAttributes |= color;
    }
    SetConsoleTextAttribute(hConsoleOutput, wAttributes);
#else
    if (color <= 0) {
        std::cout << "\033[49m"; // Reset ve mau nen mac dinh cua terminal
        return;
    }
    static const int winToAnsiBG[16] = {
        40,  44,  42,  46,  41,  45,  43,  47,
        100, 104, 102, 106, 101, 105, 103, 107
    };
    int c = color & 0x0F;
    std::cout << "\033[" << winToAnsiBG[c] << "m";
#endif
}

// Reset ve mau mac dinh ca chu va nen cua console
inline void ResetColor() {
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), layThuocTinhGoc());
#else
    std::cout << "\033[0m";
#endif
}

// Xoa toan bo man hinh console ma khong goi cmd.exe (tranh lam hong console mode va giat man hinh)
inline void xoaManHinh() {
#ifdef _WIN32
    HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    DWORD count;
    DWORD cellCount;
    COORD homeCoords = { 0, 0 };

    if (!GetConsoleScreenBufferInfo(hStdOut, &csbi)) {
        std::cout << "\033[2J\033[1;1H";
        std::cout.flush();
        return;
    }
    cellCount = csbi.dwSize.X * csbi.dwSize.Y;

    FillConsoleOutputCharacter(hStdOut, (TCHAR)' ', cellCount, homeCoords, &count);
    FillConsoleOutputAttribute(hStdOut, layThuocTinhGoc(), cellCount, homeCoords, &count);
    SetConsoleCursorPosition(hStdOut, homeCoords);
#else
    std::cout << "\033[2J\033[1;1H";
    std::cout.flush();
#endif
}

// Doc phim nhan tu ban phim dung doc lap: Windows Console API (tranh bi nuot ESC) / POSIX read
inline int layPhim() {
#ifdef _WIN32
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    DWORD prevMode;
    bool hasConsoleMode = GetConsoleMode(hIn, &prevMode);

    if (hasConsoleMode) {
        // Che do raw: tat ca xu ly can thiep tu dong de he thong khong nuot phim ESC va mui ten
        SetConsoleMode(hIn, ENABLE_EXTENDED_FLAGS);

        INPUT_RECORD ir;
        DWORD readCount;
        while (ReadConsoleInput(hIn, &ir, 1, &readCount)) {
            if (readCount == 0) continue;
            if (ir.EventType == KEY_EVENT && ir.Event.KeyEvent.bKeyDown) {
                WORD vk = ir.Event.KeyEvent.wVirtualKeyCode;
                char ch = ir.Event.KeyEvent.uChar.AsciiChar;

                // Bo qua cac phim bo tro Shift, Ctrl, Alt, CapsLock...
                if (vk == VK_SHIFT || vk == VK_CONTROL || vk == VK_MENU ||
                    vk == VK_CAPITAL || vk == VK_NUMLOCK || vk == VK_SCROLL ||
                    vk == VK_LWIN || vk == VK_RWIN) {
                    continue;
                }

                SetConsoleMode(hIn, prevMode);

                if (vk == VK_ESCAPE) return KEY_ESC;
                if (vk == VK_UP)     return KEY_UP;
                if (vk == VK_DOWN)   return KEY_DOWN;
                if (vk == VK_LEFT)   return KEY_LEFT;
                if (vk == VK_RIGHT)  return KEY_RIGHT;
                if (vk == VK_RETURN) return KEY_ENTER;
                if (vk == VK_PRIOR)  return KEY_PAGE_UP;
                if (vk == VK_NEXT)   return KEY_PAGE_DOWN;
                if (vk == VK_DELETE) return KEY_DELETE;

                if (ch != 0) return (unsigned char)ch;
                return vk;
            }
        }
        SetConsoleMode(hIn, prevMode);
    }

    int c = _getch();
    if (c == 0 || c == 224) {
        return _getch();
    }
    if (c == 13) return KEY_ENTER;
    if (c == 27) return KEY_ESC;
    return c;
#else
    struct termios oldt, newt;
    if (tcgetattr(STDIN_FILENO, &oldt) != 0) {
        return std::cin.get();
    }
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    newt.c_cc[VMIN] = 1;
    newt.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    char ch = 0;
    if (read(STDIN_FILENO, &ch, 1) <= 0) {
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        return -1;
    }

    if (ch == 27) { // ESC hoac escape sequence cua arrow key
        fd_set fds;
        FD_ZERO(&fds);
        FD_SET(STDIN_FILENO, &fds);
        struct timeval tv = {0, 50000}; // 50ms timeout
        if (select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv) > 0) {
            char seq[2] = {0};
            if (read(STDIN_FILENO, &seq[0], 1) > 0) {
                if (seq[0] == '[') {
                    if (read(STDIN_FILENO, &seq[1], 1) > 0) {
                        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
                        switch (seq[1]) {
                            case 'A': return KEY_UP;    // 72
                            case 'B': return KEY_DOWN;  // 80
                            case 'C': return KEY_RIGHT; // 77
                            case 'D': return KEY_LEFT;  // 75
                            case '5': {
                                char dummy;
                                if (read(STDIN_FILENO, &dummy, 1) > 0) {}
                                return KEY_PAGE_UP;
                            }
                            case '6': {
                                char dummy;
                                if (read(STDIN_FILENO, &dummy, 1) > 0) {}
                                return KEY_PAGE_DOWN;
                            }
                            case '3': {
                                char dummy;
                                if (read(STDIN_FILENO, &dummy, 1) > 0) {}
                                return KEY_DELETE;
                            }
                            default: return seq[1];
                        }
                    }
                } else if (seq[0] == 'O') {
                    if (read(STDIN_FILENO, &seq[1], 1) > 0) {
                        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
                        switch (seq[1]) {
                            case 'A': return KEY_UP;
                            case 'B': return KEY_DOWN;
                            case 'C': return KEY_RIGHT;
                            case 'D': return KEY_LEFT;
                            default: return seq[1];
                        }
                    }
                }
            }
        }
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        return KEY_ESC;
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if (ch == '\n' || ch == '\r') return KEY_ENTER;
    return (unsigned char)ch;
#endif
}

// Thong bao loi ra man hinh voi mau do
inline void baoLoi(const char* thongBao) {
    SetColor(12);
    std::cout << "\n  [!] LOI: " << thongBao << "\n";
    ResetColor();
}

// Thong bao thanh cong voi mau xanh la
inline void baoThanhCong(const char* thongBao) {
    SetColor(10);
    std::cout << "\n  [OK] " << thongBao << "\n";
    ResetColor();
}

// Thong bao canh bao voi mau vang
inline void baoCanhBao(const char* thongBao) {
    SetColor(14);
    std::cout << "\n  [*] THONG BAO: " << thongBao << "\n";
    ResetColor();
}

// Tien ich tam dung cho nguoi dung xem ket qua truoc khi ve menu
inline void tamDung() {
    SetColor(8);
    std::cout << "\n  Nhan phim bat ky de quay lai menu... ";
    ResetColor();
    std::cout.flush();
    layPhim();
}

// In duong vien ngang dung chung, mau border duoc tach rieng biet
inline void inDuongVien(int doRong = CHIEU_RONG_KHUNG, char kyTu = '=') {
    SetColor(MAU_BORDER);
    std::cout << "+" << std::string(doRong, kyTu) << "+\n";
    ResetColor();
}

// In mot mau duong vien bang bieu da dinh nghia truoc
inline void inVienBang(const char* vien) {
    SetColor(MAU_BORDER);
    std::cout << vien << "\n";
    ResetColor();
}

// In thanh co tieu de o chinh giua (tu dong tinh toan can giua tieu de tren thanh)
inline void inThanhTieuDe(const char* tieuDe, int doRong = 56, char kyTu = '-') {
    std::string titleStr = std::string(" ") + tieuDe + " ";
    int tLen = (int)titleStr.length();
    int leftDash = (doRong - tLen) / 2;
    int rightDash = doRong - tLen - leftDash;
    if (leftDash < 0) leftDash = 0;
    if (rightDash < 0) rightDash = 0;

    SetColor(MAU_BORDER);
    std::cout << "+" << std::string(leftDash, kyTu);
    ResetColor();

    SetColor(MAU_TIEU_DE);
    std::cout << titleStr;
    ResetColor();

    SetColor(MAU_BORDER);
    std::cout << std::string(rightDash, kyTu) << "+\n";
    ResetColor();
}

// In banner tieu de dung chung cho menu va cac trang chuc nang lon
inline void inTieuDeTrang(const char* tieuDe, int doRong = CHIEU_RONG_KHUNG) {
    SetColor(MAU_BORDER);
    std::cout << "\n+" << std::string(doRong, '=') << "+\n|";
    ResetColor();

    SetColor(MAU_TIEU_DE);
    std::string s(tieuDe);
    int padL = (doRong - (int)s.length()) / 2;
    int padR = doRong - (int)s.length() - padL;
    if (padL < 0) padL = 0;
    if (padR < 0) padR = 0;
    std::cout << std::string(padL, ' ') << s << std::string(padR, ' ');
    ResetColor();

    SetColor(MAU_BORDER);
    std::cout << "|\n+" << std::string(doRong, '=') << "+\n";
    ResetColor();
}

// In the thong tin doc gia dung chung co mau border rieng
inline void inThongTinDocGiaCard(const TheDocGia& dg) {
    const int w = 69;
    std::cout << "\n";
    inThanhTieuDe("THONG TIN DOC GIA", w, '-');
    SetColor(MAU_BORDER);  std::cout << "| "; ResetColor();
    SetColor(MAU_TIEU_DE); std::cout << "Ma the:         "; ResetColor();
    SetColor(MAU_VAN_BAN); std::cout << std::left << std::setw(51) << dg.maThe;
    SetColor(MAU_BORDER);  std::cout << " |\n| "; ResetColor();
    SetColor(MAU_TIEU_DE); std::cout << "Ho ten:         "; ResetColor();
    SetColor(15);          std::cout << std::left << std::setw(51) << (std::string(dg.ho) + " " + dg.ten);
    SetColor(MAU_BORDER);  std::cout << " |\n| "; ResetColor();
    SetColor(MAU_TIEU_DE); std::cout << "Phai:           "; ResetColor();
    SetColor(MAU_VAN_BAN); std::cout << std::left << std::setw(51) << dg.phai;
    SetColor(MAU_BORDER);  std::cout << " |\n| "; ResetColor();
    SetColor(MAU_TIEU_DE); std::cout << "Trang thai the: "; ResetColor();
    if (dg.trangThai == THE_HOAT_DONG) {
        SetColor(10); std::cout << std::left << std::setw(51) << "Dang hoat dong";
    } else {
        SetColor(12); std::cout << std::left << std::setw(51) << "Bi khoa";
    }
    ResetColor();
    SetColor(MAU_BORDER);  std::cout << " |\n"; ResetColor();
    inDuongVien(w, '-');
}

// In mot dong trong menu chinh: border set rieng, noi dung set mau rieng
inline void inDongMenu(int viTri, bool duocChon) {
    gotoxy(2, 6 + viTri);

    // In border trai voi MAU_BORDER rieng
    SetColor(MAU_BORDER);
    std::cout << "|";
    ResetColor();

    std::string num = "[" + (viTri < 9 ? std::string("0") : "") + std::to_string(viTri + 1) + "]";

    if (duocChon) {
        SetBGColor(MAU_CHON_BG);
        SetColor(MAU_CHON_TEXT);
        std::string rowText = "   >> " + num + " " + DANH_SACH_MENU[viTri];
        int pad = CHIEU_RONG_KHUNG - (int)rowText.length();
        if (pad > 0) rowText.append(pad, ' ');
        std::cout << rowText;
        ResetColor();
    } else {
        SetBGColor(-1);
        SetColor(MAU_VAN_BAN);
        std::string rowText = "      " + num + " " + DANH_SACH_MENU[viTri];
        int pad = CHIEU_RONG_KHUNG - (int)rowText.length();
        if (pad > 0) rowText.append(pad, ' ');
        std::cout << rowText;
        ResetColor();
    }

    // In border phai voi MAU_BORDER rieng
    SetColor(MAU_BORDER);
    std::cout << "|";
    ResetColor();
    std::cout.flush();
}

// Menu lua chon dang submenu/popup: di chuyen bang phim mui ten, chon Enter, huy ESC
inline int chonMenuPhu(const char* tieuDe, const char* const danhSach[], int soLuong, int doRong = 56) {
    if (soLuong <= 0) return -1;

    anConTro(true);
#ifdef _WIN32
    FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
#endif

    std::cout << "\n";
    inThanhTieuDe(tieuDe, doRong, '-');

    // In dong huong dan thao tac
    SetColor(MAU_BORDER);
    std::cout << "|";
    ResetColor();
    std::string hint = "  [LEN]/[XUONG]: Chon  |  [ENTER]: Chon  |  [ESC]: Huy";
    int hPad = doRong - (int)hint.length();
    SetColor(MAU_HINT);
    std::cout << hint << (hPad > 0 ? std::string(hPad, ' ') : "");
    ResetColor();
    SetColor(MAU_BORDER);
    std::cout << "|\n";
    ResetColor();

    inDuongVien(doRong, '-');

#ifdef _WIN32
    int startY = wherey();
    for (int i = 0; i < soLuong; ++i) {
        SetColor(MAU_BORDER); std::cout << "|"; ResetColor();
        std::string num = "[" + (i < 9 ? std::string("0") : "") + std::to_string(i + 1) + "]";
        if (i == 0) {
            SetBGColor(MAU_CHON_BG);
            SetColor(MAU_CHON_TEXT);
            std::string rowText = "   >> " + num + " " + danhSach[i];
            int pad = doRong - (int)rowText.length();
            if (pad > 0) rowText.append(pad, ' ');
            std::cout << rowText;
            ResetColor();
        } else {
            SetBGColor(-1);
            SetColor(MAU_VAN_BAN);
            std::string rowText = "      " + num + " " + danhSach[i];
            int pad = doRong - (int)rowText.length();
            if (pad > 0) rowText.append(pad, ' ');
            std::cout << rowText;
            ResetColor();
        }
        SetColor(MAU_BORDER); std::cout << "|\n"; ResetColor();
    }
    inDuongVien(doRong, '-');
    std::cout.flush();
#else
    auto veMenuLinux = [&](int selected, bool firstDraw) {
        if (!firstDraw) {
            std::cout << "\033[" << (soLuong + 1) << "A\r";
        }
        for (int i = 0; i < soLuong; ++i) {
            SetColor(MAU_BORDER); std::cout << "|"; ResetColor();
            std::string num = "[" + (i < 9 ? std::string("0") : "") + std::to_string(i + 1) + "]";
            if (i == selected) {
                SetBGColor(MAU_CHON_BG);
                SetColor(MAU_CHON_TEXT);
                std::string rowText = "   >> " + num + " " + danhSach[i];
                int pad = doRong - (int)rowText.length();
                if (pad > 0) rowText.append(pad, ' ');
                std::cout << rowText;
                ResetColor();
            } else {
                SetBGColor(-1);
                SetColor(MAU_VAN_BAN);
                std::string rowText = "      " + num + " " + danhSach[i];
                int pad = doRong - (int)rowText.length();
                if (pad > 0) rowText.append(pad, ' ');
                std::cout << rowText;
                ResetColor();
            }
            SetColor(MAU_BORDER); std::cout << "|\n"; ResetColor();
        }
        inDuongVien(doRong, '-');
        std::cout.flush();
    };

    veMenuLinux(0, true);
#endif

    int viTri = 0;
    while (true) {
        int phim = layPhim();
        if (phim == KEY_UP) {
#ifdef _WIN32
            int viTriCu = viTri;
#endif
            viTri = (viTri - 1 + soLuong) % soLuong;
#ifdef _WIN32
            gotoxy(0, startY + viTriCu);
            SetColor(MAU_BORDER); std::cout << "|"; ResetColor();
            {
                std::string num = "[" + (viTriCu < 9 ? std::string("0") : "") + std::to_string(viTriCu + 1) + "]";
                SetBGColor(-1);
                SetColor(MAU_VAN_BAN);
                std::string rowText = "      " + num + " " + danhSach[viTriCu];
                int pad = doRong - (int)rowText.length();
                if (pad > 0) rowText.append(pad, ' ');
                std::cout << rowText;
                ResetColor();
            }
            SetColor(MAU_BORDER); std::cout << "|"; ResetColor();

            gotoxy(0, startY + viTri);
            SetColor(MAU_BORDER); std::cout << "|"; ResetColor();
            {
                std::string num = "[" + (viTri < 9 ? std::string("0") : "") + std::to_string(viTri + 1) + "]";
                SetBGColor(MAU_CHON_BG);
                SetColor(MAU_CHON_TEXT);
                std::string rowText = "   >> " + num + " " + danhSach[viTri];
                int pad = doRong - (int)rowText.length();
                if (pad > 0) rowText.append(pad, ' ');
                std::cout << rowText;
                ResetColor();
            }
            SetColor(MAU_BORDER); std::cout << "|"; ResetColor();
            gotoxy(0, startY + soLuong + 1);
            std::cout.flush();
#else
            veMenuLinux(viTri, false);
#endif
        } else if (phim == KEY_DOWN) {
#ifdef _WIN32
            int viTriCu = viTri;
#endif
            viTri = (viTri + 1) % soLuong;
#ifdef _WIN32
            gotoxy(0, startY + viTriCu);
            SetColor(MAU_BORDER); std::cout << "|"; ResetColor();
            {
                std::string num = "[" + (viTriCu < 9 ? std::string("0") : "") + std::to_string(viTriCu + 1) + "]";
                SetBGColor(-1);
                SetColor(MAU_VAN_BAN);
                std::string rowText = "      " + num + " " + danhSach[viTriCu];
                int pad = doRong - (int)rowText.length();
                if (pad > 0) rowText.append(pad, ' ');
                std::cout << rowText;
                ResetColor();
            }
            SetColor(MAU_BORDER); std::cout << "|"; ResetColor();

            gotoxy(0, startY + viTri);
            SetColor(MAU_BORDER); std::cout << "|"; ResetColor();
            {
                std::string num = "[" + (viTri < 9 ? std::string("0") : "") + std::to_string(viTri + 1) + "]";
                SetBGColor(MAU_CHON_BG);
                SetColor(MAU_CHON_TEXT);
                std::string rowText = "   >> " + num + " " + danhSach[viTri];
                int pad = doRong - (int)rowText.length();
                if (pad > 0) rowText.append(pad, ' ');
                std::cout << rowText;
                ResetColor();
            }
            SetColor(MAU_BORDER); std::cout << "|"; ResetColor();
            gotoxy(0, startY + soLuong + 1);
            std::cout.flush();
#else
            veMenuLinux(viTri, false);
#endif
        } else if (phim == KEY_ENTER) {
            anConTro(false);
            return viTri;
        } else if (phim == KEY_ESC) {
            anConTro(false);
            return -1;
        }
    }
}

// In toan bo khung va cac muc cua menu chinh
void inMenuChinh();

// Vong lap dieu huong menu bang phim mui ten, chi co ESC moi thoat (tra ve -1)
int chonMenu();

// Vong lap chay chuong trinh chinh
void chayChuongTrinh(TreeDocGia& rootDocGia, DanhSachDauSach& dsDauSach);
