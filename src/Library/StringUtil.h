#pragma once

#include <cstring>
#include <cctype>
#include <cstdio>
#include "DateTime.h"

// ============================================================================
// File: StringUtil.h - Cac tien ich xu ly chuoi ky tu
// ============================================================================

// Sao chep chuoi UTF-8 co gioi han do dai
inline void saoChepChuoi(char* dest, const char* src, int maxLen) {
    if (dest == nullptr || maxLen <= 0) return;
    if (src == nullptr) {
        dest[0] = '\0';
        return;
    }
    int i = 0;
    int srcIdx = 0;
    while (src[srcIdx] != '\0') {
        unsigned char c = (unsigned char)src[srcIdx];
        int charBytes = 1;
        // Nhan dien do dai byte cua ky tu UTF-8 dua vao cac bit dau tien (chuan RFC 3629):
        if ((c & 0x80) == 0) charBytes = 1;          // 0xxxxxxx: ASCII 1 byte (0..127)
        else if ((c & 0xE0) == 0xC0) charBytes = 2; // 110xxxxx: 2 byte (mat na 0xE0 = 11100000, tien to 0xC0 = 11000000)
        else if ((c & 0xF0) == 0xE0) charBytes = 3; // 1110xxxx: 3 byte (mat na 0xF0 = 11110000, chua tieng Viet co dau)
        else if ((c & 0xF8) == 0xF0) charBytes = 4; // 11110xxx: 4 byte (mat na 0xF8 = 11111000, emoji va bieu tuong)

        if (i + charBytes >= maxLen) break;
        for (int k = 0; k < charBytes && src[srcIdx] != '\0'; ++k) {
            dest[i++] = src[srcIdx++];
        }
    }
    dest[i] = '\0';
}

// Gan va khoi tao thong bao loi
inline void ganThongBaoLoi(char* thongBaoLoi, int doDaiLoiToiDa, const char* thongDiepLoi) {
    if (thongBaoLoi != nullptr && doDaiLoiToiDa > 0) {
        saoChepChuoi(thongBaoLoi, thongDiepLoi != nullptr ? thongDiepLoi : "", doDaiLoiToiDa);
    }
}

inline void khoiTaoThongBaoLoi(char* thongBaoLoi, int doDaiLoiToiDa) {
    if (thongBaoLoi != nullptr && doDaiLoiToiDa > 0) {
        thongBaoLoi[0] = '\0';
    }
}

// Thay the ky tu phan tach (|)
inline void loaiBoKyTuPhanTach(char* s) {
    if (s == nullptr) return;
    for (int i = 0; s[i] != '\0'; ++i) {
        if (s[i] == '|') s[i] = '-';
    }
}

// DOC VA TACH DONG CHO TEP TIN DU LIEU
inline bool docDongTepTin(FILE* f, char* buffer, int maxLen) {
    if (!f || !buffer || maxLen <= 0) return false;
    if (!fgets(buffer, maxLen, f)) return false;
    int len = (int)strlen(buffer);
    while (len > 0 && (buffer[len - 1] == '\r' || buffer[len - 1] == '\n')) {
        buffer[--len] = '\0';
    }
    return true;
}

inline int tachCacTruongChuoi(char* dong, char* cacTruong[], int maxTruong, char delim = '|') {
    if (dong == nullptr || cacTruong == nullptr || maxTruong <= 0) return 0;
    int soTruong = 0;
    cacTruong[soTruong++] = dong;
    for (int i = 0; dong[i] != '\0'; ++i) {
        if (dong[i] == delim) {
            dong[i] = '\0';
            if (soTruong < maxTruong) {
                cacTruong[soTruong++] = dong + i + 1;
            }
        }
    }
    return soTruong;
}

// XOA KHOANG TRANG DAU VA CUOI CHUOI
inline void xoaKhoangTrangDauCuoi(char* s) {
    if (s == nullptr || s[0] == '\0') return;

    int len = (int)strlen(s);
    // Xoa khoang trang o cuoi
    while (len > 0 && isspace((unsigned char)s[len - 1])) {
        s[len - 1] = '\0';
        len--;
    }

    // Tim vi tri ky tu dau tien khong phai khoang trang
    int start = 0;
    while (start < len && isspace((unsigned char)s[start])) {
        start++;
    }

    // Dich chuoi ve dau neu co khoang trang phia truoc
    if (start > 0) {
        int i = 0;
        while (start + i <= len) {
            s[i] = s[start + i];
            i++;
        }
    }
}

