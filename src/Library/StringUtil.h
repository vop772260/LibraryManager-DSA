#pragma once

#include <cstring>
#include <cctype>
#include <cstdio>
#include "DateTime.h"

// ============================================================================
// File: StringUtil.h - Các tiện ích xử lý chuỗi ký tự
// ============================================================================

// --- SAO CHÉP CHUỖI AN TOÀN TRÁNH TRÀN BỘ ĐỆM VÀ KHÔNG RÁCH UTF-8 ---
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
        if ((c & 0x80) == 0) charBytes = 1;
        else if ((c & 0xE0) == 0xC0) charBytes = 2;
        else if ((c & 0xF0) == 0xE0) charBytes = 3;
        else if ((c & 0xF8) == 0xF0) charBytes = 4;

        if (i + charBytes >= maxLen) break;
        for (int k = 0; k < charBytes && src[srcIdx] != '\0'; ++k) {
            dest[i++] = src[srcIdx++];
        }
    }
    dest[i] = '\0';
}

// --- GÁN VÀ KHỞI TẠO THÔNG BÁO LỖI AN TOÀN ---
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

// --- LOẠI BỎ KÝ TỰ PHÂN TÁCH TỆP TIN (|) ĐỂ CHỐNG DELIMITER INJECTION ---
inline void loaiBoKyTuPhanTach(char* s) {
    if (s == nullptr) return;
    for (int i = 0; s[i] != '\0'; ++i) {
        if (s[i] == '|') s[i] = '-';
    }
}

