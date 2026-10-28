#pragma once
#ifndef CONFIG_H
#define CONFIG_H

// ============================================================================
// File: Config.h - Cac hang so cau hinh, ma trang thai va gioi han he thong
// ============================================================================

// --- GIOI HAN DU LIEU ---
// So luong dau sach toi da quan ly bang mang con tro tuyen tinh
const int MAX_DAUSACH = 10000;

// Gioi han so luong doc gia toi da (dung cho mang con tro phu khi xuat danh sach)
const int MAX_DOCGIA = 10000;

// Do dai toi da cho cac chuoi ky tu (da tinh ky tu ket thuc chuoi '\0')
// Ma the doc gia: MAX_DOCGIA = 10000 -> ma tu 1..10000 (toi da 5 chu so + '\0' = 6 bytes)
const int MAX_MADOCGIA = 6;
const int MAX_MATHE    = 6;

// Ma ISBN: Chuan ISBN-13 quoc te gom 13 chu so + 4 dau gach noi dinh dang = 17 ky tu (+ '\0' = 18 bytes)
const int MAX_ISBN     = 18;

// Ma cuon sach: Ghep tu ISBN (toi da 17 ky tu) + '-' (1 ky tu) + STT ban sao (toi da 3 chu so 01..999) = 21 ky tu (+ '\0' = 22 bytes)
const int MAX_MASACH   = 22;

const int MAX_TENSACH  = 100;  // Ten sach
const int MAX_TACGIA   = 50;   // Ten tac gia
const int MAX_THELOAI  = 35;   // The loai sach
const int MAX_VITRI    = 50;   // Vi tri luu tru (ke, ngan, tu)

const int MAX_HO       = 40;   // Ho va ten dem doc gia
const int MAX_TEN      = 15;   // Ten doc gia
const int MAX_PHAI     = 5;    // Phai: "Nam" hoac "Nu"

// Do dai toi da cho thong diep bao loi he thong
const int MAX_THONGBAOLOI = 256;

// --- QUY DINH NGHIEP VU MUON TRA ---
// Moi doc gia chi duoc muon toi da 3 cuon sach tai mot thoi diem
const int SO_SACH_MUON_TOI_DA = 3;

// Thoi gian muon toi da cho 1 cuon sach (tinh theo ngay)
// Neu giu sach qua 7 ngay thi bi coi la qua han va khong duoc muon tiep
const int SO_NGAY_MUON_TOI_DA = 7;

// So luong sach thong ke top muon nhieu nhat
const int TOP_SACH_MUON = 10;

// --- TRANG THAI CUA SACH TRONG DANH MUC SACH (DMS) ---
// 0: Cho muon duoc (sach dang o trong kho thu vien)
// 1: Da co doc gia muon
// 2: Sach da thanh ly (hong, mat hoac loai bo)
const int SACH_CHO_MUON  = 0;
const int SACH_DA_MUON   = 1;
const int SACH_THANH_LY  = 2;

// --- TRANG THAI THE DOC GIA ---
// 0: The bi khoa (khong duoc phep muon sach)
// 1: The dang hoat dong (duoc quyen muon sach)
const int THE_KHOA       = 0;
const int THE_HOAT_DONG  = 1;

// --- TRANG THAI MUON TRA (MUONTRA) ---
// 0: Sach dang muon (chua tra)
// 1: Da tra sach thanh cong
// 2: Lam mat sach
const int MUON_DANG_MUON = 0;
const int MUON_DA_TRA    = 1;
const int MUON_LAM_MAT   = 2;

// --- DUONG DAN TAP TIN DU LIEU ---
static const char* const FILE_DATA_DAUSACH = "data/dausach.txt";
static const char* const FILE_DATA_DOCGIA  = "data/docgia.txt";

// --- HAM TOAN HOC CO BAN ---
template <typename T>
inline T timMin(T a, T b) {
    return (a < b) ? a : b;
}

template <typename T>
inline T timMax(T a, T b) {
    return (a > b) ? a : b;
}

inline float timMin(float a, int b) { return a < (float)b ? a : (float)b; }
inline float timMin(int a, float b) { return (float)a < b ? (float)a : b; }
inline float timMax(float a, int b) { return a > (float)b ? a : (float)b; }
inline float timMax(int a, float b) { return (float)a > b ? (float)a : b; }

#endif // CONFIG_H
