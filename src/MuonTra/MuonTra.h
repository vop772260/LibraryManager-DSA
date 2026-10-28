#pragma once
#ifndef MUONTRA_H
#define MUONTRA_H

#include <cstdio>
#include <cstring>
#include "../Library/Config.h"
#include "../Library/Structs.h"
#include "../Library/DateTime.h"
#include "../Library/StringUtil.h"
#include "../DauSach/DauSach.h"
#include "../DocGia/DocGia.h"

// Tim luot muon dang muon (trangThai == 0) theo ma sach
NodeMuonTra* timMuonTraDangMuon(DanhSachMuonTra danhSachMuonTra, const char* maSach);

// Them luot muon vao dau danh sach lien ket (tra ve false neu cap phat bo nho that bai)
bool themMuonTraVaoDau(DanhSachMuonTra& danhSachMuonTra, const MuonTra& thongTinMuonTra);

// Kiem tra dieu kien muon sach cua doc gia (the hoat dong, khong giu sach qua han > 7 ngay, chua muon toi da 3 cuon, khong no sach bao mat)
bool kiemTraDieuKienMuon(const TheDocGia& theDocGia, const Date& ngayHienTai, char* thongBaoLoi = nullptr, int doDaiLoiToiDa = 0);

// Lay danh sach cac luot muon hien tai (dang muon hoac bao mat) cua doc gia phuc vu hien thi UI
int layDanhSachMuonHienTai(const TheDocGia& theDocGia, MuonTra dsMuonHienTai[], int soLuongToiDa);

// Thu thap danh sach cac ma sach doc gia dang giu (dang muon hoac lam mat)
int layDanhSachMaSachDangMuon(const TheDocGia& theDocGia, char dsMaSach[][MAX_MASACH], int soLuongToiDa);

// Kiem tra cuon sach maSach co phai la sach bao mat chua boi thuong cua doc gia khong
bool laSachBaoMat(const TheDocGia& theDocGia, const char* maSach);

// Doi soat dong bo du lieu muon tra: cap nhat so luot muon va trang thai cac cuon sach trong kho
void doiSoatDuLieuHeThong(TreeDocGia nutGocDocGia, DanhSachDauSach& dsDauSach);

// Thu thap doc gia muon sach qua han tu cay BST
void thuThapDocGiaQuaHan(TreeDocGia nutGocDocGia, const DanhSachDauSach& dsDauSach, const Date& ngayHienTai, DanhSachQuaHan& dsQuaHan);

// Sap xep danh sach doc gia qua han giam dan theo so ngay qua han
void sapXepDocGiaQuaHanGiamDan(DanhSachQuaHan& dsQuaHan);

// Nghiep vu: Muon sach (kiem tra du dieu kien -> ghi nhan muon sach)
bool thucHienMuonSach(TreeDocGia rootDocGia, DanhSachDauSach& dsDauSach, int maThe, const char* maSach, const Date& ngayMuon, char* thongBaoLoi = nullptr, int doDaiLoiToiDa = 0);

// Nghiep vu: Tra sach (ghi nhan tra sach, tinh so ngay qua han neu co)
bool thucHienTraSach(TreeDocGia rootDocGia, DanhSachDauSach& dsDauSach, int maThe, const char* maSach, const Date& ngayTra, int& soNgayQuaHan, char* thongBaoLoi = nullptr, int doDaiLoiToiDa = 0);

// Nghiep vu: Bao lam mat sach
bool thucHienBaoMatSach(TreeDocGia rootDocGia, DanhSachDauSach& dsDauSach, int maThe, const char* maSach, const Date& ngayBaoMat, char* thongBaoLoi = nullptr, int doDaiLoiToiDa = 0);

// Nghiep vu: Boi thuong sach da bao mat (tat toan sach mat de mo khoa quyen muon sach)
bool thucHienBoiThuongMatSach(TreeDocGia rootDocGia, int maThe, const char* maSach, char* thongBaoLoi = nullptr, int doDaiLoiToiDa = 0);

// Kiem tra cuon sach thuoc dau sach co dang duoc muon hay khong
bool dauSachDangMuon(const DauSach* dauSach);

// Kiem tra doc gia co lich su muon tra (dang muon, da tra hoac bao mat) hay chua
bool docGiaCoLichSuMuonTra(const TheDocGia& theDocGia);

// Kiem tra dau sach (theo ISBN) co bat ky ban sao nao tung phat sinh lich su muon tra trong cay doc gia khong
bool kiemTraDauSachCoTrongLichSu(TreeDocGia nutGocDocGia, const char* isbn);

// Doc va ghi lich su muon tra vao tep tin
bool docDanhSachMuonTraFile(FILE* f, DanhSachMuonTra& dsMuonTra, int soLuotMuon);
void ghiDanhSachMuonTraFile(FILE* f, DanhSachMuonTra dsMuonTra);

#endif // MUONTRA_H
