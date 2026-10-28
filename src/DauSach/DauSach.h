#pragma once
#ifndef DAUSACH_H
#define DAUSACH_H

#include <cstring>
#include "../Library/Config.h"
#include "../Library/Structs.h"
#include "../Library/StringUtil.h"

// Them dau sach co thu tu theo ten sach
bool themDauSachCoThuTu(DanhSachDauSach& dsDauSach, DauSach* dauSachMoi);

// Tim cuon sach trong danh muc sach cua mot dau sach
NodeDanhMucSach* timDMSTheoMaSach(DanhSachDanhMucSach danhSachDanhMuc, const char* maSach);

// Tim dau sach theo ISBN
bool isbnDaTonTai(const DanhSachDauSach& dsDauSach, const char* isbn);
void huyChiMuc();
DauSach* timDauSachTheoISBN(const DanhSachDauSach& dsDauSach, const char* isbn);

// Tim dau sach va cuon sach cu the theo ma sach tren toan thu vien
DauSach* timDauSachTheoMaSach(const DanhSachDauSach& dsDauSach, const char* maSach, NodeDanhMucSach*& nutDanhMucKetQua);

// Lay ten sach tu ma sach
bool layTenSachTheoMa(const DanhSachDauSach& dsDauSach, const char* maSach, char* chuoiTenSachKetQua, int doDaiToiDa);

// Tim dau sach theo ten sach
DauSach* timDauSachTheoTen(const DanhSachDauSach& dsDauSach, const char* tenSach);

// Tim danh sach dau sach theo tu khoa ten sach
int timDauSachTheoTuKhoa(const DanhSachDauSach& dsDauSach, const char* tuKhoa, DauSach* mangKetQua[], int soLuongKetQuaToiDa);

// Them danh muc sach (cac cuon sach cu the) vao dau sach
bool themDanhMucSach(DauSach* dauSach, int soLuong, const char* viTri, char* thongBaoLoi = nullptr, int doDaiLoiToiDa = 0);

// Them dau sach moi vao danh sach
bool themDauSach(DanhSachDauSach& dsDauSach, const char* isbn, const char* tenSach, int soTrang, const char* tacGia, int namXuatBan, const char* theLoai, int soLuong, const char* viTri, char* thongBaoLoi = nullptr, int doDaiLoiToiDa = 0);

// Hieu chinh thong tin dau sach (tu dong sap xep lai theo ten sach)
bool hieuChinhDauSach(DanhSachDauSach& dsDauSach, const char* isbn, const char* tenMoi, int soTrangMoi, const char* tacGiaMoi, int namXBMoi, const char* theLoaiMoi, char* thongBaoLoi = nullptr, int doDaiLoiToiDa = 0);

// Kiem tra dau sach co the xoa duoc khoi kho khong (ton tai va khong co cuon sach nao dang cho muon)
bool coTheXoaDauSach(const DanhSachDauSach& dsDauSach, const char* isbn, char* thongBaoLoi = nullptr, int doDaiLoiToiDa = 0);

// Xoa dau sach theo ISBN
bool xoaDauSach(DanhSachDauSach& dsDauSach, const char* isbn, char* thongBaoLoi = nullptr, int doDaiLoiToiDa = 0);

// Khoi tao lai trang thai toan bo ban sao trong kho ve san sang cho muon (phuc vu doi soat)
void khoiTaoTrangThaiKho(DanhSachDauSach& dsDauSach);

// Tang so luot muon cua dau sach chua maSach
bool tangLuotMuon(DanhSachDauSach& dsDauSach, const char* maSach);

// Phan trang danh muc sach cua dau sach (tra ve so luong ban sao cua trang)
int layTrangDanhMucSach(const DauSach* dauSach, int trang, int kichThuocTrang, DanhMucSach mangKetQua[], int& tongSoLuong);

// Tim thong tin chi tiet mot cuon sach trong dau sach theo ma sach
bool timCuonSachTrongDauSach(const DauSach* dauSach, const char* maSach, DanhMucSach& ketQua);

