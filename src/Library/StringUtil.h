#pragma once

#include <cstring>
#include <cctype>
#include <cstdio>
#include <string>
#include "DateTime.h"

// ============================================================================
// File: StringUtil.h - Các tiện ích xử lý chuỗi ký tự
// ============================================================================

// --- SAO CHÉP CHUỖI AN TOÀN TRÁNH TRÀN BỘ ĐỆM ---
inline void saoChepChuoi(char* dest, const char* src, int maxLen) {
    if (dest == nullptr || maxLen <= 0) return;
    if (src == nullptr) {
        dest[0] = '\0';
        return;
    }
    int i = 0;
    while (i < maxLen - 1 && src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

// --- XÓA KHOẢNG TRẮNG ĐẦU VÀ CUỐI CHUỖI ---
inline void xoaKhoangTrangDauCuoi(char* s) {
    if (s == nullptr || s[0] == '\0') return;

    int len = (int)strlen(s);
    // Xóa khoảng trắng ở cuối
    while (len > 0 && isspace((unsigned char)s[len - 1])) {
        s[len - 1] = '\0';
        len--;
    }

    // Tìm vị trí ký tự đầu tiên không phải khoảng trắng
    int start = 0;
    while (start < len && isspace((unsigned char)s[start])) {
        start++;
    }

    // Dịch chuỗi về đầu nếu có khoảng trắng phía trước
    if (start > 0) {
        int i = 0;
        while (start + i <= len) {
            s[i] = s[start + i];
            i++;
        }
    }
}

// --- XÓA KHOẢNG TRẮNG THỪA (ĐẦU, CUỐI VÀ KHOẢNG TRẮNG KÉP GIỮA CÁC TỪ) ---
inline void xoaKhoangTrangThua(char* s) {
    if (s == nullptr || s[0] == '\0') return;

    xoaKhoangTrangDauCuoi(s);
    int len = (int)strlen(s);
    if (len == 0) return;

    int j = 0;
    bool gapKhoangTrang = false;

    for (int i = 0; i < len; ++i) {
        if (isspace((unsigned char)s[i])) {
            if (!gapKhoangTrang) {
                s[j++] = ' ';
                gapKhoangTrang = true;
            }
        } else {
            s[j++] = s[i];
            gapKhoangTrang = false;
        }
    }
    s[j] = '\0';
}

// --- CHUYỂN CHUỖI THÀNH IN HOA ---
inline void inHoaChuoi(char* s) {
    if (s == nullptr) return;
    for (int i = 0; s[i] != '\0'; ++i) {
        s[i] = (char)toupper((unsigned char)s[i]);
    }
}

// --- CHUYỂN CHUỖI THÀNH IN THƯỜNG ---
inline void inThuongChuoi(char* s) {
    if (s == nullptr) return;
    for (int i = 0; s[i] != '\0'; ++i) {
        s[i] = (char)tolower((unsigned char)s[i]);
    }
}

// --- KIỂM TRA KÝ TỰ CHỮ CÁI (LATIN VÀ TIẾNG VIỆT CÓ DẤU) ---
inline bool laKyTuChu(int cp) {
    if ((cp >= 'a' && cp <= 'z') || (cp >= 'A' && cp <= 'Z') || cp == ' ') return true;
    if (cp >= 0x00C0 && cp <= 0x024F) return true; // Latin-1 Supp, Latin Ext-A & B (đ, Đ, ă, Ă, ơ, Ư...)
    if (cp >= 0x1EA0 && cp <= 0x1EF9) return true; // Latin Extended Additional (ạ, ả, ấ, ầ, ậ...)
    return false;
}

// --- ĐỌC 1 CODEPOINT UTF-8 TỪ CHUỖI ---
inline int layCodepointUTF8(const char* s, int& i) {
    unsigned char c = (unsigned char)s[i];
    if (c < 0x80) {
        i += 1;
        return c;
    } else if ((c & 0xE0) == 0xC0) {
        int cp = ((c & 0x1F) << 6) | ((unsigned char)s[i + 1] & 0x3F);
        i += 2;
        return cp;
    } else if ((c & 0xF0) == 0xE0) {
        int cp = ((c & 0x0F) << 12) | (((unsigned char)s[i + 1] & 0x3F) << 6) | ((unsigned char)s[i + 2] & 0x3F);
        i += 3;
        return cp;
    } else if ((c & 0xF8) == 0xF0) {
        int cp = ((c & 0x07) << 18) | (((unsigned char)s[i + 1] & 0x3F) << 12) | (((unsigned char)s[i + 2] & 0x3F) << 6) | ((unsigned char)s[i + 3] & 0x3F);
        i += 4;
        return cp;
    }
    i += 1;
    return c;
}

// --- KIỂM TRA CHUỖI CHỈ CHỨA CHỮ CÁI VÀ KHOẢNG TRẮNG ---
inline bool laChuoiChiChuaChu(const char* s) {
    if (s == nullptr || s[0] == '\0') return false;
    int i = 0;
    while (s[i] != '\0') {
        int cp = layCodepointUTF8(s, i);
        if (!laKyTuChu(cp)) return false;
    }
    return true;
}

// --- CHUẨN HÓA HỌ TÊN (VIẾT HOA CHỮ ĐẦU MỖI TỪ, XÓA SPACE THỪA, BẢO TOÀN UTF-8) ---
inline void chuanHoaHoTen(char* s) {
    if (s == nullptr || s[0] == '\0') return;

    xoaKhoangTrangThua(s);
    int len = (int)strlen(s);
    if (len == 0) return;

    bool dauTu = true;
    for (int i = 0; i < len; ++i) {
        if (s[i] == ' ') {
            dauTu = true;
        } else {
            if ((unsigned char)s[i] < 0x80) {
                if (dauTu) {
                    s[i] = (char)toupper((unsigned char)s[i]);
                    dauTu = false;
                } else {
                    s[i] = (char)tolower((unsigned char)s[i]);
                }
            } else {
                if (dauTu && (unsigned char)s[i] == 0xC4 && (unsigned char)s[i + 1] == 0x91) {
                    s[i + 1] = (char)0x90; // đ -> Đ
                }
                dauTu = false;
            }
        }
    }
}

enum TachTenError {
    TACH_TEN_OK = 0,
    TACH_TEN_EMPTY,         // Trống
    TACH_TEN_INVALID_CHAR,  // Chứa số hoặc ký tự đặc biệt
    TACH_TEN_TOO_FEW_WORDS  // Chỉ có 1 từ, thiếu họ hoặc tên
};

// --- TÁCH HỌ VÀ TÊN ---
inline TachTenError tachHoVaTen(const char* hoVao, const char* tenVao,
                               char* hoRa, int maxHo,
                               char* tenRa, int maxTen) {
    if (hoRa && maxHo > 0) hoRa[0] = '\0';
    if (tenRa && maxTen > 0) tenRa[0] = '\0';

    char buf[128] = "";
    int cur = 0;
    auto appendStr = [&](const char* src) {
        if (!src) return;
        while (*src && cur < (int)sizeof(buf) - 2) {
            buf[cur++] = *src++;
        }
    };

    appendStr(hoVao);
    if (cur > 0 && buf[cur - 1] != ' ' && tenVao && tenVao[0] != '\0') {
        buf[cur++] = ' ';
    }
    appendStr(tenVao);
    buf[cur] = '\0';

    xoaKhoangTrangThua(buf);
    if (buf[0] == '\0') return TACH_TEN_EMPTY;
    if (!laChuoiChiChuaChu(buf)) return TACH_TEN_INVALID_CHAR;

    char* lastSpace = strrchr(buf, ' ');
    if (lastSpace == nullptr) return TACH_TEN_TOO_FEW_WORDS;

    *lastSpace = '\0';
    const char* hoPart = buf;
    const char* tenPart = lastSpace + 1;

    char hoChuan[64], tenChuan[64];
    saoChepChuoi(hoChuan, hoPart, sizeof(hoChuan));
    saoChepChuoi(tenChuan, tenPart, sizeof(tenChuan));
    chuanHoaHoTen(hoChuan);
    chuanHoaHoTen(tenChuan);

    if (hoRa) saoChepChuoi(hoRa, hoChuan, maxHo);
    if (tenRa) saoChepChuoi(tenRa, tenChuan, maxTen);

    return TACH_TEN_OK;
}

// --- CHUẨN HÓA MÃ (VIẾT HOA TOÀN BỘ, KHÔNG DẤU CÁCH) ---
inline void chuanHoaMa(char* s) {
    if (s == nullptr || s[0] == '\0') return;
    xoaKhoangTrangDauCuoi(s);
    // Bỏ mọi khoảng trắng bên trong nếu có
    int len = (int)strlen(s);
    int j = 0;
    for (int i = 0; i < len; ++i) {
        if (!isspace((unsigned char)s[i])) {
            s[j++] = (char)toupper((unsigned char)s[i]);
        }
    }
    s[j] = '\0';
}

// --- SO SÁNH CHUỖI KHÔNG PHÂN BIỆT CHỮ HOA / CHỮ THƯỜNG ---
// Trả về: < 0 nếu s1 < s2, 0 nếu s1 == s2, > 0 nếu s1 > s2
inline int soSanhKhongPhanBietHoaThuong(const char* s1, const char* s2) {
    if (s1 == nullptr && s2 == nullptr) return 0;
    if (s1 == nullptr) return -1;
    if (s2 == nullptr) return 1;

    while (*s1 && *s2) {
        char c1 = (char)tolower((unsigned char)*s1);
        char c2 = (char)tolower((unsigned char)*s2);
        if (c1 != c2) {
            return (c1 < c2) ? -1 : 1;
        }
        s1++;
        s2++;
    }
    return (unsigned char)*s1 - (unsigned char)*s2;
}

// --- KIỂM TRA CHUỖI CON KHÔNG PHÂN BIỆT HOA THƯỜNG (SUBSTRING SEARCH) ---
inline char kyTuTimKiemUTF8(int cp) {
    if (cp >= 'A' && cp <= 'Z') return (char)(cp + ('a' - 'A'));
    if ((cp >= 0x00C0 && cp <= 0x00C5) || (cp >= 0x00E0 && cp <= 0x00E5) || cp == 0x0102 || cp == 0x0103 || (cp >= 0x1EA0 && cp <= 0x1EB7)) return 'a';
    if ((cp >= 0x00C8 && cp <= 0x00CB) || (cp >= 0x00E8 && cp <= 0x00EB) || (cp >= 0x1EB8 && cp <= 0x1EC7)) return 'e';
    if ((cp >= 0x00CC && cp <= 0x00CF) || (cp >= 0x00EC && cp <= 0x00EF) || (cp >= 0x1EC8 && cp <= 0x1ECB)) return 'i';
    if ((cp >= 0x00D2 && cp <= 0x00D6) || (cp >= 0x00F2 && cp <= 0x00F6) || cp == 0x01A0 || cp == 0x01A1 || (cp >= 0x1ECC && cp <= 0x1EE3)) return 'o';
    if ((cp >= 0x00D9 && cp <= 0x00DC) || (cp >= 0x00F9 && cp <= 0x00FC) || cp == 0x01AF || cp == 0x01B0 || (cp >= 0x1EE4 && cp <= 0x1EF1)) return 'u';
    if (cp == 0x00DD || cp == 0x00FD || cp == 0x0178 || cp == 0x00FF || (cp >= 0x1EF2 && cp <= 0x1EF9)) return 'y';
    if (cp == 0x0110 || cp == 0x0111) return 'd';
    return (cp < 0x80) ? (char)tolower((unsigned char)cp) : 0;
}

inline std::string chuanHoaTimKiem(const char* s) {
    std::string ketQua;
    if (s == nullptr) return ketQua;
    int i = 0;
    while (s[i]) {
        int cp = layCodepointUTF8(s, i);
        char c = kyTuTimKiemUTF8(cp);
        if (c) ketQua += c;
        else {
            // Giữ nguyên ký tự UTF-8 không thuộc bảng chữ cái tiếng Việt.
            int batDau = i;
            int doDai = cp >= 0x10000 ? 4 : cp >= 0x800 ? 3 : 2;
            ketQua.append(s + batDau - doDai, doDai);
        }
    }
    return ketQua;
}

inline bool chuaChuoiConKhongPhanBietHoaThuong(const char* chuoiGoc, const char* tuKhoa) {
    if (chuoiGoc == nullptr || tuKhoa == nullptr) return false;
    return chuanHoaTimKiem(chuoiGoc).find(chuanHoaTimKiem(tuKhoa)) != std::string::npos;
}

// --- KIỂM TRA CHUỖI CHỈ CHỨA TOÀN SỐ NGUYÊN ---
inline bool laChuoiSo(const char* s) {
    if (s == nullptr || s[0] == '\0') return false;
    for (int i = 0; s[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)s[i])) return false;
    }
    return true;
}