// XOA KHOANG TRANG THUA (DAU, CUOI VA KHOANG TRANG KEP GIUA CAC TU)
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

// Kiem tra ky tu chu cai (Latin va tieng Viet co dau)
inline bool laKyTuChu(int cp) {
    if ((cp >= 'a' && cp <= 'z') || (cp >= 'A' && cp <= 'Z') || cp == ' ') return true;
    // 0x00C0 - 0x024F: Dai ma Latin-1 Supplement va Latin Extended-A/B (chua Đ, đ, Â, Ê, Ô, Ư...)
    if (cp >= 0x00C0 && cp <= 0x024F) return true;
    // 0x1EA0 - 0x1EF9: Dai ma Latin Extended Additional (toan bo nguyen am tieng Viet co dau thanh: Ạ, ả, ấ, ắ, ệ, ỗ, ợ, ủ...)
    if (cp >= 0x1EA0 && cp <= 0x1EF9) return true;
    return false;
}

// Doc 1 codepoint UTF-8 tu chuoi (chuyen chuoi byte nhi phan thanh ma so nguyen Unicode)
inline int layCodepointUTF8(const char* s, int& i) {
    unsigned char c = (unsigned char)s[i];
    if (c < 0x80) {
        // Bit 7 = 0 (0xxxxxxx) -> Ky tu ASCII 1 byte (0..127)
        i += 1;
        return c;
    } else if ((c & 0xE0) == 0xC0) {
        // 110xxxxx (mat na 0xE0 = 11100000, tien to 0xC0 = 11000000): Ky tu 2 byte
        // Lay 5 bit du lieu tu byte 1 (mat na 0x1F = 00011111) ghep voi 6 bit byte 2 (mat na 0x3F = 00111111)
        int cp = ((c & 0x1F) << 6) | ((unsigned char)s[i + 1] & 0x3F);
        i += 2;
        return cp;
    } else if ((c & 0xF0) == 0xE0) {
        // 1110xxxx (mat na 0xF0 = 11110000, tien to 0xE0 = 11100000): Ky tu 3 byte (tieng Viet co dau)
        // Lay 4 bit byte 1 (0x0F) ghep voi 6 bit byte 2 va 6 bit byte 3
        int cp = ((c & 0x0F) << 12) | (((unsigned char)s[i + 1] & 0x3F) << 6) | ((unsigned char)s[i + 2] & 0x3F);
        i += 3;
        return cp;
    } else if ((c & 0xF8) == 0xF0) {
        // 11110xxx (mat na 0xF8 = 11111000, tien to 0xF0 = 11110000): Ky tu 4 byte (emoji va ky hieu mo rong)
        // Lay 3 bit byte 1 (0x07) ghep voi 6 bit cua 3 byte tiep theo
        int cp = ((c & 0x07) << 18) | (((unsigned char)s[i + 1] & 0x3F) << 12) | (((unsigned char)s[i + 2] & 0x3F) << 6) | ((unsigned char)s[i + 3] & 0x3F);
        i += 4;
        return cp;
    }
    i += 1;
    return c;
}

// Kiem tra chuoi chi chua chu cai va khoang trang
inline bool laChuoiChiChuaChu(const char* s) {
    if (s == nullptr || s[0] == '\0') return false;
    int i = 0;
    while (s[i] != '\0') {
        int cp = layCodepointUTF8(s, i);
        if (!laKyTuChu(cp)) return false;
    }
    return true;
}

