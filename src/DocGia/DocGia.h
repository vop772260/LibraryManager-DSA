#pragma once
#ifndef DOCGIA_H
#ifndef DOCGIA_H
#define DOCGIA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../Library/Structs.h"

// ============================================================================
// HÀM TÌM KIẾM & TỰ ĐỘNG TẠO MÃ THẺ
// ============================================================================

// Tìm kiếm độc giả theo Mã thẻ (Trả về con trỏ NodeDocGia)
NodeDocGia* timKiemDocGia(TreeDocGia root, int maThe);

// Lấy mã thẻ lớn nhất trên cây BST để sinh mã tự động
int layMaTheMax(TreeDocGia root);

// Tự động sinh mã thẻ không trùng (Mã max + 1)
int taoMaTheTuDong(TreeDocGia root);


// ============================================================================
// CHỨC NĂNG A: THÊM / XÓA / HIỆU CHỈNH ĐỘC GIẢ
// ============================================================================

// Thêm một NodeDocGia vào cây BST (Dùng con trỏ cấp 2 để thay đổi gốc root)
bool themDocGiaVaoCay(TreeDocGia* pRoot, NodeDocGia* p);

// Hàm nhập và thêm mới độc giả
void nhapVaoDocGia(TreeDocGia* pRoot);

// Hàm phụ trợ tìm nút thế mạng cho thuật toán xóa nút trên BST
void timNodeTheMang(NodeDocGia** p, NodeDocGia** q);

// Xóa độc giả theo Mã thẻ (Kiểm tra nếu đang mượn sách thì không cho xóa)
bool xoaDocGiaTheoMa(TreeDocGia* pRoot, int maThe);

// Hiệu chỉnh thông tin độc giả (không cho chỉnh sửa mã thẻ)
bool hieuChinhDocGia(TreeDocGia root, int maThe);


// ============================================================================
// CHỨC NĂNG B: IN DANH SÁCH ĐỘC GIẢ
// ============================================================================

// In thông tin 1 độc giả ra màn hình dưới dạng hàng
void inMotDocGia(const TheDocGia* dg);

// B1: In danh sách độc giả theo MÃ THẺ TĂNG DẦN (Duyệt LNR)
void inDocGiaTheoMaTangDan(TreeDocGia root);

// B2: Chuyển toàn bộ con trỏ độc giả từ cây BST sang mảng tạm
void chuyenCaySangDanhSachTam(TreeDocGia root, DanhSachDocGiaTam* dsTam);

// Sắp xếp mảng tạm theo TÊN + HỌ tăng dần
void sapXepDanhSachTamTheoTenHo(DanhSachDocGiaTam* dsTam);

// B2: In danh sách độc giả theo TÊN + HỌ TĂNG DẦN
void inDocGiaTheoTenHoTangDan(TreeDocGia root);

#endif // DOCGIA_H



