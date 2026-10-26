#pragma once
#ifndef DOCGIA_H
#define DOCGIA_H

#include <cstdlib>
#include <cstring>
#include "../Library/Structs.h"

//
// HÀM TÌM KIẾM & TỰ ĐỘNG TẠO MÃ THẺ
// 

// Tìm kiếm độc giả theo Mã thẻ (Trả về con trỏ NodeDocGia)
NodeDocGia* timKiemDocGia(TreeDocGia nutGoc, int maTheCanTim);

// Sinh danh sách số nguyên theo trung vị từng tầng từ trái sang phải (Level-order bằng Queue)
int* sinhSoNguyenTuDong(int giaTriNhoNhat, int giaTriLonNhat);

// Quản lý mảng phát sinh mã thẻ tự động theo trung vị
extern int dsMaTheTrungVi[MAX_DOCGIA];
extern int conTroMaThe;
extern bool daKhoiTaoDsMaThe;
void khoiTaoDanhSachMaThe();

// Kiểm tra xem hệ thống còn mã thẻ khả dụng để cấp mới hay không
bool conMaTheKhaDung();

// Phát sinh mã thẻ độc giả tự động không trùng lặp
int taoMaTheTuDong(TreeDocGia nutGoc);


//
// QUẢN LÝ THẺ ĐỘC GIẢ (THÊM / XÓA / HIỆU CHỈNH)
// 

// Thêm một NodeDocGia vào cây BST (Dùng con trỏ cấp 2 để thay đổi gốc)
bool themDocGiaVaoCay(TreeDocGia* conTroGoc, NodeDocGia* nutDocGiaMoi);

// Thêm mới độc giả với dữ liệu truyền vào (mã thẻ tự sinh, trạng thái hoạt động hoặc bị khóa).
// Trả true nếu thành công, mã thẻ mới trả qua maTheKetQua (có thể truyền nullptr).
// Trả false khi: hết mã thẻ, họ/tên rỗng, phái không phải Nam/Nu, trạng thái không hợp lệ, hoặc không tạo được node.
bool nhapVaoDocGia(TreeDocGia* conTroGoc, const char* hoDocGia, const char* tenDocGia, const char* phaiDocGia, int trangThai = THE_HOAT_DONG, int* maTheKetQua = nullptr, char* thongBaoLoi = nullptr, int doDaiLoiToiDa = 0);

// Kiểm tra xem độc giả có thể xóa được hay không (tồn tại và chưa từng có lịch sử mượn trả)
bool coTheXoaDocGia(TreeDocGia nutGoc, int maThe, char* thongBaoLoi = nullptr, int doDaiLoiToiDa = 0);

// Xóa độc giả theo Mã thẻ (Chỉ cho phép xóa khi độc giả chưa từng có lịch sử mượn trả)
// Trả false nếu không tìm thấy hoặc độc giả đã từng phát sinh giao dịch mượn/trả/báo mất.
bool xoaDocGiaTheoMa(TreeDocGia* conTroGoc, int maTheCanXoa, char* thongBaoLoi = nullptr, int doDaiLoiToiDa = 0);

// Hiệu chỉnh thông tin độc giả với dữ liệu truyền vào (không cho chỉnh sửa mã thẻ)
// ho/ten/phai: chuỗi rỗng hoặc nullptr = giữ nguyên. trangThai: 0 = khóa, 1 = hoạt động, <0 = giữ nguyên.
// Trả false nếu không tìm thấy độc giả hoặc phái không hợp lệ (khi đó không sửa gì).
bool hieuChinhDocGia(TreeDocGia nutGoc, int maTheCanSua, const char* hoMoi, const char* tenMoi, const char* phaiMoi, int trangThaiMoi, char* thongBaoLoi = nullptr, int doDaiLoiToiDa = 0);


// 
// TRUY XUẤT VÀ SẮP XẾP DANH SÁCH ĐỘC GIẢ
// 

// Cấu trúc gợi ý tìm kiếm độc giả nhanh cho giao diện
struct SuggestDocGia {
    int maThe;
    char hoTen[MAX_HO + MAX_TEN + 2];
    int trangThai;
    int soSachMuon;
};

// Tìm danh sách gợi ý độc giả theo mã thẻ hoặc họ tên
void timGoiYDocGia(TreeDocGia nutGoc, const char* tuKhoa, SuggestDocGia* danhSachGoiY, int soLuongToiDa, int& soLuongTimDuoc);

// Duyệt toàn bộ cây độc giả theo thứ tự LNR (In-Order)
template <typename ThaoTac>
void duyetCayDocGia(TreeDocGia nutGoc, ThaoTac thaoTac) {
    if (nutGoc == nullptr) return;
    duyetCayDocGia(nutGoc->pLeft, thaoTac);
    thaoTac(nutGoc->data);
    duyetCayDocGia(nutGoc->pRight, thaoTac);
}

// Chuyển toàn bộ con trỏ độc giả từ cây BST sang mảng tạm
// (duyệt LNR nên mảng có thứ tự MÃ THẺ TĂNG DẦN)
void chuyenCaySangDanhSachTam(TreeDocGia nutGoc, DanhSachDocGiaTam* danhSachTam);

// Sắp xếp mảng tạm theo TÊN + HỌ tăng dần
void sapXepDanhSachTamTheoTenHo(DanhSachDocGiaTam* danhSachTam);

// Thống kê tổng quan hoạt động của hệ thống độc giả
struct ThongKeDocGia {
    int tongDocGia = 0;
    int theHoatDong = 0;
    int theBiKhoa = 0;
    int docGiaDangMuon = 0;
    int tongSoSachDangMuon = 0;
};
void thongKeHeThongDocGia(TreeDocGia nutGoc, ThongKeDocGia& ketQua);

// Cân bằng cây nhị phân tìm kiếm bằng mảng trung gian
void canBangCay(TreeDocGia& nutGoc);

// Lưu trữ và nạp dữ liệu độc giả kèm lịch sử mượn trả
bool docFileDocGia(TreeDocGia& nutGoc, const char* tenTepTin);
bool ghiFileDocGia(TreeDocGia nutGoc, const char* tenTepTin);

#endif // DOCGIA_H