// --- CHUYỂN CHUỖI SANG SỐ NGUYÊN AN TOÀN ---
inline int chuyenChuoiSangSo(const char* s, int macDinh = 0) {
    if (s == nullptr || s[0] == '\0') return macDinh;
    int ketQua = 0;
    int i = 0;
    int dau = 1;
    if (s[0] == '-') {
        dau = -1;
        i++;
    } else if (s[0] == '+') {
        i++;
    }
    for (; s[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)s[i])) return macDinh;
        ketQua = ketQua * 10 + (s[i] - '0');
    }
    return ketQua * dau;
}

// --- KIỂM TRA ĐỊNH DẠNG TÊN TÁC GIẢ ---
inline bool laTenTacGiaHopLe(const char* s) {
    if (s == nullptr || s[0] == '\0') return false;
    char buf[128];
    saoChepChuoi(buf, s, sizeof(buf));
    xoaKhoangTrangThua(buf);
    if (buf[0] == '\0') return false;

    bool coChu = false;
    int i = 0;
    while (buf[i] != '\0') {
        unsigned char c = (unsigned char)buf[i];
        if (c >= '0' && c <= '9') return false;
        if (c == '.' || c == '-') {
            i++;
            continue;
        }
        int cp = layCodepointUTF8(buf, i);
        if (!laKyTuChu(cp)) return false;
        if (cp != ' ') coChu = true;
    }
    return coChu;
}

