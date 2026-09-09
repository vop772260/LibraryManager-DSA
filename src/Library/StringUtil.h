#pragma once

#include <cstring>
#include <cctype>
#include <cstdio>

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

// --- CHUẨN HÓA HỌ TÊN (VIẾT HOA CHỮ ĐẦU MỖI TỪ, XÓA SPACE THỪA) ---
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
            if (dauTu) {
                s[i] = (char)toupper((unsigned char)s[i]);
                dauTu = false;
            } else {
                s[i] = (char)tolower((unsigned char)s[i]);
            }
        }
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
inline bool chuaChuoiConKhongPhanBietHoaThuong(const char* chuoiGoc, const char* tuKhoa) {
    if (chuoiGoc == nullptr || tuKhoa == nullptr) return false;
    if (tuKhoa[0] == '\0') return true;

    int lenGoc = (int)strlen(chuoiGoc);
    int lenKhoa = (int)strlen(tuKhoa);
    if (lenKhoa > lenGoc) return false;

    for (int i = 0; i <= lenGoc - lenKhoa; ++i) {
        bool khop = true;
        for (int j = 0; j < lenKhoa; ++j) {
            if (tolower((unsigned char)chuoiGoc[i + j]) != tolower((unsigned char)tuKhoa[j])) {
                khop = false;
                break;
            }
        }
        if (khop) return true;
    }
    return false;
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