// Kiem tra dau sach co bat ky ban sao nao dang duoc muon khong
bool dauSachCoSachDangMuon(const DauSach* dauSach);

// Cap nhat trang thai muon / tra / thanh ly theo ma sach
bool muonSachTheoMa(DanhSachDauSach& dsDauSach, const char* maSach);
bool traSachTheoMa(DanhSachDauSach& dsDauSach, const char* maSach);
bool thanhLySachTheoMa(DanhSachDauSach& dsDauSach, const char* maSach, char* thongBaoLoi = nullptr, int doDaiLoiToiDa = 0);

// Lay so luong dau sach hien tai trong danh sach
int laySoLuongDauSach(const DanhSachDauSach& dsDauSach);

// Lay toan bo danh sach dau sach theo thu tu goc (da sap xep tang dan theo ten sach)
int layDanhSachDauSach(const DanhSachDauSach& dsDauSach, DauSach* danhSachXuat[]);

// Lay con tro dau sach theo chi so vi tri (0 <= viTri < n)
DauSach* layDauSachTheoChiSo(const DanhSachDauSach& dsDauSach, int viTri);

// Cau truc dieu kien loc dau sach da tieu chi
struct BoLocDauSach {
    char filterISBN[MAX_ISBN];
    char filterTenSach[MAX_TENSACH];
    char filterTheLoai[MAX_THELOAI];
    char filterTacGia[MAX_TACGIA];
    char filterNamXB[16];
    char filterSoTrang[16];
    int filterTinhTrang; // 0: Tat ca, 1: Con sach (cho muon duoc > 0), 2: Het sach (cho muon duoc == 0)

    BoLocDauSach() : filterTinhTrang(0) {
        filterISBN[0] = '\0';
        filterTenSach[0] = '\0';
        filterTheLoai[0] = '\0';
        filterTacGia[0] = '\0';
        filterNamXB[0] = '\0';
        filterSoTrang[0] = '\0';
    }
};

// Kiem tra bo loc dau sach co dang duoc kich hoat hay khong
bool boLocDangKichHoat(const BoLocDauSach& boLoc);

// Loc danh sach dau sach theo cac tieu chi trong BoLocDauSach
int locDanhSachDauSach(DauSach* const danhSachGoc[], int soLuongGoc,
                       const BoLocDauSach& boLoc,
                       DauSach* danhSachKetQua[], int soLuongToiDa);

// Sap xep dau sach theo The loai, sau do theo Ten sach tang dan
void sapXepTheoTheLoai(const DanhSachDauSach& dsDauSach, DauSach* danhSachXuat[]);

// Thong ke top sach co luot muon nhieu nhat
void layTopLuotMuon(const DanhSachDauSach& dsDauSach, DanhSachThongKeSach& danhSachThongKe);

// Thong ke tong quan kho dau sach
struct ThongKeDauSach {
    int tongDauSach = 0;
    int tongBanSao = 0;
    int banSaoChoMuonDuoc = 0;
};
void thongKeKhoDauSach(const DanhSachDauSach& dsDauSach, ThongKeDauSach& ketQua);

// Cau truc goi y tim kiem sach nhanh cho giao dien
struct SuggestSach {
    char maSach[MAX_MASACH];
    char tenSach[MAX_TENSACH];
    char viTri[MAX_VITRI];
};

// Tim danh sach goi y sach san sang cho muon theo tu khoa
void timGoiYSach(const DanhSachDauSach& dsDauSach, const char* tuKhoa, SuggestSach* danhSachGoiY, int soLuongToiDa, int& soLuongTimDuoc);

// Luu tru va nap du lieu dau sach
bool docFileDauSach(DanhSachDauSach& dsDauSach, const char* tenTepTin);
bool ghiFileDauSach(const DanhSachDauSach& dsDauSach, const char* tenTepTin);

#endif // DAUSACH_H