// --- KIỂM TRA ĐỊNH DẠNG NĂM XUẤT BẢN ---
inline bool laNamXBHopLe(const char* s, int& namOut) {
    namOut = 0;
    if (s == nullptr || s[0] == '\0') return false;
    char buf[32];
    saoChepChuoi(buf, s, sizeof(buf));
    xoaKhoangTrangDauCuoi(buf);
    if (buf[0] == '\0') return false;

    for (int i = 0; buf[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)buf[i])) return false;
    }

    int nam = std::atoi(buf);
    int namHienTai = layNamHienTai();
    if (nam < 1000 || nam > namHienTai) return false;

    namOut = nam;
    return true;
}

// --- KIỂM TRA ĐỊNH DẠNG SỐ TRANG ---
inline bool laSoTrangHopLe(const char* s, int& trangOut) {
    trangOut = 0;
    if (s == nullptr || s[0] == '\0') return false;
    char buf[32];
    saoChepChuoi(buf, s, sizeof(buf));
    xoaKhoangTrangDauCuoi(buf);
    if (buf[0] == '\0') return false;

    for (int i = 0; buf[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)buf[i])) return false;
    }

    int trang = std::atoi(buf);
    if (trang <= 0 || trang > 50000) return false;

    trangOut = trang;
    return true;
}