// Ghi 1 codepoint UTF-8 vao chuoi (ma hoa ma so Unicode thanh 1..4 byte nhi phan)
inline void ghiCodepointUTF8(char* dest, int& pos, int maxLen, int cp) {
    if (cp < 0x80) {
        // U+0000..U+007F: Ma hoa 1 byte ASCII
        if (pos + 1 < maxLen) dest[pos++] = (char)cp;
    } else if (cp < 0x800) {
        // U+0080..U+07FF: Ma hoa 2 byte (tien to byte 1 la 0xC0 = 11000000, byte 2 la 0x80 = 10000000)
        if (pos + 2 < maxLen) {
            dest[pos++] = (char)(0xC0 | ((cp >> 6) & 0x1F));
            dest[pos++] = (char)(0x80 | (cp & 0x3F));
        }
    } else if (cp < 0x10000) {
        // U+0800..U+FFFF: Ma hoa 3 byte (tien to byte 1 la 0xE0 = 11100000, 2 byte sau bat dau bang 0x80)
        if (pos + 3 < maxLen) {
            dest[pos++] = (char)(0xE0 | ((cp >> 12) & 0x0F));
            dest[pos++] = (char)(0x80 | ((cp >> 6) & 0x3F));
            dest[pos++] = (char)(0x80 | (cp & 0x3F));
        }
    } else {
        // U+10000..U+10FFFF: Ma hoa 4 byte (tien to byte 1 la 0xF0 = 11110000, 3 byte sau bat dau bang 0x80)
        if (pos + 4 < maxLen) {
            dest[pos++] = (char)(0xF0 | ((cp >> 18) & 0x07));
            dest[pos++] = (char)(0x80 | ((cp >> 12) & 0x3F));
            dest[pos++] = (char)(0x80 | ((cp >> 6) & 0x3F));
            dest[pos++] = (char)(0x80 | (cp & 0x3F));
        }
    }
}

