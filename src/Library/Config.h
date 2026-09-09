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
const int MAX_ISBN     = 15;   // Chuẩn ISBN-10 hoặc ISBN-13
const int MAX_TENSACH  = 100;  // Tên sách
const int MAX_TACGIA   = 50;   // Tên tác giả
const int MAX_THELOAI  = 35;   // Thể loại sách
const int MAX_MASACH   = 25;   // Mã cuốn sách (được sinh tự động: ISBN + số thứ tự)
const int MAX_VITRI    = 50;   // Vị trí lưu trữ (kệ, ngăn, tủ)

const int MAX_HO       = 40;   // Họ và tên đệm độc giả
const int MAX_TEN      = 15;   // Tên độc giả
const int MAX_PHAI     = 5;    // Phái: "Nam" hoặc "Nu"

// --- 2. QUY ĐỊNH NGHIỆP VỤ MƯỢN TRẢ ---
// Mỗi độc giả chỉ được mượn tối đa 3 cuốn sách tại một thời điểm
const int SO_SACH_MUON_TOI_DA = 3;

// Thời gian mượn tối đa cho 1 cuốn sách (tính theo ngày)
// Nếu giữ sách quá 7 ngày thì bị coi là quá hạn và không được mượn tiếp
const int SO_NGAY_MUON_TOI_DA = 7;

// Số lượng sách được thống kê trong chức năng xem top mượn nhiều nhất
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

// --- 6. ĐƯỜNG DẪN TẬP TIN DỮ LIỆU (FILE I/O) ---
#define FILE_DATA_DAUSACH "data/dausach.txt"
#define FILE_DATA_DOCGIA  "data/docgia.txt"

// --- 7. MÃ PHÍM BÀN PHÍM (CONSOLE KEY CODES) ---
const int KEY_ENTER     = 13;
const int KEY_ESC       = 27;
const int KEY_BACKSPACE = 8;
const int KEY_TAB       = 9;
const int KEY_SPACE     = 32;

// Mã phím điều hướng mở rộng
const int KEY_UP        = 72;
const int KEY_DOWN      = 80;
const int KEY_LEFT      = 75;
const int KEY_RIGHT     = 77;
const int KEY_F1        = 59;
const int KEY_F2        = 60;
const int KEY_F3        = 61;
const int KEY_F4        = 62;
const int KEY_PAGE_UP   = 73;
const int KEY_PAGE_DOWN = 81;
const int KEY_DELETE    = 83;

#endif // CONFIG_H
