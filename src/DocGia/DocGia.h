#pragma once
#ifndef DOCGIA_H
#define DOCGIA_H

#include <cstdlib>
#include <cstring>
#include "../Library/Structs.h"

//
// HAM TIM KIEM & TU DONG TAO MA THE
// 

// Tim kiem doc gia theo Ma the (Tra ve con tro NodeDocGia)
NodeDocGia* timKiemDocGia(TreeDocGia nutGoc, int maTheCanTim);

// Sinh danh sach so nguyen theo trung vi tung tang tu trai sang phai (Level-order bang Queue)
int* sinhSoNguyenTuDong(int giaTriNhoNhat, int giaTriLonNhat);

// Quan ly mang phat sinh ma the tu dong theo trung vi
extern int dsMaTheTrungVi[MAX_DOCGIA];
extern int conTroMaThe;
extern bool daKhoiTaoDsMaThe;
void khoiTaoDanhSachMaThe();

// Kiem tra xem he thong con ma the kha dung de cap moi hay khong
bool conMaTheKhaDung();

// Phat sinh ma the doc gia tu dong khong trung lap
int taoMaTheTuDong(TreeDocGia nutGoc);


//
// QUAN LY THE DOC GIA (THEM / XOA / HIEU CHINH)
// 

// Them mot NodeDocGia vao cay BST (Dung con tro cap 2 de thay doi goc)
bool themDocGiaVaoCay(TreeDocGia* conTroGoc, NodeDocGia* nutDocGiaMoi);

// Them moi doc gia voi du lieu truyen vao (ma the tu sinh, trang thai hoat dong hoac bi khoa).
// Tra true neu thanh cong, ma the moi tra qua maTheKetQua (co the truyen nullptr).
// Tra false khi: het ma the, ho/ten rong, phai khong phai Nam/Nu, trang thai khong hop le, hoac khong tao duoc node.
bool nhapVaoDocGia(TreeDocGia* conTroGoc, const char* hoDocGia, const char* tenDocGia, const char* phaiDocGia, int trangThai = THE_HOAT_DONG, int* maTheKetQua = nullptr, char* thongBaoLoi = nullptr, int doDaiLoiToiDa = 0);

// Kiem tra xem doc gia co the xoa duoc hay khong (ton tai va chua tung co lich su muon tra)
bool coTheXoaDocGia(TreeDocGia nutGoc, int maThe, char* thongBaoLoi = nullptr, int doDaiLoiToiDa = 0);

// Xoa doc gia theo Ma the (Chi cho phep xoa khi doc gia chua tung co lich su muon tra)
// Tra false neu khong tim thay hoac doc gia da tung phat sinh giao dich muon/tra/bao mat.
bool xoaDocGiaTheoMa(TreeDocGia* conTroGoc, int maTheCanXoa, char* thongBaoLoi = nullptr, int doDaiLoiToiDa = 0);

// Hieu chinh thong tin doc gia voi du lieu truyen vao (khong cho chinh sua ma the)
// ho/ten/phai: chuoi rong hoac nullptr = giu nguyen. trangThai: 0 = khoa, 1 = hoat dong, <0 = giu nguyen.
// Tra false neu khong tim thay doc gia hoac phai khong hop le (khi do khong sua gi).
bool hieuChinhDocGia(TreeDocGia nutGoc, int maTheCanSua, const char* hoMoi, const char* tenMoi, const char* phaiMoi, int trangThaiMoi, char* thongBaoLoi = nullptr, int doDaiLoiToiDa = 0);


// 
// TRUY XUAT VA SAP XEP DANH SACH DOC GIA
// 

// Cau truc goi y tim kiem doc gia nhanh cho giao dien
struct SuggestDocGia {
    int maThe;
    char hoTen[MAX_HO + MAX_TEN + 2];
    int trangThai;
    int soSachMuon;
};

// Tim danh sach goi y doc gia theo ma the hoac ho ten
void timGoiYDocGia(TreeDocGia nutGoc, const char* tuKhoa, SuggestDocGia* danhSachGoiY, int soLuongToiDa, int& soLuongTimDuoc);

// Duyet toan bo cay doc gia theo thu tu LNR (In-Order)
template <typename ThaoTac>
void duyetCayDocGia(TreeDocGia nutGoc, ThaoTac thaoTac) {
    if (nutGoc == nullptr) return;
    duyetCayDocGia(nutGoc->pLeft, thaoTac);
    thaoTac(nutGoc->data);
    duyetCayDocGia(nutGoc->pRight, thaoTac);
}

// Chuyen toan bo con tro doc gia tu cay BST sang mang tam
// (duyet LNR nen mang co thu tu MA THE TANG DAN)
void chuyenCaySangDanhSachTam(TreeDocGia nutGoc, DanhSachDocGiaTam* danhSachTam);

// Sap xep mang tam theo TEN + HO tang dan
void sapXepDanhSachTamTheoTenHo(DanhSachDocGiaTam* danhSachTam);

// Thong ke tong quan hoat dong cua he thong doc gia
struct ThongKeDocGia {
    int tongDocGia = 0;
    int theHoatDong = 0;
    int theBiKhoa = 0;
    int docGiaDangMuon = 0;
    int tongSoSachDangMuon = 0;
};
void thongKeHeThongDocGia(TreeDocGia nutGoc, ThongKeDocGia& ketQua);

// Can bang cay nhi phan tim kiem bang mang trung gian
void canBangCay(TreeDocGia& nutGoc);

// Luu tru va nap du lieu doc gia kem lich su muon tra
bool docFileDocGia(TreeDocGia& nutGoc, const char* tenTepTin);
bool ghiFileDocGia(TreeDocGia nutGoc, const char* tenTepTin);

#endif // DOCGIA_H