// Trich xuat thong tin trong so va in hoa/thuong cho ky tu tieng Viet
inline void layThongTinKyTuTiengViet(int cp, int& baseRank, int& toneRank, bool& isUpper, int& lowerCp, int& upperCp) {
    baseRank = 999;
    toneRank = 0;
    isUpper = false;
    lowerCp = cp;
    upperCp = cp;

    if (cp >= 'a' && cp <= 'z') {
        int idx = cp - 'a';
        const int ranks[26] = { 10, 30, 40, 50, 60, 68, 70, 80, 90, 95, 100, 110, 120, 130, 140, 160, 170, 180, 190, 200, 210, 220, 225, 230, 240, 250 };
        baseRank = ranks[idx];
        isUpper = false;
        lowerCp = cp;
        upperCp = cp - 'a' + 'A';
        return;
    }
    if (cp >= 'A' && cp <= 'Z') {
        int idx = cp - 'A';
        const int ranks[26] = { 10, 30, 40, 50, 60, 68, 70, 80, 90, 95, 100, 110, 120, 130, 140, 160, 170, 180, 190, 200, 210, 220, 225, 230, 240, 250 };
        baseRank = ranks[idx];
        isUpper = true;
        lowerCp = cp - 'A' + 'a';
        upperCp = cp;
        return;
    }
    if (cp >= '0' && cp <= '9') {
        baseRank = 500 + (cp - '0');
        return;
    }
    if (cp == ' ') {
        baseRank = 0;
        return;
    }

    // 0x110 = 'Đ' (hoa), 0x111 = 'đ' (thuong)
    // baseRank 55 xep 'Đ' nam giua 'D' (50) va 'E' (60) theo thu tu chu cai tieng Viet
    if (cp == 0x110 || cp == 0x111) {
        baseRank = 55;
        toneRank = 0;
        isUpper = (cp == 0x110);
        lowerCp = 0x111;
        upperCp = 0x110;
        return;
    }

    // Macro SET_VN thiet lap trong so sap xep tu dien va cap chu Hoa / Thuong:
    // - cUpper: Ma Unicode chu hoa
    // - cLower: Ma Unicode chu thuong
    // - bRank:  Thu tu chu cai co so (A=10, Ă=15, Â=20, E=60, Ê=65, I=90, O=140, Ô=145, Ơ=150, U=210, Ư=215, Y=240)
    // - tRank:  Thu tu thanh dieu (0: khong dau, 1: huyen, 2: hoi, 3: nga, 4: sac, 5: nang)
    #define SET_VN(cUpper, cLower, bRank, tRank) \
        if (cp == (cUpper) || cp == (cLower)) { \
            baseRank = (bRank); \
            toneRank = (tRank); \
            isUpper = (cp == (cUpper)); \
            lowerCp = (cLower); \
            upperCp = (cUpper); \
            return; \
        }

    // --- Nhom nguyen am A (baseRank = 10) ---
    SET_VN(0xC0,   0xE0,   10, 1) // À, à (huyen)
    SET_VN(0x1EA2, 0x1EA3, 10, 2) // Ả, ả (hoi)
    SET_VN(0xC3,   0xE3,   10, 3) // Ã, ã (nga)
    SET_VN(0xC1,   0xE1,   10, 4) // Á, á (sac)
    SET_VN(0x1EA0, 0x1EA1, 10, 5) // Ạ, ạ (nang)

    // --- Nhom nguyen am Ă (baseRank = 15) ---
    SET_VN(0x102,  0x103,  15, 0) // Ă, ă (khong dau)
    SET_VN(0x1EB0, 0x1EB1, 15, 1) // Ằ, ằ (huyen)
    SET_VN(0x1EB2, 0x1EB3, 15, 2) // Ẳ, ẳ (hoi)
    SET_VN(0x1EB4, 0x1EB5, 15, 3) // Ẵ, ẵ (nga)
    SET_VN(0x1EAE, 0x1EAF, 15, 4) // Ắ, ắ (sac)
    SET_VN(0x1EB6, 0x1EB7, 15, 5) // Ặ, ặ (nang)

    // --- Nhom nguyen am Â (baseRank = 20) ---
    SET_VN(0xC2,   0xE2,   20, 0) // Â, â (khong dau)
    SET_VN(0x1EA6, 0x1EA7, 20, 1) // Ầ, ầ (huyen)
    SET_VN(0x1EA8, 0x1EA9, 20, 2) // Ẩ, ẩ (hoi)
    SET_VN(0x1EAA, 0x1EAB, 20, 3) // Ẫ, ẫ (nga)
    SET_VN(0x1EA4, 0x1EA5, 20, 4) // Ấ, ấ (sac)
    SET_VN(0x1EAC, 0x1EAD, 20, 5) // Ậ, ậ (nang)

    // --- Nhom nguyen am E (baseRank = 60) ---
    SET_VN(0xC8,   0xE8,   60, 1) // È, è (huyen)
    SET_VN(0x1EBA, 0x1EBB, 60, 2) // Ẻ, ẻ (hoi)
    SET_VN(0x1EBC, 0x1EBD, 60, 3) // Ẽ, ẽ (nga)
    SET_VN(0xC9,   0xE9,   60, 4) // É, é (sac)
    SET_VN(0x1EB8, 0x1EB9, 60, 5) // Ẹ, ẹ (nang)

    // --- Nhom nguyen am Ê (baseRank = 65) ---
    SET_VN(0xCA,   0xEA,   65, 0) // Ê, ê (khong dau)
    SET_VN(0x1EC0, 0x1EC1, 65, 1) // Ề, ề (huyen)
    SET_VN(0x1EC2, 0x1EC3, 65, 2) // Ể, ể (hoi)
    SET_VN(0x1EC4, 0x1EC5, 65, 3) // Ễ, ễ (nga)
    SET_VN(0x1EBE, 0x1EBF, 65, 4) // Ế, ế (sac)
    SET_VN(0x1EC6, 0x1EC7, 65, 5) // Ệ, ệ (nang)

    // --- Nhom nguyen am I (baseRank = 90) ---
    SET_VN(0xCC,   0xEC,   90, 1) // Ì, ì (huyen)
    SET_VN(0x1EC8, 0x1EC9, 90, 2) // Ỉ, ỉ (hoi)
    SET_VN(0x128,  0x129,  90, 3) // Ĩ, ĩ (nga)
    SET_VN(0xCD,   0xED,   90, 4) // Í, í (sac)
    SET_VN(0x1ECA, 0x1ECB, 90, 5) // Ị, ị (nang)

    // --- Nhom nguyen am O (baseRank = 140) ---
    SET_VN(0xD2,   0xF2,   140, 1) // Ò, ò (huyen)
    SET_VN(0x1ECC, 0x1ECD, 140, 2) // Ỏ, ỏ (hoi)
    SET_VN(0xD5,   0xF5,   140, 3) // Õ, õ (nga)
    SET_VN(0xD3,   0xF3,   140, 4) // Ó, ó (sac)
    SET_VN(0x1ECE, 0x1ECF, 140, 5) // Ọ, ọ (nang)

    // --- Nhom nguyen am Ô (baseRank = 145) ---
    SET_VN(0xD4,   0xF4,   145, 0) // Ô, ô (khong dau)
    SET_VN(0x1ED2, 0x1ED3, 145, 1) // Ồ, ồ (huyen)
    SET_VN(0x1ED4, 0x1ED5, 145, 2) // Ổ, ổ (hoi)
    SET_VN(0x1ED6, 0x1ED7, 145, 3) // Ỗ, ỗ (nga)
    SET_VN(0x1ED0, 0x1ED1, 145, 4) // Ố, ố (sac)
    SET_VN(0x1ED8, 0x1ED9, 145, 5) // Ộ, ộ (nang)

    // --- Nhom nguyen am Ơ (baseRank = 150) ---
    SET_VN(0x1A0,  0x1A1,  150, 0) // Ơ, ơ (khong dau)
    SET_VN(0x1EDC, 0x1EDD, 150, 1) // Ờ, ờ (huyen)
    SET_VN(0x1EDE, 0x1EDF, 150, 2) // Ở, ở (hoi)
    SET_VN(0x1EE0, 0x1EE1, 150, 3) // Ỡ, ỡ (nga)
    SET_VN(0x1EDA, 0x1EDB, 150, 4) // Ớ, ớ (sac)
    SET_VN(0x1EE2, 0x1EE3, 150, 5) // Ợ, ợ (nang)

    // --- Nhom nguyen am U (baseRank = 210) ---
    SET_VN(0xD9,   0xF9,   210, 1) // Ù, ù (huyen)
    SET_VN(0x1EE6, 0x1EE7, 210, 2) // Ủ, ủ (hoi)
    SET_VN(0x168,  0x169,  210, 3) // Ũ, ũ (nga)
    SET_VN(0xDA,   0xFA,   210, 4) // Ú, ú (sac)
    SET_VN(0x1EE4, 0x1EE5, 210, 5) // Ụ, ụ (nang)

    // --- Nhom nguyen am Ư (baseRank = 215) ---
    SET_VN(0x1AF,  0x1B0,  215, 0) // Ư, ư (khong dau)
    SET_VN(0x1EEA, 0x1EEB, 215, 1) // Ừ, ừ (huyen)
    SET_VN(0x1EEC, 0x1EED, 215, 2) // Ử, ử (hoi)
    SET_VN(0x1EEE, 0x1EEF, 215, 3) // Ữ, ữ (nga)
    SET_VN(0x1EE8, 0x1EE9, 215, 4) // Ứ, ứ (sac)
    SET_VN(0x1EF0, 0x1EF1, 215, 5) // Ự, ự (nang)

    // --- Nhom nguyen am Y (baseRank = 240) ---
    SET_VN(0x1EF2, 0x1EF3, 240, 1) // Ỳ, ỳ (huyen)
    SET_VN(0x1EF6, 0x1EF7, 240, 2) // Ỷ, ỷ (hoi)
    SET_VN(0x1EF8, 0x1EF9, 240, 3) // Ỹ, ỹ (nga)
    SET_VN(0xDD,   0xFD,   240, 4) // Ý, ý (sac)
    SET_VN(0x1EF4, 0x1EF5, 240, 5) // Ỵ, ỵ (nang)

    #undef SET_VN
}