inline bool chuaKyTuPhanTach(const char* s) {
    if (s == nullptr) return false;
    return strchr(s, '|') != nullptr;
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

// --- GHI 1 CODEPOINT UTF-8 VÀO CHUỖI ---
inline void ghiCodepointUTF8(char* dest, int& pos, int maxLen, int cp) {
    if (cp < 0x80) {
        if (pos + 1 < maxLen) dest[pos++] = (char)cp;
    } else if (cp < 0x800) {
        if (pos + 2 < maxLen) {
            dest[pos++] = (char)(0xC0 | ((cp >> 6) & 0x1F));
            dest[pos++] = (char)(0x80 | (cp & 0x3F));
        }
    } else if (cp < 0x10000) {
        if (pos + 3 < maxLen) {
            dest[pos++] = (char)(0xE0 | ((cp >> 12) & 0x0F));
            dest[pos++] = (char)(0x80 | ((cp >> 6) & 0x3F));
            dest[pos++] = (char)(0x80 | (cp & 0x3F));
        }
    } else {
        if (pos + 4 < maxLen) {
            dest[pos++] = (char)(0xF0 | ((cp >> 18) & 0x07));
            dest[pos++] = (char)(0x80 | ((cp >> 12) & 0x3F));
            dest[pos++] = (char)(0x80 | ((cp >> 6) & 0x3F));
            dest[pos++] = (char)(0x80 | (cp & 0x3F));
        }
    }
}

// --- TRÍCH XUẤT THÔNG TIN TRỌNG SỐ VÀ IN HOA/THƯỜNG CHO KÝ TỰ TIẾNG VIỆT ---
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

    if (cp == 0x110 || cp == 0x111) {
        baseRank = 55;
        toneRank = 0;
        isUpper = (cp == 0x110);
        lowerCp = 0x111;
        upperCp = 0x110;
        return;
    }

    #define SET_VN(cUpper, cLower, bRank, tRank) \
        if (cp == (cUpper) || cp == (cLower)) { \
            baseRank = (bRank); \
            toneRank = (tRank); \
            isUpper = (cp == (cUpper)); \
            lowerCp = (cLower); \
            upperCp = (cUpper); \
            return; \
        }

    SET_VN(0xC0, 0xE0, 10, 1)
    SET_VN(0x1EA2, 0x1EA3, 10, 2)
    SET_VN(0xC3, 0xE3, 10, 3)
    SET_VN(0xC1, 0xE1, 10, 4)
    SET_VN(0x1EA0, 0x1EA1, 10, 5)

    SET_VN(0x102, 0x103, 15, 0)
    SET_VN(0x1EB0, 0x1EB1, 15, 1)
    SET_VN(0x1EB2, 0x1EB3, 15, 2)
    SET_VN(0x1EB4, 0x1EB5, 15, 3)
    SET_VN(0x1EAE, 0x1EAF, 15, 4)
    SET_VN(0x1EB6, 0x1EB7, 15, 5)

    SET_VN(0xC2, 0xE2, 20, 0)
    SET_VN(0x1EA6, 0x1EA7, 20, 1)
    SET_VN(0x1EA8, 0x1EA9, 20, 2)
    SET_VN(0x1EAA, 0x1EAB, 20, 3)
    SET_VN(0x1EA4, 0x1EA5, 20, 4)
    SET_VN(0x1EAC, 0x1EAD, 20, 5)

    SET_VN(0xC8, 0xE8, 60, 1)
    SET_VN(0x1EBA, 0x1EBB, 60, 2)
    SET_VN(0x1EBC, 0x1EBD, 60, 3)
    SET_VN(0xC9, 0xE9, 60, 4)
    SET_VN(0x1EB8, 0x1EB9, 60, 5)

    SET_VN(0xCA, 0xEA, 65, 0)
    SET_VN(0x1EC0, 0x1EC1, 65, 1)
    SET_VN(0x1EC2, 0x1EC3, 65, 2)
    SET_VN(0x1EC4, 0x1EC5, 65, 3)
    SET_VN(0x1EBE, 0x1EBF, 65, 4)
    SET_VN(0x1EC6, 0x1EC7, 65, 5)

    SET_VN(0xCC, 0xEC, 90, 1)
    SET_VN(0x1EC8, 0x1EC9, 90, 2)
    SET_VN(0x128, 0x129, 90, 3)
    SET_VN(0xCD, 0xED, 90, 4)
    SET_VN(0x1ECA, 0x1ECB, 90, 5)

    SET_VN(0xD2, 0xF2, 140, 1)
    SET_VN(0x1ECC, 0x1ECD, 140, 2)
    SET_VN(0xD5, 0xF5, 140, 3)
    SET_VN(0xD3, 0xF3, 140, 4)
    SET_VN(0x1ECE, 0x1ECF, 140, 5)

    SET_VN(0xD4, 0xF4, 145, 0)
    SET_VN(0x1ED2, 0x1ED3, 145, 1)
    SET_VN(0x1ED4, 0x1ED5, 145, 2)
    SET_VN(0x1ED6, 0x1ED7, 145, 3)
    SET_VN(0x1ED0, 0x1ED1, 145, 4)
    SET_VN(0x1ED8, 0x1ED9, 145, 5)

    SET_VN(0x1A0, 0x1A1, 150, 0)
    SET_VN(0x1EDC, 0x1EDD, 150, 1)
    SET_VN(0x1EDE, 0x1EDF, 150, 2)
    SET_VN(0x1EE0, 0x1EE1, 150, 3)
    SET_VN(0x1EDA, 0x1EDB, 150, 4)
    SET_VN(0x1EE2, 0x1EE3, 150, 5)

    SET_VN(0xD9, 0xF9, 210, 1)
    SET_VN(0x1EE6, 0x1EE7, 210, 2)
    SET_VN(0x168, 0x169, 210, 3)
    SET_VN(0xDA, 0xFA, 210, 4)
    SET_VN(0x1EE4, 0x1EE5, 210, 5)

    SET_VN(0x1AF, 0x1B0, 215, 0)
    SET_VN(0x1EEA, 0x1EEB, 215, 1)
    SET_VN(0x1EEC, 0x1EED, 215, 2)
    SET_VN(0x1EEE, 0x1EEF, 215, 3)
    SET_VN(0x1EE8, 0x1EE9, 215, 4)
    SET_VN(0x1EF0, 0x1EF1, 215, 5)

    SET_VN(0x1EF2, 0x1EF3, 240, 1)
    SET_VN(0x1EF6, 0x1EF7, 240, 2)
    SET_VN(0x1EF8, 0x1EF9, 240, 3)
    SET_VN(0xDD, 0xFD, 240, 4)
    SET_VN(0x1EF4, 0x1EF5, 240, 5)

    #undef SET_VN
}