// --- KIỂM TRA SỐ LƯỢNG BẢN SAO ---
inline bool laSoLuongSachHopLe(const char* s, int& slOut) {
    slOut = 0;
    if (s == nullptr || s[0] == '\0') return false;
    char buf[32];
    saoChepChuoi(buf, s, sizeof(buf));
    xoaKhoangTrangDauCuoi(buf);
    if (buf[0] == '\0') return false;

    for (int i = 0; buf[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)buf[i])) return false;
    }

    int sl = std::atoi(buf);
    if (sl <= 0 || sl > 100) return false;

    slOut = sl;
    return true;
}

inline bool laSoLuongKhoiTaoHopLe(const char* s, int& slOut) {
    slOut = 0;
    if (s == nullptr || s[0] == '\0') return false;
    char buf[32];
    saoChepChuoi(buf, s, sizeof(buf));
    xoaKhoangTrangDauCuoi(buf);
    if (buf[0] == '\0') return false;

    for (int i = 0; buf[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)buf[i])) return false;
    }

    int sl = std::atoi(buf);
    if (sl > 100) return false;

    slOut = sl;
    return true;
}

// --- KIỂM TRA ĐỊNH DẠNG MÃ ISBN ---
inline bool laISBNHopLe(const char* s) {
    if (s == nullptr || s[0] == '\0') return false;
    char buf[64];
    saoChepChuoi(buf, s, sizeof(buf));
    xoaKhoangTrangDauCuoi(buf);
    if (buf[0] == '\0') return false;

    for (int i = 0; buf[i] != '\0'; ++i) {
        char c = buf[i];
        if (!isalnum((unsigned char)c) && c != '-') return false;
    }
    return true;
}
