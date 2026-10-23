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
NodeMuonTra* timMuonTraDangMuon(NodeMuonTra* pHead, const char* maSach);

// Them luot muon vao cuoi danh sach lien ket
void themMuonTraVaoCuoi(NodeMuonTra*& pHead, const MuonTra& mt);

// Kiem tra dieu kien muon sach cua doc gia
bool kiemTraDieuKienMuon(const TheDocGia& dg, const Date& ngayHienTai, char* lyDoLoi = nullptr, int maxLen = 0);

// Thu thap doc gia muon sach qua han tu cay BST
void thuThapDocGiaQuaHan(TreeDocGia root, const DanhSachDauSach& dsDauSach, const Date& ngayHT, DanhSachQuaHan& dsQuaHan);

// Sap xep danh sach doc gia qua han giam dan theo so ngay qua han
void sapXepDocGiaQuaHanGiamDan(DanhSachQuaHan& dsQuaHan);

// Nghiep vu: Muon sach (kiem tra du dieu kien -> ghi nhan muon sach)
bool thucHienMuonSach(TreeDocGia rootDocGia, DanhSachDauSach& dsDauSach, int maThe, const char* maSach, const Date& ngayMuon, char* thongBaoLoi = nullptr, int maxLen = 0);

// Nghiep vu: Tra sach (ghi nhan tra sach, tinh so ngay qua han neu co)
bool thucHienTraSach(TreeDocGia rootDocGia, DanhSachDauSach& dsDauSach, int maThe, const char* maSach, const Date& ngayTra, int& quaHan, char* thongBaoLoi = nullptr, int maxLen = 0);

// Nghiep vu: Bao lam mat sach
bool thucHienBaoMatSach(TreeDocGia rootDocGia, DanhSachDauSach& dsDauSach, int maThe, const char* maSach, const Date& ngayBaoMat, char* thongBaoLoi = nullptr, int maxLen = 0);

// Doc va ghi file Muon Tra (Tach rieng thanh file doc lap)
bool docFileMuonTra(TreeDocGia root, DanhSachDauSach& dsDauSach, const char* fileName);
bool ghiFileMuonTra(TreeDocGia root, const char* fileName);

#endif // MUONTRA_H
