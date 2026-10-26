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
    Date(int ngayBanDau, int thangBanDau, int namBanDau)
        : ngay(ngayBanDau), thang(thangBanDau), nam(namBanDau) {}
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

inline bool laNgayHopLe(const Date& ngayKiemTra) {
    return laNgayHopLe(ngayKiemTra.ngay, ngayKiemTra.thang, ngayKiemTra.nam);
}

// --- KIỂM TRA NGÀY RỖNG (CHƯA ĐƯỢC THIẾT LẬP HOẶC ĐÃ RESET) ---
inline bool laNgayRong(const Date& ngayKiemTra) {
    return (ngayKiemTra.ngay == 0 && ngayKiemTra.thang == 0 && ngayKiemTra.nam == 0);
}

// --- LẤY NGÀY HIỆN TẠI TỪ HỆ THỐNG MÁY TÍNH ---
inline Date layNgayHienTai() {
    time_t thoiGianHeThong = time(NULL);
    tm* thoiGianHienTai = localtime(&thoiGianHeThong);
    Date ngayHienTai;
    ngayHienTai.ngay = thoiGianHienTai->tm_mday;
    ngayHienTai.thang = thoiGianHienTai->tm_mon + 1;
    ngayHienTai.nam = thoiGianHienTai->tm_year + 1900;
    return ngayHienTai;
}

// --- LẤY NĂM HIỆN TẠI ---
inline int layNamHienTai() {
    time_t thoiGianHeThong = time(NULL);
    tm* thoiGianHienTai = localtime(&thoiGianHeThong);
    return thoiGianHienTai ? (thoiGianHienTai->tm_year + 1900) : 2026;
}

// --- SO SÁNH 2 MỐC THỜI GIAN ---
// Trả về:
//  -1 nếu ngayThuNhat < ngayThuHai (ngayThuNhat xảy ra trước ngayThuHai)
//   0 nếu ngayThuNhat == ngayThuHai
//   1 nếu ngayThuNhat > ngayThuHai (ngayThuNhat xảy ra sau ngayThuHai)
inline int soSanhNgay(const Date& ngayThuNhat, const Date& ngayThuHai) {
    if (ngayThuNhat.nam != ngayThuHai.nam)
        return (ngayThuNhat.nam < ngayThuHai.nam) ? -1 : 1;
    if (ngayThuNhat.thang != ngayThuHai.thang)
        return (ngayThuNhat.thang < ngayThuHai.thang) ? -1 : 1;
    if (ngayThuNhat.ngay != ngayThuHai.ngay)
        return (ngayThuNhat.ngay < ngayThuHai.ngay) ? -1 : 1;
    return 0;
}

// --- TÍNH TỔNG SỐ NGÀY TỪ MỐC CHUẨN ĐẾN NGÀY CAN TINH (Rata Die Algorithm) ---
// Giải thuật chuẩn tính toán lịch Gregory để tính hiệu ngày chính xác tuyệt đối
inline long long soNgayTuMoc0(const Date& ngayCanTinh) {
    int nam = ngayCanTinh.nam;
    int thang = ngayCanTinh.thang;
    if (thang <= 2) {
        nam -= 1;
        thang += 12;
    }
    return 365LL * nam + nam / 4 - nam / 100 + nam / 400 + (153 * (thang + 1)) / 5 + ngayCanTinh.ngay - 1;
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

// --- CỘNG / TRỪ SỐ NGÀY VÀO MỘT DATE (HỖ TRỢ CẢ SỐ NGÀY ÂM VÀ DƯƠNG) ---
inline Date congNgay(Date ngayGoc, int soNgay) {
    ngayGoc.ngay += soNgay;
    while (ngayGoc.ngay > soNgayTrongThang(ngayGoc.thang, ngayGoc.nam)) {
        ngayGoc.ngay -= soNgayTrongThang(ngayGoc.thang, ngayGoc.nam);
        ngayGoc.thang++;
        if (ngayGoc.thang > 12) {
            ngayGoc.thang = 1;
            ngayGoc.nam++;
        }
    }
    while (ngayGoc.ngay <= 0) {
        ngayGoc.thang--;
        if (ngayGoc.thang < 1) {
            ngayGoc.thang = 12;
            ngayGoc.nam--;
        }
        ngayGoc.ngay += soNgayTrongThang(ngayGoc.thang, ngayGoc.nam);
    }
    return ngayGoc;
}

// --- ĐỊNH DẠNG NGÀY THÀNH CHUỖI "DD/MM/YYYY" ---
inline void dinhDangNgay(const Date& ngayCanDinhDang, char* chuoiKetQua, int doDaiToiDa = 12) {
    if (chuoiKetQua == nullptr || doDaiToiDa < 11) return;
    if (laNgayRong(ngayCanDinhDang)) {
        chuoiKetQua[0] = '\0';
        return;
    }
    snprintf(chuoiKetQua, doDaiToiDa, "%02d/%02d/%04d", ngayCanDinhDang.ngay, ngayCanDinhDang.thang, ngayCanDinhDang.nam);
}

// --- ĐỌC NGÀY TỪ CHUỖI KÝ TỰ ---
inline bool docNgayTuChuoi(const char* chuoiNgay, Date& ngayKetQua) {
    if (chuoiNgay == nullptr || chuoiNgay[0] == '\0') return false;
    char boDem[32];
    int doDai = 0;
    while (chuoiNgay[doDai] != '\0' && doDai < (int)sizeof(boDem) - 1) {
        boDem[doDai] = chuoiNgay[doDai];
        doDai++;
    }
    boDem[doDai] = '\0';

    // Xóa khoảng trắng đầu cuối
    while (doDai > 0 && (boDem[doDai - 1] == ' ' || boDem[doDai - 1] == '\t' || boDem[doDai - 1] == '\r' || boDem[doDai - 1] == '\n')) {
        boDem[doDai - 1] = '\0';
        doDai--;
    }
    int viTriDau = 0;
    while (viTriDau < doDai && (boDem[viTriDau] == ' ' || boDem[viTriDau] == '\t')) viTriDau++;
    if (viTriDau > 0) {
        for (int i = 0; viTriDau + i <= doDai; ++i) boDem[i] = boDem[viTriDau + i];
    }
    if (boDem[0] == '\0') return false;

    for (int i = 0; boDem[i] != '\0'; ++i) {
        if ((boDem[i] < '0' || boDem[i] > '9') && boDem[i] != '/') return false;
    }

    int ngay = 0, thang = 0, nam = 0;
    char kyTuThua = '\0';
    if (sscanf(boDem, "%d/%d/%d %c", &ngay, &thang, &nam, &kyTuThua) == 3) {
        if (laNgayHopLe(ngay, thang, nam)) {
            ngayKetQua.ngay = ngay;
            ngayKetQua.thang = thang;
            ngayKetQua.nam = nam;
            return true;
        }
    }
    return false;
}