// So sanh chuoi theo thu tu tieng Viet
// Tra ve: < 0 neu s1 < s2, 0 neu s1 == s2, > 0 neu s1 > s2
inline int soSanhTiengViet(const char* s1, const char* s2, bool khongPhanBietHoaThuong = true) {
    if (s1 == nullptr && s2 == nullptr) return 0;
    if (s1 == nullptr) return -1;
    if (s2 == nullptr) return 1;

    int i1 = 0, i2 = 0;
    while (s1[i1] != '\0' && s2[i2] != '\0') {
        int cp1 = layCodepointUTF8(s1, i1);
        int cp2 = layCodepointUTF8(s2, i2);

        int b1, t1, b2, t2, l1, u1, l2, u2;
        bool up1, up2;
        layThongTinKyTuTiengViet(cp1, b1, t1, up1, l1, u1);
        layThongTinKyTuTiengViet(cp2, b2, t2, up2, l2, u2);

        if (b1 != b2) return (b1 < b2) ? -1 : 1;
        if (t1 != t2) return (t1 < t2) ? -1 : 1;
        if (!khongPhanBietHoaThuong && up1 != up2) {
            return up1 ? -1 : 1;
        }
    }

    if (s1[i1] == '\0' && s2[i2] == '\0') return 0;
    return (s1[i1] == '\0') ? -1 : 1;
}

