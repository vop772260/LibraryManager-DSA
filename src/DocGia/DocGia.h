#pragma once
#ifndef DOCGIA_H
#define DOCGIA_H

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../Library/Structs.h"
#include "../Library/Config.h"

//
// HÀM TÌM KIẾM & TỰ ĐỘNG TẠO MÃ THẺ
// 

// Tìm kiếm độc giả theo Mã thẻ (Trả về con trỏ NodeDocGia)
NodeDocGia* timKiemDocGia(TreeDocGia root, int maThe);

// Sinh danh sách số nguyên đệ quy theo thứ tự tầng (Level-order)
void sinhSoNguyenTuDongDeQuy(int low, int high, int curLevel, int targetLevel, int* danhSachSo, int& index);
void sinhSoNguyenTuDongDeQuy(int low, int high, int* danhSachSo, int& index);
int* sinhSoNguyenTuDong(int low, int high);

// Phát sinh mã thẻ độc giả tự động không trùng lặp
int taoMaTheTuDong(TreeDocGia root);


//
// CHỨC NĂNG A: THÊM / XÓA / HIỆU CHỈNH ĐỘC GIẢ
// 

// Thêm một NodeDocGia vào cây BST (Dùng con trỏ cấp 2 để thay đổi gốc root)
bool themDocGiaVaoCay(TreeDocGia* pRoot, NodeDocGia* p);

// Thêm mới độc giả với dữ liệu truyền vào (mã thẻ tự sinh, trạng thái mặc định hoạt động).
// Trả true nếu thành công, mã thẻ mới trả qua maTheOut (có thể truyền nullptr).
// Trả false khi: hết mã thẻ, họ/tên rỗng, phái không phải Nam/Nu, hoặc không tạo được node.
bool nhapVaoDocGia(TreeDocGia* pRoot, const char* ho, const char* ten, const char* phai, int* maTheOut);

// Hàm phụ trợ tìm nút thế mạng cho thuật toán xóa nút trên BST
void timNodeTheMang(NodeDocGia** p, NodeDocGia** q);

// Xóa độc giả theo Mã thẻ (Kiểm tra nếu đang mượn sách thì không cho xóa)
// Trả false nếu không tìm thấy hoặc độc giả đang mượn sách.
bool xoaDocGiaTheoMa(TreeDocGia* pRoot, int maThe);

// Hiệu chỉnh thông tin độc giả với dữ liệu truyền vào (không cho chỉnh sửa mã thẻ)
// ho/ten/phai: chuỗi rỗng hoặc nullptr = giữ nguyên. trangThai: 0 = khóa, 1 = hoạt động, <0 = giữ nguyên.
// Trả false nếu không tìm thấy độc giả hoặc phái không hợp lệ (khi đó không sửa gì).
bool hieuChinhDocGia(TreeDocGia root, int maThe, const char* ho, const char* ten, const char* phai, int trangThai);


// 
// CHỨC NĂNG B: XUẤT DANH SÁCH ĐỘC GIẢ
// 

// Chuyển toàn bộ con trỏ độc giả từ cây BST sang mảng tạm
// (duyệt LNR nên mảng có thứ tự MÃ THẺ TĂNG DẦN)
void chuyenCaySangDanhSachTam(TreeDocGia root, DanhSachDocGiaTam* dsTam);

// Sắp xếp mảng tạm theo TÊN + HỌ tăng dần
void sapXepDanhSachTamTheoTenHo(DanhSachDocGiaTam* dsTam);

// Đếm tổng số độc giả hiện có trên cây BST
int demSoDocGia(TreeDocGia root);

// Đọc và ghi danh sách độc giả từ/vào file
bool docFileDocGia(TreeDocGia& root, const char* fileName);
bool ghiFileDocGia(TreeDocGia root, const char* fileName);

// Đọc và ghi danh sách mượn trả từ/vào file (Tách riêng thành file độc lập)
bool docFileMuonTra(TreeDocGia root, DanhSachDauSach& dsDauSach, const char* fileName);
bool ghiFileMuonTra(TreeDocGia root, const char* fileName);

#endif // DOCGIA_H


