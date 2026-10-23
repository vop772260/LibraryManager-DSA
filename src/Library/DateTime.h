#pragma once

#include <ctime>
#include <cstdio>
#include <cstring>
#include "Config.h"

// ============================================================================
// File: DateTime.h - Cấu trúc Date và các hàm xử lý thời gian
// ============================================================================

struct Date {
    int ngay;
    int thang;
    int nam;

    // Khởi tạo mặc định
    Date() : ngay(0), thang(0), nam(0) {}

    // Khởi tạo có tham số
    Date(int d, int m, int y) : ngay(d), thang(m), nam(y) {}
};

// --- KIỂM TRA NĂM NHUẬN ---
// Năm nhuận là năm chia hết cho 4 nhưng không chia hết cho 100, hoặc chia hết cho 400
inline bool laNamNhuan(int nam) {
    return (nam % 400 == 0) || (nam % 4 == 0 && nam % 100 != 0);
}

// --- SỐ NGÀY TRONG THÁNG ---
inline int soNgayTrongThang(int thang, int nam) {
    switch (thang) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            return 31;
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:
            return laNamNhuan(nam) ? 29 : 28;
        default:
            return 0;
    }
}

// --- KIỂM TRA TÍNH HỢP LỆ CỦA NGÀY THÁNG NĂM ---
inline bool laNgayHopLe(int ngay, int thang, int nam) {
    if (nam < 1900 || nam > 2100) return false;
    if (thang < 1 || thang > 12) return false;
    if (ngay < 1 || ngay > soNgayTrongThang(thang, nam)) return false;
    return true;
}

inline bool laNgayHopLe(const Date& d) {
    return laNgayHopLe(d.ngay, d.thang, d.nam);
}

// --- KIỂM TRA NGÀY RỖNG (CHƯA ĐƯỢC THIẾT LẬP HOẶC ĐÃ RESET) ---
inline bool laNgayRong(const Date& d) {
    return (d.ngay == 0 && d.thang == 0 && d.nam == 0);
}

// --- LẤY NGÀY HIỆN TẠI TỪ HỆ THỐNG MÁY TÍNH ---
inline Date layNgayHienTai() {
    time_t t = time(NULL);
    tm* now = localtime(&t);
    Date d;
    d.ngay = now->tm_mday;
    d.thang = now->tm_mon + 1;
    d.nam = now->tm_year + 1900;
    return d;
}

// --- LẤY NĂM HIỆN TẠI ---
inline int layNamHienTai() {
    time_t t = time(NULL);
    tm* now = localtime(&t);
    return now ? (now->tm_year + 1900) : 2026;
}

// --- SO SÁNH 2 MỐC THỜI GIAN ---
// Trả về:
//  -1 nếu d1 < d2 (d1 xảy ra trước d2)
//   0 nếu d1 == d2
//   1 nếu d1 > d2 (d1 xảy ra sau d2)
inline int soSanhNgay(const Date& d1, const Date& d2) {
    if (d1.nam != d2.nam)
        return (d1.nam < d2.nam) ? -1 : 1;
    if (d1.thang != d2.thang)
        return (d1.thang < d2.thang) ? -1 : 1;
    if (d1.ngay != d2.ngay)
        return (d1.ngay < d2.ngay) ? -1 : 1;
    return 0;
}

// --- TÍNH TỔNG SỐ NGÀY TỪ MỐC CHUẨN ĐẾN NGÀY D (Rata Die Algorithm) ---
// Giải thuật chuẩn tính toán lịch Gregory để tính hiệu ngày chính xác tuyệt đối
inline long long soNgayTuMoc0(const Date& d) {
    int y = d.nam;
    int m = d.thang;
    if (m <= 2) {
        y -= 1;
        m += 12;
    }
    return 365LL * y + y / 4 - y / 100 + y / 400 + (153 * (m + 1)) / 5 + d.ngay - 1;
}

// --- TÍNH KHOẢNG CÁCH NGÀY GIỮA 2 MỐC THỜI GIAN (denNgay - tuNgay) ---
// Nếu denNgay sau tuNgay, kết quả trả về là số dương
inline int khoangCachNgay(const Date& tuNgay, const Date& denNgay) {
    if (!laNgayHopLe(tuNgay) || !laNgayHopLe(denNgay)) return 0;
    return (int)(soNgayTuMoc0(denNgay) - soNgayTuMoc0(tuNgay));
}

// --- TÍNH SỐ NGÀY QUÁ HẠN (QUY ĐỊNH 7 NGÀY) ---
// Trả về số ngày quá hạn (> 0 nếu quá hạn, = 0 nếu chưa quá hạn)
inline int tinhSoNgayQuaHan(const Date& ngayMuon, const Date& ngayHienTai, int soNgayToiDa = SO_NGAY_MUON_TOI_DA) {
    if (laNgayRong(ngayMuon)) return 0;
    int soNgayDaGiu = khoangCachNgay(ngayMuon, ngayHienTai);
    if (soNgayDaGiu > soNgayToiDa) {
        return soNgayDaGiu - soNgayToiDa;
    }
    return 0;
}

// --- CỘNG THÊM SỐ NGÀY VÀO MỘT DATE ---
inline Date congNgay(Date d, int soNgay) {
    d.ngay += soNgay;
    while (d.ngay > soNgayTrongThang(d.thang, d.nam)) {
        d.ngay -= soNgayTrongThang(d.thang, d.nam);
        d.thang++;
        if (d.thang > 12) {
            d.thang = 1;
            d.nam++;
        }
    }
    return d;
}

// --- ĐỊNH DẠNG NGÀY THÀNH CHUỖI "DD/MM/YYYY" ---
inline void dinhDangNgay(const Date& d, char* dest, int maxLen = 12) {
    if (dest == nullptr || maxLen < 11) return;
    if (laNgayRong(d)) {
        dest[0] = '\0';
        return;
    }
    snprintf(dest, maxLen, "%02d/%02d/%04d", d.ngay, d.thang, d.nam);
}

// --- ĐỌC NGÀY TỪ CHUỖI KÝ TỰ ---
inline bool docNgayTuChuoi(const char* str, Date& d) {
    if (str == nullptr || str[0] == '\0') return false;
    char buf[32];
    int len = 0;
    while (str[len] != '\0' && len < (int)sizeof(buf) - 1) {
        buf[len] = str[len];
        len++;
    }
    buf[len] = '\0';

    // Xóa khoảng trắng đầu cuối
    while (len > 0 && (buf[len - 1] == ' ' || buf[len - 1] == '\t' || buf[len - 1] == '\r' || buf[len - 1] == '\n')) {
        buf[len - 1] = '\0';
        len--;
    }
    int start = 0;
    while (start < len && (buf[start] == ' ' || buf[start] == '\t')) start++;
    if (start > 0) {
        for (int i = 0; start + i <= len; ++i) buf[i] = buf[start + i];
    }
    if (buf[0] == '\0') return false;

    for (int i = 0; buf[i] != '\0'; ++i) {
        if ((buf[i] < '0' || buf[i] > '9') && buf[i] != '/') return false;
    }

    int ngay = 0, thang = 0, nam = 0;
    char extra = '\0';
    if (sscanf(buf, "%d/%d/%d %c", &ngay, &thang, &nam, &extra) == 3) {
        if (laNgayHopLe(ngay, thang, nam)) {
            d.ngay = ngay;
            d.thang = thang;
            d.nam = nam;
            return true;
        }
    }
    return false;
}