// Chuan hoa ho ten
inline void chuanHoaHoTen(char* s) {
    if (s == nullptr || s[0] == '\0') return;

    xoaKhoangTrangThua(s);
    loaiBoKyTuPhanTach(s);
    int len = (int)strlen(s);
    if (len == 0) return;

    char buf[256];
    int outPos = 0;
    int inPos = 0;
    bool dauTu = true;

    while (s[inPos] != '\0') {
        int cp = layCodepointUTF8(s, inPos);
        if (cp == ' ') {
            dauTu = true;
            ghiCodepointUTF8(buf, outPos, sizeof(buf), ' ');
        } else {
            int bRank, tRank, lowerCp, upperCp;
            bool isUp;
            layThongTinKyTuTiengViet(cp, bRank, tRank, isUp, lowerCp, upperCp);
            int targetCp = dauTu ? upperCp : lowerCp;
            ghiCodepointUTF8(buf, outPos, sizeof(buf), targetCp);
            dauTu = false;
        }
    }
    buf[outPos] = '\0';
    saoChepChuoi(s, buf, len + 1);
}

enum TachTenError {
    TACH_TEN_OK = 0,
    TACH_TEN_EMPTY,         // Trong
    TACH_TEN_INVALID_CHAR,  // Chua so hoac ky tu dac biet
    TACH_TEN_TOO_FEW_WORDS  // Chi co 1 tu, thieu ho hoac ten
};

static inline void noiChuoiVaoBuffer(char* dest, int& viTri, int doDaiToiDa, const char* src) {
    if (src == nullptr) return;
    while (*src != '\0' && viTri < doDaiToiDa - 2) {
        dest[viTri++] = *src++;
    }
}

