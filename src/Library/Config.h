#pragma once
#ifndef CONFIG_H
#define CONFIG_H

// ============================================================================
// File: Config.h - Các hằng số cấu hình, mã trạng thái và giới hạn hệ thống
// ============================================================================

// --- 1. GIỚI HẠN DỮ LIỆU ---
// Số lượng đầu sách tối đa quản lý bằng mảng con trỏ tuyến tính
const int MAX_DAUSACH = 10000;

// Giới hạn số lượng độc giả tối đa (dùng cho mảng con trỏ phụ khi xuất danh sách)
const int MAX_DOCGIA = 10000;

// Độ dài tối đa cho các chuỗi ký tự (đã tính ký tự kết thúc chuỗi '\0')
// 1. Mã thẻ độc giả: MAX_DOCGIA = 10000 -> mã từ 1..10000 (tối đa 5 chữ số + '\0' = 6 bytes)
const int MAX_MADOCGIA = 6;
const int MAX_MATHE    = 6;

// 2. Mã ISBN: Chuẩn ISBN-13 quốc tế gồm 13 chữ số + 4 dấu gạch nối định dạng = 17 ký tự (+ '\0' = 18 bytes)
const int MAX_ISBN     = 18;

// 3. Mã cuốn sách: Ghép từ ISBN (tối đa 17 ký tự) + '-' (1 ký tự) + STT bản sao (tối đa 3 chữ số 01..999) = 21 ký tự (+ '\0' = 22 bytes)
const int MAX_MASACH   = 22;

const int MAX_TENSACH  = 100;  // Tên sách
const int MAX_TACGIA   = 50;   // Tên tác giả
const int MAX_THELOAI  = 35;   // Thể loại sách
const int MAX_VITRI    = 50;   // Vị trí lưu trữ (kệ, ngăn, tủ)

const int MAX_HO       = 40;   // Họ và tên đệm độc giả
const int MAX_TEN      = 15;   // Tên độc giả
const int MAX_PHAI     = 5;    // Phái: "Nam" hoặc "Nu"

// Độ dài tối đa cho thông điệp báo lỗi hệ thống
const int MAX_THONGBAOLOI = 256;

// --- 2. QUY ĐỊNH NGHIỆP VỤ MƯỢN TRẢ ---
// Mỗi độc giả chỉ được mượn tối đa 3 cuốn sách tại một thời điểm
const int SO_SACH_MUON_TOI_DA = 3;

// Thời gian mượn tối đa cho 1 cuốn sách (tính theo ngày)
// Nếu giữ sách quá 7 ngày thì bị coi là quá hạn và không được mượn tiếp
const int SO_NGAY_MUON_TOI_DA = 7;

// Số lượng sách thống kê top mượn nhiều nhất
const int TOP_SACH_MUON = 10;

// --- 3. TRẠNG THÁI CỦA SÁCH TRONG DANH MỤC SÁCH (DMS) ---
// 0: Cho mượn được (sách đang ở trong kho thư viện)
// 1: Đã có độc giả mượn
// 2: Sách đã thanh lý (hỏng, mất hoặc loại bỏ)
const int SACH_CHO_MUON  = 0;
const int SACH_DA_MUON   = 1;
const int SACH_THANH_LY  = 2;

// --- 4. TRẠNG THÁI THẺ ĐỘC GIẢ ---
// 0: Thẻ bị khóa (không được phép mượn sách)
// 1: Thẻ đang hoạt động (được quyền mượn sách)
const int THE_KHOA       = 0;
const int THE_HOAT_DONG  = 1;

// --- 5. TRẠNG THÁI MƯỢN TRẢ (MUONTRA) ---
// 0: Sách đang mượn (chưa trả)
// 1: Đã trả sách thành công
// 2: Làm mất sách
const int MUON_DANG_MUON = 0;
const int MUON_DA_TRA    = 1;
const int MUON_LAM_MAT   = 2;

// --- 6. ĐƯỜNG DẪN TẬP TIN DỮ LIỆU ---
#define FILE_DATA_DAUSACH     "data/dausach.txt"
#define FILE_DATA_DOCGIA      "data/docgia.txt"

// --- 7. HÀM TOÁN HỌC CƠ BẢN THUẦN TÚY (THAY THẾ STL <algorithm>) ---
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
