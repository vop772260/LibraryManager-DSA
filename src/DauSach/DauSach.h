#pragma once

#include <iostream>
#include <cstring>
#include "../Library/Config.h"
#include "../Library/Structs.h"
#include "../Library/StringUtil.h"

// Tim cuon sach trong danh muc sach cua mot dau sach
NodeDanhMucSach* timDMSTheoMaSach(NodeDanhMucSach* pHead, const char* maSach);

// Tim dau sach va cuon sach cu the theo ma sach tren toan thu vien
DauSach* timDauSachTheoMaSach(const DanhSachDauSach& dsDauSach, const char* maSach, NodeDanhMucSach*& outDMS);

// Lay ten sach tu ma sach
bool layTenSachTheoMa(const DanhSachDauSach& dsDauSach, const char* maSach, char* destTenSach, int maxLen);

// Tim dau sach theo ISBN
DauSach* timDauSachTheoISBN(const DanhSachDauSach& dsDauSach, const char* isbn);

// Tim dau sach theo ten sach
DauSach* timDauSachTheoTen(const DanhSachDauSach& dsDauSach, const char* tenSach);

// Doc va ghi file Dau Sach
bool docFileDauSach(DanhSachDauSach& ds, const char* fileName);
bool ghiFileDauSach(const DanhSachDauSach& ds, const char* fileName);