// Tach ho va ten
inline TachTenError tachHoVaTen(const char* hoVao, const char* tenVao,
                               char* hoRa, int maxHo,
                               char* tenRa, int maxTen) {
    if (hoRa && maxHo > 0) hoRa[0] = '\0';
    if (tenRa && maxTen > 0) tenRa[0] = '\0';

    char buf[128] = "";
    int cur = 0;
    noiChuoiVaoBuffer(buf, cur, (int)sizeof(buf), hoVao);
    if (cur > 0 && buf[cur - 1] != ' ' && tenVao && tenVao[0] != '\0') {
        buf[cur++] = ' ';
    }
    noiChuoiVaoBuffer(buf, cur, (int)sizeof(buf), tenVao);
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

inline const char* layThongBaoLoiTachTen(TachTenError err) {
    switch (err) {
        case TACH_TEN_EMPTY:
            return "Họ và tên độc giả không được để trống!";
        case TACH_TEN_INVALID_CHAR:
            return "Họ và tên chỉ được chứa chữ cái, không được chứa số hay ký tự đặc biệt!";
        case TACH_TEN_TOO_FEW_WORDS:
            return "Vui lòng nhập đầy đủ họ và tên (tên chỉ có 1 từ, phía trước là họ và tên đệm)!";
        default:
            return "Họ và tên không hợp lệ!";
    }
}

// Chuan hoa ma
inline void chuanHoaMa(char* s) {
    if (s == nullptr || s[0] == '\0') return;
    xoaKhoangTrangDauCuoi(s);
    // Bo moi khoang trang ben trong neu co
    int len = (int)strlen(s);
    int j = 0;
    for (int i = 0; i < len; ++i) {
        if (!isspace((unsigned char)s[i])) {
            s[j++] = (char)toupper((unsigned char)s[i]);
        }
    }
    s[j] = '\0';
}

// Chuan hoa va sao chep ma
inline void chuanHoaVaSaoChepMa(char* dest, const char* src, int maxLen) {
    if (dest == nullptr || maxLen <= 0) return;
    saoChepChuoi(dest, src, maxLen);
    loaiBoKyTuPhanTach(dest);
    chuanHoaMa(dest);
}

// So sanh chuoi khong phan biet hoa thuong
// Tra ve: < 0 neu s1 < s2, 0 neu s1 == s2, > 0 neu s1 > s2
inline int soSanhKhongPhanBietHoaThuong(const char* s1, const char* s2) {
    return soSanhTiengViet(s1, s2, true);
}

// Chuyen ky tu UTF-8 ve chu thuong khong dau phuc vu tim kiem (vi du: 'ế', 'Ề' -> 'e', 'Đ' -> 'd')
inline char kyTuTimKiemUTF8(int cp) {
    if (cp >= 'A' && cp <= 'Z') return (char)(cp + ('a' - 'A'));
    // Bien the cua 'a': à, á, ả, ã, ạ, ă, ằ, ắ, ẳ, ẵ, ặ, â, ầ, ấn, ẩ, ẫ, ậ
    if ((cp >= 0x00C0 && cp <= 0x00C5) || (cp >= 0x00E0 && cp <= 0x00E5) || cp == 0x0102 || cp == 0x0103 || (cp >= 0x1EA0 && cp <= 0x1EB7)) return 'a';
    // Bien the cua 'e': è, é, ẻ, ẽ, ẹ, ê, ề, ế, ể, ễ, ệ
    if ((cp >= 0x00C8 && cp <= 0x00CB) || (cp >= 0x00E8 && cp <= 0x00EB) || (cp >= 0x1EB8 && cp <= 0x1EC7)) return 'e';
    // Bien the cua 'i': ì, í, ỉ, ĩ, ị
    if ((cp >= 0x00CC && cp <= 0x00CF) || (cp >= 0x00EC && cp <= 0x00EF) || (cp >= 0x1EC8 && cp <= 0x1ECB)) return 'i';
    // Bien the cua 'o': ò, ó, ỏ, õ, ọ, ô, ồ, ố, ổ, ỗ, ộ, ơ, ờ, ớ, ở, ỡ, ợ
    if ((cp >= 0x00D2 && cp <= 0x00D6) || (cp >= 0x00F2 && cp <= 0x00F6) || cp == 0x01A0 || cp == 0x01A1 || (cp >= 0x1ECC && cp <= 0x1EE3)) return 'o';
    // Bien the cua 'u': ù, ú, ủ, ũ, ụ, ư, ừ, ứ, ử, ữ, ự
    if ((cp >= 0x00D9 && cp <= 0x00DC) || (cp >= 0x00F9 && cp <= 0x00FC) || cp == 0x01AF || cp == 0x01B0 || (cp >= 0x1EE4 && cp <= 0x1EF1)) return 'u';
    // Bien the cua 'y': ỳ, ý, ỷ, ỹ, ỵ
    if (cp == 0x00DD || cp == 0x00FD || cp == 0x0178 || cp == 0x00FF || (cp >= 0x1EF2 && cp <= 0x1EF9)) return 'y';
    // Bien the cua 'd': Đ (0x0110), đ (0x0111)
    if (cp == 0x0110 || cp == 0x0111) return 'd';
    return (cp < 0x80) ? (char)tolower((unsigned char)cp) : 0;
}

inline void chuanHoaTimKiem(const char* s, char* dest, int maxLen) {
    if (dest == nullptr || maxLen <= 0) return;
    dest[0] = '\0';
    if (s == nullptr) return;
    int i = 0;
    int outLen = 0;
    while (s[i] != '\0' && outLen < maxLen - 1) {
        int batDau = i;
        int cp = layCodepointUTF8(s, i);
        char c = kyTuTimKiemUTF8(cp);
        if (c != 0) {
            dest[outLen++] = c;
        } else {
            // Giu nguyen ky tu UTF-8 khong thuoc bang chu cai tieng Viet.
            int doDai = i - batDau;
            if (outLen + doDai < maxLen) {
                for (int k = 0; k < doDai; ++k) {
                    dest[outLen++] = s[batDau + k];
                }
            }
        }
    }
    dest[outLen] = '\0';
}

// Tim kiem chuoi con
inline const char* timChuoiCon(const char* vanBan, const char* mau) {
    if (vanBan == nullptr || mau == nullptr) return nullptr;
    if (mau[0] == '\0') return vanBan;

    for (int i = 0; vanBan[i] != '\0'; ++i) {
        int j = 0;
        while (mau[j] != '\0' && vanBan[i + j] == mau[j]) {
            j++;
        }
        if (mau[j] == '\0') {
            return vanBan + i;
        }
    }
    return nullptr;
}

inline bool chuaChuoiConKhongPhanBietHoaThuong(const char* chuoiGoc, const char* tuKhoa) {
    if (chuoiGoc == nullptr || tuKhoa == nullptr) return false;
    if (tuKhoa[0] == '\0') return true;

    char gocChuan[512];
    char khoaChuan[256];
    chuanHoaTimKiem(chuoiGoc, gocChuan, sizeof(gocChuan));
    chuanHoaTimKiem(tuKhoa, khoaChuan, sizeof(khoaChuan));
    xoaKhoangTrangThua(khoaChuan);
    if (khoaChuan[0] == '\0') return true;

    return timChuoiCon(gocChuan, khoaChuan) != nullptr;
}

// Kiem tra dinh dang ten tac gia
inline bool laTenTacGiaHopLe(const char* chuoi) {
    if (chuoi == nullptr || chuoi[0] == '\0') return false;
    char boDem[128];
    saoChepChuoi(boDem, chuoi, sizeof(boDem));
    xoaKhoangTrangThua(boDem);
    if (boDem[0] == '\0') return false;

    bool coChu = false;
    int i = 0;
    while (boDem[i] != '\0') {
        unsigned char c = (unsigned char)boDem[i];
        if (c >= '0' && c <= '9') return false;
        if (c == '.' || c == '-') {
            i++;
            continue;
        }
        int cp = layCodepointUTF8(boDem, i);
        if (!laKyTuChu(cp)) return false;
        if (cp != ' ') coChu = true;
    }
    return coChu;
}

// Kiem tra dinh dang nam xuat ban
inline bool laNamXBHopLe(const char* chuoi, int& namKetQua) {
    namKetQua = 0;
    if (chuoi == nullptr || chuoi[0] == '\0') return false;
    char boDem[32];
    saoChepChuoi(boDem, chuoi, sizeof(boDem));
    xoaKhoangTrangDauCuoi(boDem);
    if (boDem[0] == '\0') return false;

    for (int i = 0; boDem[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)boDem[i])) return false;
    }

    int nam = std::atoi(boDem);
    int namHienTai = layNamHienTai();
    if (nam < 1000 || nam > namHienTai) return false;

    namKetQua = nam;
    return true;
}

