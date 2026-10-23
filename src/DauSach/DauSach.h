#pragma once
#ifndef DAUSACH_H
#define DAUSACH_H

#include <cstring>
#include "../Library/Config.h"
#include "../Library/Structs.h"
#include "../Library/StringUtil.h"

// Them dau sach co thu tu theo ten sach
bool themDauSachCoThuTu(DanhSachDauSach& ds, DauSach* pDS);

// Tim cuon sach trong danh muc sach cua mot dau sach
NodeDanhMucSach* timDMSTheoMaSach(NodeDanhMucSach* pHead, const char* maSach);

// Tim dau sach theo ISBN
DauSach* timDauSachTheoISBN(const DanhSachDauSach& dsDauSach, const char* isbn);

// Tim dau sach va cuon sach cu the theo ma sach tren toan thu vien
DauSach* timDauSachTheoMaSach(const DanhSachDauSach& dsDauSach, const char* maSach, NodeDanhMucSach*& outDMS);

// Lay ten sach tu ma sach
bool layTenSachTheoMa(const DanhSachDauSach& dsDauSach, const char* maSach, char* destTenSach, int maxLen);

// Tim dau sach theo ten sach
DauSach* timDauSachTheoTen(const DanhSachDauSach& dsDauSach, const char* tenSach);

// Tim danh sach dau sach theo tu khoa ten sach
int timDauSachTheoTuKhoa(const DanhSachDauSach& ds, const char* tuKhoa, DauSach* ketQua[], int maxKetQua);

// Them danh muc sach (cac cuon sach cu the) vao dau sach
bool themDanhMucSach(DauSach* p, int soLuong, const char* viTri);

// Them dau sach moi vao danh sach
bool themDauSach(DanhSachDauSach& ds, const char* isbn, const char* tenSach, int soTrang, const char* tacGia, int namXuatBan, const char* theLoai, int soLuong, const char* viTri);

// Hieu chinh thong tin dau sach (tu dong sap xep lai theo ten sach)
bool hieuChinhDauSach(DanhSachDauSach& ds, const char* isbn, const char* tenMoi, int soTrangMoi, const char* tacGiaMoi, int namXBMoi, const char* theLoaiMoi);

// Xoa dau sach theo ISBN
bool xoaDauSach(DanhSachDauSach& ds, const char* isbn);

// Lay cuon sach co the muon
NodeDanhMucSach* laySachCoTheMuon(const DauSach* p);

// Cap nhat trang thai muon / tra / thanh ly theo ma sach
bool muonSachTheoMa(DanhSachDauSach& ds, const char* maSach);
bool traSachTheoMa(DanhSachDauSach& ds, const char* maSach);
bool thanhLySachTheoMa(DanhSachDauSach& ds, const char* maSach);

// Sap xep dau sach theo The loai, sau do theo Ten sach tang dan
void sapXepTheoTheLoai(const DanhSachDauSach& ds, DauSach* out[]);

// Thong ke top sach co luot muon nhieu nhat
void layTopLuotMuon(const DanhSachDauSach& ds, DanhSachThongKeSach& out);

// Doc va ghi file Dau Sach
bool docFileDauSach(DanhSachDauSach& ds, const char* fileName);
bool ghiFileDauSach(const DanhSachDauSach& ds, const char* fileName);

// Doc va ghi file Danh Muc Sach (Tach rieng thanh file doc lap)
bool docFileDanhMucSach(DanhSachDauSach& ds, const char* fileName);
bool ghiFileDanhMucSach(const DanhSachDauSach& ds, const char* fileName);

#endif // DAUSACH_H
