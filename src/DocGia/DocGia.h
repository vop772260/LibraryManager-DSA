#pragma once
#ifndef DOCGIA_H
#define DOCGIA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../Library/Structs.h"

//
// HÀM TÌM KIẾM & TỰ ĐỘNG TẠO MÃ THẺ
// 

// Tìm kiếm độc giả theo Mã thẻ (Trả về con trỏ NodeDocGia)
NodeDocGia* timKiemDocGia(TreeDocGia root, int maThe);

// Sinh danh sách số nguyên tự động theo thuật toán chia đôi (tránh suy biến cây BST)
void sinhSoNguyenTuDongDeQuy(int low, int high, int* danhSachSo, int& index);
int* sinhSoNguyenTuDong(int low, int high);

// Tự động sinh mã thẻ không trùng từ danh sách số sinh tự động
int taoMaTheTuDong(TreeDocGia root);


//
// CHỨC NĂNG A: THÊM / XÓA / HIỆU CHỈNH ĐỘC GIẢ
// 

// Thêm một NodeDocGia vào cây BST (Dùng con trỏ cấp 2 để thay đổi gốc root)
bool themDocGiaVaoCay(TreeDocGia* pRoot, NodeDocGia* p);

// [UI] Hàm nhập và thêm mới độc giả (nhập liệu bằng cin -> do UI cài đặt,
//      bên trong gọi bản xử lý dữ liệu ở dưới)
void nhapVaoDocGia(TreeDocGia* pRoot);

// [LOGIC] Thêm mới độc giả với dữ liệu truyền vào (mã thẻ tự sinh, trạng thái mặc định hoạt động).
// Trả true nếu thành công, mã thẻ mới trả qua maTheOut (có thể truyền nullptr).
// Trả false khi: hết mã thẻ, họ/tên rỗng, phái không phải Nam/Nu, hoặc không tạo được node.
bool nhapVaoDocGia(TreeDocGia* pRoot, const char* ho, const char* ten, const char* phai, int* maTheOut);

// Hàm phụ trợ tìm nút thế mạng cho thuật toán xóa nút trên BST
void timNodeTheMang(NodeDocGia** p, NodeDocGia** q);

// Xóa độc giả theo Mã thẻ (Kiểm tra nếu đang mượn sách thì không cho xóa)
// Trả false nếu không tìm thấy hoặc độc giả đang mượn sách.
bool xoaDocGiaTheoMa(TreeDocGia* pRoot, int maThe);

// [UI] Hiệu chỉnh thông tin độc giả (nhập liệu bằng cin -> do UI cài đặt,
//      bên trong gọi bản xử lý dữ liệu ở dưới)
bool hieuChinhDocGia(TreeDocGia root, int maThe);

// [LOGIC] Hiệu chỉnh thông tin độc giả với dữ liệu truyền vào (không cho chỉnh sửa mã thẻ)
// ho/ten/phai: chuỗi rỗng hoặc nullptr = giữ nguyên. trangThai: 0 = khóa, 1 = hoạt động, <0 = giữ nguyên.
// Trả false nếu không tìm thấy độc giả hoặc phái không hợp lệ (khi đó không sửa gì).
bool hieuChinhDocGia(TreeDocGia root, int maThe, const char* ho, const char* ten, const char* phai, int trangThai);


// 
// CHỨC NĂNG B: IN DANH SÁCH ĐỘC GIẢ
// 

// [UI] In thông tin 1 độc giả ra màn hình dưới dạng hàng
void inMotDocGia(const TheDocGia* dg);

// [UI] B1: In danh sách độc giả theo MÃ THẺ TĂNG DẦN (Duyệt LNR)
void inDocGiaTheoMaTangDan(TreeDocGia root);

// [LOGIC] B2: Chuyển toàn bộ con trỏ độc giả từ cây BST sang mảng tạm
//         (duyệt LNR nên mảng có thứ tự MÃ THẺ TĂNG DẦN)
void chuyenCaySangDanhSachTam(TreeDocGia root, DanhSachDocGiaTam* dsTam);

// [LOGIC] Sắp xếp mảng tạm theo TÊN + HỌ tăng dần
void sapXepDanhSachTamTheoTenHo(DanhSachDocGiaTam* dsTam);

// [UI] B2: In danh sách độc giả theo TÊN + HỌ TĂNG DẦN
void inDocGiaTheoTenHoTangDan(TreeDocGia root);

// Đọc và ghi danh sách độc giả từ/vào file
bool docFileDocGia(TreeDocGia& root, const char* fileName);
bool ghiFileDocGia(TreeDocGia root, const char* fileName);

#endif // DOCGIA_H