// Kiem tra dinh dang so trang
inline bool laSoTrangHopLe(const char* chuoi, int& soTrangKetQua) {
    soTrangKetQua = 0;
    if (chuoi == nullptr || chuoi[0] == '\0') return false;
    char boDem[32];
    saoChepChuoi(boDem, chuoi, sizeof(boDem));
    xoaKhoangTrangDauCuoi(boDem);
    if (boDem[0] == '\0') return false;

    for (int i = 0; boDem[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)boDem[i])) return false;
    }

    int trang = std::atoi(boDem);
    if (trang <= 0 || trang > 50000) return false;

    soTrangKetQua = trang;
    return true;
}

// Kiem tra so luong ban sao
inline bool laSoLuongSachHopLe(const char* chuoi, int& soLuongKetQua, int minVal = 1, int maxVal = 100) {
    soLuongKetQua = 0;
    if (chuoi == nullptr || chuoi[0] == '\0') return false;
    char boDem[32];
    saoChepChuoi(boDem, chuoi, sizeof(boDem));
    xoaKhoangTrangDauCuoi(boDem);
    if (boDem[0] == '\0') return false;

    for (int i = 0; boDem[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)boDem[i])) return false;
    }

    int sl = std::atoi(boDem);
    if (sl < minVal || sl > maxVal) return false;

    soLuongKetQua = sl;
    return true;
}

inline bool laSoLuongKhoiTaoHopLe(const char* chuoi, int& soLuongKetQua) {
    return laSoLuongSachHopLe(chuoi, soLuongKetQua, 0, 100);
}

// Kiem tra dinh dang ma ISBN
inline bool laISBNHopLe(const char* chuoi) {
    if (chuoi == nullptr || chuoi[0] == '\0') return false;
    char boDem[64];
    saoChepChuoi(boDem, chuoi, sizeof(boDem));
    xoaKhoangTrangDauCuoi(boDem);
    if (boDem[0] == '\0') return false;

    for (int i = 0; boDem[i] != '\0'; ++i) {
        char c = boDem[i];
        if (!isalnum((unsigned char)c) && c != '-') return false;
    }
    return true;
}