// --- SO SÁNH CHUỖI THEO BẢNG CHỮ CÁI TIẾNG VIỆT (VIETNAMESE COLLATION) ---
// Trả về: < 0 nếu s1 < s2, 0 nếu s1 == s2, > 0 nếu s1 > s2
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

// --- CHUẨN HÓA HỌ TÊN (VIẾT HOA CHỮ ĐẦU MỖI TỪ, XÓA SPACE THỪA, BẢO TOÀN ĐẦY ĐỦ UTF-8) ---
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
    TACH_TEN_EMPTY,         // Trống
    TACH_TEN_INVALID_CHAR,  // Chứa số hoặc ký tự đặc biệt
    TACH_TEN_TOO_FEW_WORDS  // Chỉ có 1 từ, thiếu họ hoặc tên
};

static inline void noiChuoiVaoBuffer(char* dest, int& viTri, int doDaiToiDa, const char* src) {
    if (src == nullptr) return;
    while (*src != '\0' && viTri < doDaiToiDa - 2) {
        dest[viTri++] = *src++;
    }
}

// --- TÁCH HỌ VÀ TÊN ---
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

// --- CHUẨN HÓA VÀ SAO CHÉP MÃ AN TOÀN ---
inline void chuanHoaVaSaoChepMa(char* dest, const char* src, int maxLen) {
    if (dest == nullptr || maxLen <= 0) return;
    saoChepChuoi(dest, src, maxLen);
    loaiBoKyTuPhanTach(dest);
    chuanHoaMa(dest);
}

// --- SO SÁNH CHUỖI KHÔNG PHÂN BIỆT CHỮ HOA / CHỮ THƯỜNG (SỬ DỤNG VIETNAMESE COLLATION) ---
// Trả về: < 0 nếu s1 < s2, 0 nếu s1 == s2, > 0 nếu s1 > s2
inline int soSanhKhongPhanBietHoaThuong(const char* s1, const char* s2) {
    return soSanhTiengViet(s1, s2, true);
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
            // Giữ nguyên ký tự UTF-8 không thuộc bảng chữ cái tiếng Việt.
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

// Thuật toán tìm kiếm chuỗi con (Substring Search) thuần túy mảng ký tự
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

    return timChuoiCon(gocChuan, khoaChuan) != nullptr;
}

// --- KIỂM TRA CHUỖI CHỈ CHỨA TOÀN SỐ NGUYÊN ---
inline bool laChuoiSo(const char* chuoi) {
    if (chuoi == nullptr || chuoi[0] == '\0') return false;
    for (int i = 0; chuoi[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)chuoi[i])) return false;
    }
    return true;
}

// --- CHUYỂN CHUỖI SANG SỐ NGUYÊN AN TOÀN ---
inline int chuyenChuoiSangSo(const char* chuoi, int macDinh = 0) {
    if (chuoi == nullptr || chuoi[0] == '\0') return macDinh;
    int ketQua = 0;
    int i = 0;
    int dau = 1;
    if (chuoi[0] == '-') {
        dau = -1;
        i++;
    } else if (chuoi[0] == '+') {
        i++;
    }
    for (; chuoi[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)chuoi[i])) return macDinh;
        ketQua = ketQua * 10 + (chuoi[i] - '0');
    }
    return ketQua * dau;
}

// --- KIỂM TRA ĐỊNH DẠNG TÊN TÁC GIẢ ---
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

// --- KIỂM TRA ĐỊNH DẠNG NĂM XUẤT BẢN ---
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

// --- KIỂM TRA ĐỊNH DẠNG SỐ TRANG ---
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

// --- KIỂM TRA SỐ LƯỢNG BẢN SAO ---
inline bool laSoLuongSachHopLe(const char* chuoi, int& soLuongKetQua) {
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
    if (sl <= 0 || sl > 100) return false;

    soLuongKetQua = sl;
    return true;
}

inline bool laSoLuongKhoiTaoHopLe(const char* chuoi, int& soLuongKetQua) {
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
    if (sl > 100) return false;

    soLuongKetQua = sl;
    return true;
}

// --- KIỂM TRA ĐỊNH DẠNG MÃ ISBN ---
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
