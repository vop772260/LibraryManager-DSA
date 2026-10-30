#pragma once
#ifndef UI_TAB_DAUSACH_H
#define UI_TAB_DAUSACH_H

#include "raylib.h"
#include "UIConfig.h"
#include "UIWidgets.h"
#include "UIState.h"
#include "../DauSach/DauSach.h"
#include "../DocGia/DocGia.h"
#include "../MuonTra/MuonTra.h"

#include <cstdio>
#include <cstring>
#include <cctype>
#include <cstdlib>

// ============================================================================
// File: UITabDauSach.h - Giao dien quan ly dau sach va danh muc sach
// ============================================================================

static void thucHienXacNhanXoaDauSach(ConfirmContextXoaDauSach* ctx) {
    if (!ctx || !ctx->danhSachDauSach || !ctx->trangThaiDauSach) return;
    ctx->trangThaiDauSach->showDMSModal = false;
    ctx->trangThaiDauSach->selectedIdx = -1;
    ctx->trangThaiDauSach->editingISBN[0] = '\0';
    ctx->trangThaiDauSach->dirty = true;
    char thongBaoLoi[MAX_THONGBAOLOI] = "";
    if (xoaDauSach(*ctx->danhSachDauSach, ctx->isbn, thongBaoLoi, sizeof(thongBaoLoi))) {
        showPopup(POPUP_SUCCESS, "Thành Công", "Đã xóa vĩnh viễn đầu sách và toàn bộ danh mục sách liên kết!");
    } else {
        showPopup(POPUP_ERROR, "Lỗi",
                  thongBaoLoi[0] != '\0' ? thongBaoLoi : "Không thể xóa đầu sách này!");
    }
}

static void thucHienXacNhanThanhLy(ConfirmContextThanhLySach* ctx) {
    if (!ctx || !ctx->danhSachDauSach || !ctx->trangThaiDauSach) return;
    ctx->trangThaiDauSach->dirty = true;
    char thongBaoLoi[MAX_THONGBAOLOI] = "";
    if (thanhLySachTheoMa(*ctx->danhSachDauSach, ctx->maSach, thongBaoLoi, sizeof(thongBaoLoi))) {
        showPopup(POPUP_SUCCESS, "Thành Công", "Cuốn sách đã chuyển vĩnh viễn sang trạng thái ĐÃ THANH LÝ!");
    } else {
        showPopup(POPUP_ERROR, "Lỗi", thongBaoLoi[0] != '\0' ? thongBaoLoi : "Không thể thanh lý cuốn sách này!");
    }
}

static void xoaBoLocDauSach(StateDauSach& stateDauSach, bool coThongBaoToast = true) {
    bool coLoc = (stateDauSach.filterISBN[0] != '\0' || stateDauSach.filterTenSach[0] != '\0' ||
                  stateDauSach.filterTheLoai[0] != '\0' || stateDauSach.filterTacGia[0] != '\0' ||
                  stateDauSach.filterNamXB[0] != '\0' || stateDauSach.filterSoTrang[0] != '\0' ||
                  stateDauSach.filterTinhTrang != 0);
    stateDauSach.filterISBN[0] = '\0';
    stateDauSach.filterTenSach[0] = '\0';
    stateDauSach.filterTheLoai[0] = '\0';
    stateDauSach.filterTacGia[0] = '\0';
    stateDauSach.filterNamXB[0] = '\0';
    stateDauSach.filterSoTrang[0] = '\0';
    stateDauSach.filterTinhTrang = 0;
    stateDauSach.currentPage = 0;
    if (coThongBaoToast && coLoc) {
        ShowToast("Đã xóa bộ lọc, hiển thị toàn bộ đầu sách", POPUP_INFO, 1.8f);
    }
}

static void batDauSuaDauSach(DauSach* danhSachHienThi[], int countHienThi, StateDauSach& stateDauSach, int idx) {
    if (idx >= 0 && idx < countHienThi) {
        DauSach* dauSachDuocChon = danhSachHienThi[idx];
        stateDauSach.editingField = -1;
        saoChepChuoi(stateDauSach.editingISBN, dauSachDuocChon->ISBN, MAX_ISBN);
        saoChepChuoi(stateDauSach.editTenSach, dauSachDuocChon->tenSach, MAX_TENSACH);
        saoChepChuoi(stateDauSach.editTheLoai, dauSachDuocChon->theLoai, MAX_THELOAI);
        saoChepChuoi(stateDauSach.editTacGia, dauSachDuocChon->tacGia, MAX_TACGIA);
        snprintf(stateDauSach.editNamXB, sizeof(stateDauSach.editNamXB), "%d", dauSachDuocChon->namXuatBan);
        snprintf(stateDauSach.editSoTrang, sizeof(stateDauSach.editSoTrang), "%d", dauSachDuocChon->soTrang);
        stateDauSach.isAdding = false;
        stateDauSach.activeInputId = 501;
    }
}

static void thucHienXoaDauSach(TreeDocGia& rootDocGia, DanhSachDauSach& dsDauSach, DauSach* danhSachHienThi[], int countHienThi, StateDauSach& stateDauSach, int idx) {
    if (idx < 0 || idx >= countHienThi) {
        showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng click chọn 1 đầu sách trong bảng để xóa (hoặc bấm phím Delete)!");
        return;
    }
    DauSach* dauSachCanXoa = danhSachHienThi[idx];
    if (dauSachCanXoa == nullptr) return;

    char thongBaoLoi[MAX_THONGBAOLOI] = "";
    if (!coTheXoaDauSach(dsDauSach, dauSachCanXoa->ISBN, thongBaoLoi, sizeof(thongBaoLoi))) {
        showPopup(POPUP_ERROR, "Lỗi", thongBaoLoi[0] != '\0' ? thongBaoLoi : "Không thể xóa đầu sách này!");
        return;
    }

    if (kiemTraDauSachCoTrongLichSu(rootDocGia, dauSachCanXoa->ISBN)) {
        showPopup(POPUP_ERROR, "Lỗi",
                  "Không thể xóa đầu sách này!\n"
                  "Nguyên nhân: Các cuốn sách thuộc đầu sách này đã từng phát sinh lịch sử mượn trả trong hệ thống.\n"
                  "Quy định: Để bảo toàn lịch sử giao dịch độc giả, không được xóa đầu sách đã có lịch sử.");
        return;
    }

    int tongSoBanSao = demSoLuongBanSao(dauSachCanXoa);

    char msg[512];
    snprintf(msg, sizeof(msg),
             "Bạn có chắc chắn muốn xóa Đầu Sách này khỏi thư viện?\n"
             "• ISBN: %s\n"
             "• Tên sách: %s\n"
             "• Tác giả: %s   |   Thể loại: %s\n"
             "• Tổng số bản sao trong kho: %d cuốn",
             dauSachCanXoa->ISBN, dauSachCanXoa->tenSach, dauSachCanXoa->tacGia, dauSachCanXoa->theLoai, tongSoBanSao);

    showConfirmXoaDauSach(&dsDauSach, &stateDauSach, dauSachCanXoa->ISBN, "Cảnh Báo", msg, "Xác Nhận", "Hủy Bỏ");
}

static void luuSuaDauSach(DanhSachDauSach& dsDauSach, StateDauSach& stateDauSach) {
    xoaKhoangTrangThua(stateDauSach.editTenSach);
    loaiBoKyTuPhanTach(stateDauSach.editTenSach);

    xoaKhoangTrangThua(stateDauSach.editTheLoai);
    loaiBoKyTuPhanTach(stateDauSach.editTheLoai);

    xoaKhoangTrangThua(stateDauSach.editTacGia);
    loaiBoKyTuPhanTach(stateDauSach.editTacGia);

    if (stateDauSach.editTenSach[0] == '\0') {
        stateDauSach.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi", "Tên sách không được để trống hoặc chỉ chứa khoảng trắng!");
        return;
    }
    if (stateDauSach.editTheLoai[0] == '\0') {
        stateDauSach.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi", "Thể loại sách không được để trống!");
        return;
    }
    if (stateDauSach.editTacGia[0] == '\0') {
        stateDauSach.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi", "Tên tác giả không được để trống!");
        return;
    }
    if (!laTenTacGiaHopLe(stateDauSach.editTacGia)) {
        stateDauSach.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi", "Tên tác giả không hợp lệ!\nTác giả chỉ được chứa chữ cái và dấu chấm/gạch nối, không được chứa chữ số.");
        return;
    }

    int namHT = layNamHienTai();
    char trimmedNam[32];
    saoChepChuoi(trimmedNam, stateDauSach.editNamXB, sizeof(trimmedNam));
    xoaKhoangTrangDauCuoi(trimmedNam);
    bool laSo = (trimmedNam[0] != '\0');
    for (int i = 0; trimmedNam[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)trimmedNam[i])) { laSo = false; break; }
    }
    if (laSo && std::atoi(trimmedNam) > namHT) {
        char tmp[16];
        snprintf(tmp, sizeof(tmp), "%d", namHT);
        saoChepChuoi(stateDauSach.editNamXB, tmp, sizeof(stateDauSach.editNamXB));
        char warnMsg[MAX_THONGBAOLOI];
        snprintf(warnMsg, sizeof(warnMsg),
                 "Năm xuất bản không được lớn hơn năm hiện tại (%d)!\nHệ thống đã tự động điều chỉnh về năm %d.",
                 namHT, namHT);
        stateDauSach.activeInputId = -1;
        showPopup(POPUP_WARNING, "Cảnh Báo", warnMsg);
        return;
    }

    int namXuatBan = 0;
    if (!laNamXBHopLe(stateDauSach.editNamXB, namXuatBan)) {
        stateDauSach.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi",
                  "Năm xuất bản không hợp lệ!\nNăm XB phải là số nguyên dương từ năm 1000 đến năm hiện tại.");
        return;
    }

    int trang = 0;
    if (!laSoTrangHopLe(stateDauSach.editSoTrang, trang)) {
        stateDauSach.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi",
                  "Số trang không hợp lệ!\nSố trang phải là số nguyên dương lớn hơn 0 (không chứa chữ).");
        return;
    }

    char thongBaoLoi[MAX_THONGBAOLOI] = "";
    if (hieuChinhDauSach(dsDauSach, stateDauSach.editingISBN, stateDauSach.editTenSach, trang, stateDauSach.editTacGia, namXuatBan, stateDauSach.editTheLoai, thongBaoLoi, sizeof(thongBaoLoi))) {
        showPopup(POPUP_SUCCESS, "Thành Công", "Đã lưu thay đổi thông tin đầu sách!");
        stateDauSach.dirty = true;
        stateDauSach.editingISBN[0] = '\0';
        stateDauSach.editingField = -1;
        stateDauSach.activeInputId = -1;
    } else {
        stateDauSach.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi", thongBaoLoi[0] != '\0' ? thongBaoLoi : "Không thể lưu thông tin! Vui lòng kiểm tra lại thông tin nhập.");
    }
}

static void luuThemDauSach(DanhSachDauSach& dsDauSach, StateDauSach& stateDauSach) {
    xoaKhoangTrangDauCuoi(stateDauSach.addISBN);
    chuanHoaMa(stateDauSach.addISBN);
    loaiBoKyTuPhanTach(stateDauSach.addISBN);

    xoaKhoangTrangThua(stateDauSach.addTenSach);
    loaiBoKyTuPhanTach(stateDauSach.addTenSach);

    xoaKhoangTrangThua(stateDauSach.addTheLoai);
    loaiBoKyTuPhanTach(stateDauSach.addTheLoai);

    xoaKhoangTrangThua(stateDauSach.addTacGia);
    loaiBoKyTuPhanTach(stateDauSach.addTacGia);

    xoaKhoangTrangThua(stateDauSach.addViTri);
    loaiBoKyTuPhanTach(stateDauSach.addViTri);
    if (stateDauSach.addViTri[0] == '\0') saoChepChuoi(stateDauSach.addViTri, "A-01", sizeof(stateDauSach.addViTri));

    if (stateDauSach.addISBN[0] == '\0') {
        stateDauSach.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi", "Mã ISBN không được để trống!");
        return;
    }
    if (!laISBNHopLe(stateDauSach.addISBN)) {
        stateDauSach.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi", "Mã ISBN không hợp lệ!\nISBN chỉ được chứa chữ cái, số và dấu gạch nối (ví dụ: 978-604-01-01).");
        return;
    }
    if (stateDauSach.addTenSach[0] == '\0') {
        stateDauSach.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi", "Tên sách không được để trống hoặc chỉ chứa khoảng trắng!");
        return;
    }
    if (stateDauSach.addTheLoai[0] == '\0') {
        stateDauSach.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi", "Thể loại sách không được để trống!");
        return;
    }
    if (stateDauSach.addTacGia[0] == '\0') {
        stateDauSach.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi", "Tên tác giả không được để trống!");
        return;
    }
    if (!laTenTacGiaHopLe(stateDauSach.addTacGia)) {
        stateDauSach.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi", "Tên tác giả không hợp lệ!\nTác giả chỉ được chứa chữ cái và dấu chấm/gạch nối, không được chứa chữ số.");
        return;
    }

    int namHT = layNamHienTai();
    char trimmedNam[32];
    saoChepChuoi(trimmedNam, stateDauSach.addNamXB, sizeof(trimmedNam));
    xoaKhoangTrangDauCuoi(trimmedNam);
    bool laSo = (trimmedNam[0] != '\0');
    for (int i = 0; trimmedNam[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)trimmedNam[i])) { laSo = false; break; }
    }
    if (laSo && std::atoi(trimmedNam) > namHT) {
        char tmp[16];
        snprintf(tmp, sizeof(tmp), "%d", namHT);
        saoChepChuoi(stateDauSach.addNamXB, tmp, sizeof(stateDauSach.addNamXB));
        char warnMsg[MAX_THONGBAOLOI];
        snprintf(warnMsg, sizeof(warnMsg),
                 "Năm xuất bản không được lớn hơn năm hiện tại (%d)!\nHệ thống đã tự động điều chỉnh về năm %d.",
                 namHT, namHT);
        stateDauSach.activeInputId = -1;
        showPopup(POPUP_WARNING, "Cảnh Báo", warnMsg);
        return;
    }

    int namXuatBan = 0;
    if (!laNamXBHopLe(stateDauSach.addNamXB, namXuatBan)) {
        stateDauSach.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi",
                  "Năm xuất bản không hợp lệ!\nNăm XB phải là số nguyên dương từ năm 1000 đến năm hiện tại.");
        return;
    }

    int trang = 0;
    if (!laSoTrangHopLe(stateDauSach.addSoTrang, trang)) {
        stateDauSach.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi",
                  "Số trang không hợp lệ!\nSố trang phải là số nguyên dương lớn hơn 0 (không chứa chữ).");
        return;
    }

    int soLuongSach = 0;
    if (stateDauSach.addSoLuong[0] != '\0' && !laSoLuongKhoiTaoHopLe(stateDauSach.addSoLuong, soLuongSach)) {
        stateDauSach.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi",
                  "Số lượng sách khởi tạo không hợp lệ!\nSố lượng phải là chữ số từ 0 đến 100.");
        return;
    }

    char thongBaoLoi[MAX_THONGBAOLOI] = "";
    if (themDauSach(dsDauSach, stateDauSach.addISBN, stateDauSach.addTenSach, trang, stateDauSach.editTacGia, namXuatBan, stateDauSach.addTheLoai, soLuongSach, stateDauSach.addViTri, thongBaoLoi, sizeof(thongBaoLoi))) {
        char msg[MAX_THONGBAOLOI];
        if (soLuongSach > 0) {
            snprintf(msg, sizeof(msg), "Đã thêm đầu sách mới thành công kèm %d bản in trong kho!", soLuongSach);
        } else {
            snprintf(msg, sizeof(msg), "Đã thêm đầu sách mới thành công (hiện có 0 cuốn)!\nNhấp đúp vào dòng đầu sách để mở Danh Mục Sách và thêm bản in.");
        }
        showPopup(POPUP_SUCCESS, "Thành Công", msg);
        stateDauSach.dirty = true;
        stateDauSach.isAdding = false;
        stateDauSach.activeInputId = -1;
        stateDauSach.addISBN[0] = '\0';
        stateDauSach.addTenSach[0] = '\0';
        stateDauSach.addTheLoai[0] = '\0';
        stateDauSach.addTacGia[0] = '\0';
        stateDauSach.addNamXB[0] = '\0';
        stateDauSach.addSoTrang[0] = '\0';
    } else {
        stateDauSach.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi",
                  thongBaoLoi[0] != '\0' ? thongBaoLoi : "Không thể thêm đầu sách!\nVui lòng kiểm tra lại thông tin nhập.");
    }
}

static void yeuCauThanhLySach(DanhSachDauSach& dsDauSach, StateDauSach& stateDauSach, const DauSach* dauSachDangChon, const char* maSach, const char* viTri) {
    char msg[512];
    snprintf(msg, sizeof(msg),
             "Bạn có chắc chắn muốn THANH LÝ cuốn sách sau?\n"
             "• Mã sách: %s\n"
             "• Đầu sách: %s\n"
             "• Vị trí: %s",
             maSach, dauSachDangChon->tenSach, viTri);

    showConfirmThanhLySach(&dsDauSach, &stateDauSach, maSach, "Cảnh Báo", msg, "Xác Nhận", "Hủy Bỏ");
}

inline void renderTabDauSach(TreeDocGia& rootDocGia, DanhSachDauSach& dsDauSach, StateDauSach& stateDauSach, Rectangle panelRect, int screenW, int screenH) {
    GuiPanel(panelRect, "QUẢN LÝ ĐẦU SÁCH VÀ DANH MỤC SÁCH");

    static DauSach* cachedDanhSachGoc[MAX_DAUSACH];
    static int cachedCountGoc = 0;
    if (stateDauSach.dirty || stateDauSach.lastViewMode != stateDauSach.viewMode) {
        if (stateDauSach.viewMode == 1) {
            sapXepTheoTheLoai(dsDauSach, cachedDanhSachGoc);
            cachedCountGoc = laySoLuongDauSach(dsDauSach);
        } else {
            cachedCountGoc = layDanhSachDauSach(dsDauSach, cachedDanhSachGoc);
        }
        stateDauSach.dirty = false;
        stateDauSach.lastViewMode = stateDauSach.viewMode;
    }
    int countGoc = cachedCountGoc;

    // Chuan bi tieu chi loc da truong
    BoLocDauSach boLoc;
    saoChepChuoi(boLoc.filterISBN, stateDauSach.filterISBN, sizeof(boLoc.filterISBN));
    saoChepChuoi(boLoc.filterTenSach, stateDauSach.filterTenSach, sizeof(boLoc.filterTenSach));
    saoChepChuoi(boLoc.filterTheLoai, stateDauSach.filterTheLoai, sizeof(boLoc.filterTheLoai));
    saoChepChuoi(boLoc.filterTacGia, stateDauSach.filterTacGia, sizeof(boLoc.filterTacGia));
    saoChepChuoi(boLoc.filterNamXB, stateDauSach.filterNamXB, sizeof(boLoc.filterNamXB));
    saoChepChuoi(boLoc.filterSoTrang, stateDauSach.filterSoTrang, sizeof(boLoc.filterSoTrang));
    boLoc.filterTinhTrang = stateDauSach.filterTinhTrang;

    bool coLocDauSach = boLocDangKichHoat(boLoc);

    DauSach* danhSachHienThi[MAX_DAUSACH];
    int countHienThi = locDanhSachDauSach(cachedDanhSachGoc, cachedCountGoc, boLoc, danhSachHienThi, MAX_DAUSACH);

    // Thanh cong cu
    float yThanhCongCu = panelRect.y + 51.0f;

    // Che do xem
    DrawTextEx(fontInDam, "Thứ tự:", { panelRect.x + 20.0f, yThanhCongCu + 7.0f }, 14.5f, 1.0f, C_TEXT);
    const char* const viewOptions[] = { "Tên sách tăng dần", "Theo từng thể loại" };
    Rectangle viewDropRect = { panelRect.x + 85.0f, yThanhCongCu, 180.0f, 32.0f };
    int prevView = stateDauSach.viewMode;
    GuiDropdown(viewDropRect, viewOptions, 2, stateDauSach.viewMode, stateDauSach.viewDropdownOpen);
    if (stateDauSach.viewMode != prevView) stateDauSach.currentPage = 0;

    if (coLocDauSach) {
        if (GuiButton({ panelRect.x + 275.0f, yThanhCongCu, 82.0f, 32.0f }, "Xóa Lọc", C_PANEL_ALT, C_WARNING, 13.0f, true, 0.35f)) {
            xoaBoLocDauSach(stateDauSach);
        }
    }

    // Cac nut thao tac
    bool manHinhHep = (panelRect.width < 930.0f);
    float doRongNutThem = manHinhHep ? 100.0f : 125.0f;
    float doRongNutSua = manHinhHep ? 62.0f : 85.0f;
    float doRongNutXoa = manHinhHep ? 62.0f : 85.0f;
    float doRongNutDms = manHinhHep ? 116.0f : 150.0f;
    float khoangCachNut = 6.0f;
    float doRongNhomNut = doRongNutThem + khoangCachNut + doRongNutSua + khoangCachNut + doRongNutXoa + khoangCachNut + doRongNutDms;
    float xNhomNut = panelRect.x + panelRect.width - 20.0f - doRongNhomNut;

    const char* txtThem = manHinhHep ? "+ Thêm" : "+ Thêm Sách";
    const char* txtSua = manHinhHep ? "Sửa" : "Sửa (F2)";
    const char* txtXoa = manHinhHep ? "Xóa" : "Xóa (Del)";
    const char* txtDms = manHinhHep ? "Danh Mục (F3)" : "Xem Danh Mục Sách";

    if (GuiButton({ xNhomNut, yThanhCongCu, doRongNutThem, 32.0f }, txtThem, C_PRIMARY, C_TEXT, 13.0f, true, 0.35f)) {
        if (laySoLuongDauSach(dsDauSach) >= MAX_DAUSACH) {
            showPopup(POPUP_ERROR, "Lỗi", "Hệ thống đã đạt giới hạn tối đa đầu sách (10.000 đầu sách)!\nKhông thể thêm mới sách.");
        } else {
            stateDauSach.isAdding = true;
            stateDauSach.editingISBN[0] = '\0';
            stateDauSach.addISBN[0] = '\0';
            stateDauSach.addTenSach[0] = '\0';
            stateDauSach.addTacGia[0] = '\0';
            stateDauSach.addTheLoai[0] = '\0';
            stateDauSach.addSoTrang[0] = '\0';
            stateDauSach.addNamXB[0] = '\0';
            saoChepChuoi(stateDauSach.addSoLuong, "0", sizeof(stateDauSach.addSoLuong));
            saoChepChuoi(stateDauSach.addViTri, "A-01", sizeof(stateDauSach.addViTri));
            stateDauSach.activeInputId = 301;
        }
    }

    if (GuiButton({ xNhomNut + doRongNutThem + khoangCachNut, yThanhCongCu, doRongNutSua, 32.0f }, txtSua, C_WARNING, C_TEXT, 13.0f, true, 0.35f)) {
        if (stateDauSach.selectedIdx < 0 || stateDauSach.selectedIdx >= countHienThi) {
            showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng click chọn 1 đầu sách trong bảng để sửa (hoặc bấm F2)!");
        } else {
            batDauSuaDauSach(danhSachHienThi, countHienThi, stateDauSach, stateDauSach.selectedIdx);
        }
    }

    if (GuiButton({ xNhomNut + doRongNutThem + khoangCachNut + doRongNutSua + khoangCachNut, yThanhCongCu, doRongNutXoa, 32.0f }, txtXoa, C_DANGER, C_TEXT, 13.0f, true, 0.35f)) {
        thucHienXoaDauSach(rootDocGia, dsDauSach, danhSachHienThi, countHienThi, stateDauSach, stateDauSach.selectedIdx);
    }

    if (GuiButton({ xNhomNut + doRongNutThem + khoangCachNut + doRongNutSua + khoangCachNut + doRongNutXoa + khoangCachNut, yThanhCongCu, doRongNutDms, 32.0f }, txtDms, C_PANEL_ALT, C_WARNING, 12.5f, true, 0.35f)) {
        if (stateDauSach.selectedIdx < 0 || stateDauSach.selectedIdx >= countHienThi) {
            showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng click chọn 1 đầu sách trong bảng để xem chi tiết danh mục sách!");
        } else {
            stateDauSach.showDMSModal = true;
            stateDauSach.dmsModalOpenedThisFrame = true;
            stateDauSach.dmsWaitingMouseRelease = true;
            stateDauSach.dmsModalCooldown = 0.20f;
            stateDauSach.dmsModalAnim = 0.0f;
            khoaNhapLieuModal = true;
            ConsumeMouseClick(MOUSE_BUTTON_LEFT);
        }
    }

    // Tinh toan do rong cac cot trong bang dau sach
    float chieuRongBang = panelRect.width - 40.0f;
    float doRongCot_STT = 40.0f;
    float doRongCot_ISBN = 115.0f;
    float doRongCot_NamXB = 56.0f;
    float doRongCot_SoTrang = 58.0f;
    float doRongCot_ConTong = 96.0f;
    float tongDoRongCotCoDinh = doRongCot_STT + doRongCot_ISBN + doRongCot_NamXB + doRongCot_SoTrang + doRongCot_ConTong;
    float doRongCotCoGian = timMax(240.0f, chieuRongBang - tongDoRongCotCoDinh);
    float doRongCot_TenSach = doRongCotCoGian * 0.48f;
    float doRongCot_TheLoai = doRongCotCoGian * 0.26f;
    float doRongCot_TacGia = doRongCotCoGian - doRongCot_TenSach - doRongCot_TheLoai;

    float xCot_STT = panelRect.x + 20.0f;
    float xCot_ISBN = xCot_STT + doRongCot_STT;
    float xCot_TenSach = xCot_ISBN + doRongCot_ISBN;
    float xCot_TheLoai = xCot_TenSach + doRongCot_TenSach;
    float xCot_TacGia = xCot_TheLoai + doRongCot_TheLoai;
    float xCot_NamXB = xCot_TacGia + doRongCot_TacGia;
    float xCot_SoTrang = xCot_NamXB + doRongCot_NamXB;
    float xCot_ConTong = xCot_SoTrang + doRongCot_SoTrang;

    // Bang hien thi day du
    int yBangDauSach = (int)panelRect.y + 100;
    DrawRectangleRounded({ panelRect.x + 20.0f, (float)yBangDauSach, chieuRongBang, 32.0f }, 0.25f, 6, C_SIDEBAR);
    DrawTextEx(fontInDam, "STT", { xCot_STT + 6.0f, (float)yBangDauSach + 7 }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(fontInDam, "ISBN", { xCot_ISBN + 6.0f, (float)yBangDauSach + 7 }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(fontInDam, "Tên Sách", { xCot_TenSach + 6.0f, (float)yBangDauSach + 7 }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(fontInDam, "Thể Loại", { xCot_TheLoai + 6.0f, (float)yBangDauSach + 7 }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(fontInDam, "Tác Giả", { xCot_TacGia + 6.0f, (float)yBangDauSach + 7 }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(fontInDam, "Năm XB", { xCot_NamXB + 6.0f, (float)yBangDauSach + 7 }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(fontInDam, "Số Trang", { xCot_SoTrang + 6.0f, (float)yBangDauSach + 7 }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(fontInDam, "Còn/Tổng", { xCot_ConTong + 6.0f, (float)yBangDauSach + 7 }, 13.5f, 1.0f, C_TEXT);

    // ------------------------------------------------------------------------
    // THANH TIM KIEM & LOC DA TRUONG (NGAY DUOI THANH TIEU DE BANG)
    // ------------------------------------------------------------------------
    float yThanhBoLoc = (float)yBangDauSach + 34.0f;
    DrawRectangleRounded({ panelRect.x + 20.0f, yThanhBoLoc, chieuRongBang, 32.0f }, 0.25f, 6, C_PANEL_ALT);
    DrawRectangleRoundedLinesEx({ panelRect.x + 20.0f, yThanhBoLoc, chieuRongBang, 32.0f }, 0.25f, 6, 1.0f, C_PANEL_BORDER);

    if (coLocDauSach) {
        if (GuiButton({ xCot_STT + 3.0f, yThanhBoLoc + 3, doRongCot_STT - 6.0f, 26.0f }, "X", C_DANGER, C_TEXT, 13.0f, true, 0.35f)) {
            xoaBoLocDauSach(stateDauSach);
        }
    } else {
        DrawTextEx(fontInDam, "Lọc:", { xCot_STT + 6.0f, yThanhBoLoc + 8 }, 13.0f, 1.0f, C_PRIMARY);
    }

    // Loc ISBN
    GuiTextInput({ xCot_ISBN, yThanhBoLoc + 3, doRongCot_ISBN - 6.0f, 26 }, stateDauSach.filterISBN, MAX_ISBN, 401, stateDauSach.activeInputId, "");

    // Loc Ten sach
    GuiTextInput({ xCot_TenSach, yThanhBoLoc + 3, doRongCot_TenSach - 6.0f, 26 }, stateDauSach.filterTenSach, MAX_TENSACH, 402, stateDauSach.activeInputId, "");

    // Loc The loai
    GuiTextInput({ xCot_TheLoai, yThanhBoLoc + 3, doRongCot_TheLoai - 6.0f, 26 }, stateDauSach.filterTheLoai, MAX_THELOAI, 403, stateDauSach.activeInputId, "");

    // Loc Tac gia
    GuiTextInput({ xCot_TacGia, yThanhBoLoc + 3, doRongCot_TacGia - 6.0f, 26 }, stateDauSach.filterTacGia, MAX_TACGIA, 404, stateDauSach.activeInputId, "");

    // Loc Nam XB
    GuiTextInput({ xCot_NamXB, yThanhBoLoc + 3, doRongCot_NamXB - 4.0f, 26 }, stateDauSach.filterNamXB, (int)sizeof(stateDauSach.filterNamXB), 405, stateDauSach.activeInputId, "", true);

    // Loc So Trang
    GuiTextInput({ xCot_SoTrang, yThanhBoLoc + 3, doRongCot_SoTrang - 4.0f, 26 }, stateDauSach.filterSoTrang, (int)sizeof(stateDauSach.filterSoTrang), 406, stateDauSach.activeInputId, "", true);

    // Loc Tinh trang sach (Con / Het)
    const char* const filterTinhTrangOpts[] = { "Tất cả", "Còn sách", "Hết sách" };
    Rectangle vungChonLocTinhTrang = { xCot_ConTong, yThanhBoLoc + 3, doRongCot_ConTong, 26.0f };
    bool trangThaiMenuTinhTrangCu = stateDauSach.filterTinhTrangOpen;
    GuiDropdown(vungChonLocTinhTrang, filterTinhTrangOpts, 3, stateDauSach.filterTinhTrang, stateDauSach.filterTinhTrangOpen);
    if (stateDauSach.filterTinhTrangOpen && !trangThaiMenuTinhTrangCu) {
        stateDauSach.viewDropdownOpen = false;
    }

    int yHangBatDau = (int)yThanhBoLoc + 44;

    // Hang nhap lieu khi them moi
    if (stateDauSach.isAdding) {
        Rectangle vungHangThemMoi = { panelRect.x + 20, (float)yHangBatDau, chieuRongBang, 36.0f };
        DrawRectangleRounded(vungHangThemMoi, 0.25f, 6, C_PANEL_ALT);
        DrawRectangleRoundedLinesEx(vungHangThemMoi, 0.25f, 6, 1.0f, C_PRIMARY);

        DrawTextEx(fontInDam, "+", { xCot_STT + 12.0f, (float)yHangBatDau + 8 }, 16, 1.0f, C_PRIMARY);

        GuiTextInput({ xCot_ISBN, (float)yHangBatDau + 4, doRongCot_ISBN - 6.0f, 28 }, stateDauSach.addISBN, MAX_ISBN, 301, stateDauSach.activeInputId, "ISBN...");
        GuiTextInput({ xCot_TenSach, (float)yHangBatDau + 4, doRongCot_TenSach - 6.0f, 28 }, stateDauSach.addTenSach, MAX_TENSACH, 302, stateDauSach.activeInputId, "Tên sách...");
        GuiTextInput({ xCot_TheLoai, (float)yHangBatDau + 4, doRongCot_TheLoai - 6.0f, 28 }, stateDauSach.addTheLoai, MAX_THELOAI, 303, stateDauSach.activeInputId, "Thể loại...");
        GuiTextInput({ xCot_TacGia, (float)yHangBatDau + 4, doRongCot_TacGia - 6.0f, 28 }, stateDauSach.addTacGia, MAX_TACGIA, 304, stateDauSach.activeInputId, "Tác giả...");
        GuiTextInput({ xCot_NamXB, (float)yHangBatDau + 4, doRongCot_NamXB - 4.0f, 28 }, stateDauSach.addNamXB, (int)sizeof(stateDauSach.addNamXB), 305, stateDauSach.activeInputId, "Năm", true);
        GuiTextInput({ xCot_SoTrang, (float)yHangBatDau + 4, doRongCot_SoTrang - 4.0f, 28 }, stateDauSach.addSoTrang, (int)sizeof(stateDauSach.addSoTrang), 306, stateDauSach.activeInputId, "Trang", true);

        float doRongNutLuuHuy = (doRongCot_ConTong - 6.0f) / 2.0f;
        if (GuiButton({ xCot_ConTong, (float)yHangBatDau + 4, doRongNutLuuHuy, 28 }, "Lưu", C_SUCCESS, C_TEXT, 12, true, 0.35f)) {
            luuThemDauSach(dsDauSach, stateDauSach);
        }
        if ((stateDauSach.activeInputId >= 301 && stateDauSach.activeInputId <= 306) && IsEnterPressed()) {
            luuThemDauSach(dsDauSach, stateDauSach);
        }
        if (GuiButton({ xCot_ConTong + doRongNutLuuHuy + 6.0f, (float)yHangBatDau + 4, doRongNutLuuHuy, 28 }, "Hủy", C_PANEL_BORDER, C_TEXT, 12, false, 0.35f)) {
            stateDauSach.isAdding = false;
        }

        yHangBatDau += 40;
    }

    int tongSoTrang = (countHienThi == 0) ? 1 : ((countHienThi + stateDauSach.pageSize - 1) / stateDauSach.pageSize);
    if (stateDauSach.currentPage >= tongSoTrang) stateDauSach.currentPage = tongSoTrang - 1;
    if (stateDauSach.currentPage < 0) stateDauSach.currentPage = 0;

    int chiSoBatDau = stateDauSach.currentPage * stateDauSach.pageSize;
    int soHangToiDaTrenTrang = stateDauSach.isAdding ? (stateDauSach.pageSize - 1) : stateDauSach.pageSize;
    int chiSoKetThuc = timMin(chiSoBatDau + soHangToiDaTrenTrang, countHienThi);

    // ========================================================================
    // DIEU HUONG BAN PHIM VA PHIM TAT CHO TAB DAU SACH
    // ========================================================================
    if (!IsUIInputBlocked() && !stateDauSach.isAdding && !stateDauSach.showDMSModal) {
        bool ctrl = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);

        if (stateDauSach.editingISBN[0] != '\0') {
            if (IsEnterPressed()) {
                luuSuaDauSach(dsDauSach, stateDauSach);
            } else if (IsKeyPressed(KEY_ESCAPE)) {
                stateDauSach.editingISBN[0] = '\0';
                stateDauSach.activeInputId = -1;
            }
        } else if (stateDauSach.activeInputId == -1) {
            // Khi khong co o input nao dang focus:
            // Phim mui ten Len / Xuong: Chon dong dau sach trong bang
            if (countHienThi > 0) {
                if (IsKeyPressed(KEY_DOWN) || IsKeyPressedRepeat(KEY_DOWN)) {
                    if (stateDauSach.selectedIdx < 0) stateDauSach.selectedIdx = chiSoBatDau;
                    else if (stateDauSach.selectedIdx < countHienThi - 1) stateDauSach.selectedIdx++;
                    stateDauSach.currentPage = stateDauSach.selectedIdx / stateDauSach.pageSize;
                }
                if (IsKeyPressed(KEY_UP) || IsKeyPressedRepeat(KEY_UP)) {
                    if (stateDauSach.selectedIdx < 0) stateDauSach.selectedIdx = chiSoKetThuc - 1;
                    else if (stateDauSach.selectedIdx > 0) stateDauSach.selectedIdx--;
                    stateDauSach.currentPage = stateDauSach.selectedIdx / stateDauSach.pageSize;
                }
                if (IsKeyPressed(KEY_HOME)) {
                    stateDauSach.selectedIdx = chiSoBatDau;
                }
                if (IsKeyPressed(KEY_END)) {
                    stateDauSach.selectedIdx = chiSoKetThuc - 1;
                }
                // Left / Right hoac PageUp / PageDown chuyen trang
                if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_PAGE_UP)) {
                    if (stateDauSach.currentPage > 0) {
                        stateDauSach.currentPage--;
                        stateDauSach.selectedIdx = stateDauSach.currentPage * stateDauSach.pageSize;
                    }
                }
                if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_PAGE_DOWN)) {
                    if (stateDauSach.currentPage < tongSoTrang - 1) {
                        stateDauSach.currentPage++;
                        stateDauSach.selectedIdx = stateDauSach.currentPage * stateDauSach.pageSize;
                    }
                }
            }

            // Enter hoac Space: Mo chi tiet Danh Muc Sach
            if (IsEnterPressed() || IsKeyPressed(KEY_SPACE)) {
                if (stateDauSach.selectedIdx >= 0 && stateDauSach.selectedIdx < countHienThi) {
                    stateDauSach.showDMSModal = true;
                    stateDauSach.dmsModalOpenedThisFrame = true;
                    stateDauSach.dmsWaitingMouseRelease = false;
                    stateDauSach.dmsModalCooldown = 0.15f;
                    stateDauSach.dmsModalAnim = 0.0f;
                    khoaNhapLieuModal = true;
                    stateDauSach.selectedDmsIdx = -1;
                    ConsumeMouseClick(MOUSE_BUTTON_LEFT);
                } else {
                    showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng chọn 1 đầu sách trong bảng rồi bấm Enter để xem danh mục sách!");
                }
            }

            // F2 hoac Ctrl + E: Sua dau sach
            if (IsKeyPressed(KEY_F2) || (ctrl && IsKeyPressed(KEY_E))) {
                if (stateDauSach.selectedIdx >= 0 && stateDauSach.selectedIdx < countHienThi) {
                    batDauSuaDauSach(danhSachHienThi, countHienThi, stateDauSach, stateDauSach.selectedIdx);
                } else {
                    showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng chọn 1 đầu sách trong bảng rồi bấm F2 để sửa!");
                }
            }

            // Delete hoac Ctrl + D: Xoa dau sach
            if (IsKeyPressed(KEY_DELETE) || (ctrl && IsKeyPressed(KEY_D))) {
                if (stateDauSach.selectedIdx >= 0 && stateDauSach.selectedIdx < countHienThi) {
                    thucHienXoaDauSach(rootDocGia, dsDauSach, danhSachHienThi, countHienThi, stateDauSach, stateDauSach.selectedIdx);
                } else {
                    showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng chọn 1 đầu sách trong bảng rồi bấm Delete để xóa!");
                }
            }

            // Ctrl + N hoac Insert: Them moi dau sach
            if ((ctrl && IsKeyPressed(KEY_N)) || IsKeyPressed(KEY_INSERT)) {
                if (laySoLuongDauSach(dsDauSach) >= MAX_DAUSACH) {
                    showPopup(POPUP_ERROR, "Lỗi", "Hệ thống đã đạt giới hạn tối đa đầu sách (10.000 đầu sách)!\nKhông thể thêm mới sách.");
                } else {
                    stateDauSach.isAdding = true;
                    stateDauSach.editingISBN[0] = '\0';
                    stateDauSach.addISBN[0] = '\0';
                    stateDauSach.addTenSach[0] = '\0';
                    stateDauSach.addSoTrang[0] = '\0';
                    stateDauSach.addTacGia[0] = '\0';
                    stateDauSach.addNamXB[0] = '\0';
                    stateDauSach.addTheLoai[0] = '\0';
                    stateDauSach.activeInputId = 301;
                }
            }

            // Ctrl + F: Focus nhanh vao bo loc
            if (ctrl && IsKeyPressed(KEY_F)) {
                stateDauSach.activeInputId = 401; // Loc ISBN
            }

            // F5 hoac Ctrl + R: Reset bo loc
            if (IsKeyPressed(KEY_F5) || (ctrl && IsKeyPressed(KEY_R))) {
                xoaBoLocDauSach(stateDauSach);
            }
        }
    }

    for (int i = chiSoBatDau; i < chiSoKetThuc; ++i) {
        int yHang = yHangBatDau + (i - chiSoBatDau) * 34;
        Rectangle vungHang = { panelRect.x + 20, (float)yHang, chieuRongBang, 32.0f };

        bool hangNayDangSua = (strcmp(danhSachHienThi[i]->ISBN, stateDauSach.editingISBN) == 0);
        bool hangNayDangChon = (i == stateDauSach.selectedIdx);

        Vector2 toaDoChuot = GetMousePosition();
        bool chuotTrenHang = !IsUIInputBlocked() && (toaDoChuot.y >= (float)yHang && toaDoChuot.y < (float)yHang + 32.0f && toaDoChuot.x >= panelRect.x + 20 && toaDoChuot.x < panelRect.x + panelRect.width - 20);

        Color bg = hangNayDangSua ? C_SELECTED_BG : (hangNayDangChon ? C_SELECTED_BG : (((i - chiSoBatDau) % 2) ? C_PANEL_ALT : C_PANEL));
        if (chuotTrenHang && !hangNayDangChon && !hangNayDangSua) {
            bg = GetRowHoverBg(bg);
        }

        bool coMenuThaXuongDangMo = stateDauSach.viewDropdownOpen || stateDauSach.filterTinhTrangOpen;
        int oCotDangChon = 0;
        if (toaDoChuot.x < xCot_ISBN) oCotDangChon = 0;
        else if (toaDoChuot.x < xCot_TenSach) oCotDangChon = 0;
        else if (toaDoChuot.x < xCot_TheLoai) oCotDangChon = 1;
        else if (toaDoChuot.x < xCot_TacGia) oCotDangChon = 2;
        else if (toaDoChuot.x < xCot_NamXB) oCotDangChon = 3;
        else if (toaDoChuot.x < xCot_SoTrang) oCotDangChon = 4;
        else if (toaDoChuot.x < xCot_ConTong) oCotDangChon = 5;
        else oCotDangChon = 6;

        if (!IsUIInputBlocked() && chuotTrenHang && IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
            menuNguCanh.open = true;
            menuNguCanh.position = toaDoChuot;
            khoaNhapLieuModal = true;
            stateDauSach.contextMenuKind = 1;
            stateDauSach.contextTargetIdx = i;
            stateDauSach.contextTargetField = oCotDangChon;
            stateDauSach.selectedIdx = i;
        }
        if (!IsUIInputBlocked() && chuotTrenHang && !coMenuThaXuongDangMo && !hangNayDangSua &&
            IsMouseClickAvailable(MOUSE_BUTTON_LEFT)) {
            ConsumeMouseClick(MOUSE_BUTTON_LEFT);
            bool doubleClick = IsDoubleClickTarget(2000000 + i);
            stateDauSach.selectedIdx = i;
            stateDauSach.activeInputId = -1;
            if (doubleClick) {
                int cotCanChinhSua = (oCotDangChon >= 1 && oCotDangChon <= 5) ? oCotDangChon : 1;
                batDauSuaDauSach(danhSachHienThi, countHienThi, stateDauSach, i);
                stateDauSach.editingField = cotCanChinhSua;
                stateDauSach.activeInputId = 500 + cotCanChinhSua;
            }
        }

        DrawRectangleRounded(vungHang, 0.25f, 6, bg);
        if (hangNayDangChon && !hangNayDangSua) {
            DrawRectangleRoundedLinesEx(vungHang, 0.25f, 6, 1.0f, C_SELECTED_BORDER);
        }

        char buf[32];
        snprintf(buf, sizeof(buf), "%d", i + 1);
        DrawTextEx(fontMacDinh, buf, { xCot_STT + 6.0f, (float)yHang + 7 }, 13, 1.0f, C_TEXT);
        DrawTextEx(fontInDam, danhSachHienThi[i]->ISBN, { xCot_ISBN + 6.0f, (float)yHang + 7 }, 13, 1.0f, C_PRIMARY);

        // Che do chinh sua
        if (hangNayDangSua) {
            if (stateDauSach.editingField == -1 || stateDauSach.editingField == 1)
                GuiTextInput({ xCot_TenSach, (float)yHang + 3, doRongCot_TenSach - 6.0f, 26 }, stateDauSach.editTenSach, MAX_TENSACH, 501, stateDauSach.activeInputId, "Tên sách...");
            else {
                char shortTen[MAX_TENSACH];
                catNganChuoiUTF8(danhSachHienThi[i]->tenSach, shortTen, sizeof(shortTen), fontInDam, 13.5f, doRongCot_TenSach - 10.0f);
                DrawTextEx(fontInDam, shortTen, { xCot_TenSach + 6.0f, (float)yHang + 7 }, 13.5f, 1.0f, C_TEXT);
            }
            if (stateDauSach.editingField == -1 || stateDauSach.editingField == 2)
                GuiTextInput({ xCot_TheLoai, (float)yHang + 3, doRongCot_TheLoai - 6.0f, 26 }, stateDauSach.editTheLoai, MAX_THELOAI, 502, stateDauSach.activeInputId, "Thể loại...");
            else {
                char shortTL[64];
                catNganChuoiUTF8(danhSachHienThi[i]->theLoai, shortTL, sizeof(shortTL), fontInDam, 13.5f, doRongCot_TheLoai - 10.0f);
                DrawTextEx(fontInDam, shortTL, { xCot_TheLoai + 6.0f, (float)yHang + 7 }, 13.5f, 1.0f, C_TEXT);
            }
            if (stateDauSach.editingField == -1 || stateDauSach.editingField == 3)
                GuiTextInput({ xCot_TacGia, (float)yHang + 3, doRongCot_TacGia - 6.0f, 26 }, stateDauSach.editTacGia, MAX_TACGIA, 503, stateDauSach.activeInputId, "Tác giả...");
            else {
                char shortTG[64];
                catNganChuoiUTF8(danhSachHienThi[i]->tacGia, shortTG, sizeof(shortTG), fontInDam, 13.5f, doRongCot_TacGia - 10.0f);
                DrawTextEx(fontInDam, shortTG, { xCot_TacGia + 6.0f, (float)yHang + 7 }, 13.5f, 1.0f, C_TEXT);
            }
            if (stateDauSach.editingField == -1 || stateDauSach.editingField == 4)
                GuiTextInput({ xCot_NamXB, (float)yHang + 3, doRongCot_NamXB - 4.0f, 26 }, stateDauSach.editNamXB, (int)sizeof(stateDauSach.editNamXB), 504, stateDauSach.activeInputId, "Năm", true);
            else {
                snprintf(buf, sizeof(buf), "%d", danhSachHienThi[i]->namXuatBan);
                DrawTextEx(fontInDam, buf, { xCot_NamXB + 6.0f, (float)yHang + 7 }, 13.5f, 1.0f, C_TEXT);
            }
            if (stateDauSach.editingField == -1 || stateDauSach.editingField == 5)
                GuiTextInput({ xCot_SoTrang, (float)yHang + 3, doRongCot_SoTrang - 4.0f, 26 }, stateDauSach.editSoTrang, (int)sizeof(stateDauSach.editSoTrang), 505, stateDauSach.activeInputId, "Trang", true);
            else {
                snprintf(buf, sizeof(buf), "%d", danhSachHienThi[i]->soTrang);
                DrawTextEx(fontInDam, buf, { xCot_SoTrang + 6.0f, (float)yHang + 7 }, 13.5f, 1.0f, C_TEXT);
            }

            float doRongNutLuuHuy = (doRongCot_ConTong - 6.0f) / 2.0f;
            if (GuiButton({ xCot_ConTong, (float)yHang + 3, doRongNutLuuHuy, 26 }, "Lưu", C_SUCCESS, C_TEXT, 12, true, 0.35f)) {
                luuSuaDauSach(dsDauSach, stateDauSach);
            }
            if ((stateDauSach.activeInputId >= 501 && stateDauSach.activeInputId <= 505) && IsEnterPressed()) {
                luuSuaDauSach(dsDauSach, stateDauSach);
            }
            if (GuiButton({ xCot_ConTong + doRongNutLuuHuy + 6.0f, (float)yHang + 3, doRongNutLuuHuy, 26 }, "Hủy", C_PANEL_BORDER, C_TEXT, 12, false, 0.35f)) {
                stateDauSach.editingISBN[0] = '\0';
                stateDauSach.editingField = -1;
                stateDauSach.activeInputId = -1;
            }
        } else {
            // Hien thi du lieu dong
            char shortTen[MAX_TENSACH];
            catNganChuoiUTF8(danhSachHienThi[i]->tenSach, shortTen, sizeof(shortTen), fontInDam, 13.5f, doRongCot_TenSach - 10.0f);
            DrawTextEx(fontInDam, shortTen, { xCot_TenSach + 6.0f, (float)yHang + 7 }, 13.5f, 1.0f, C_TEXT);

            char shortTL[64];
            catNganChuoiUTF8(danhSachHienThi[i]->theLoai, shortTL, sizeof(shortTL), fontInDam, 13.5f, doRongCot_TheLoai - 10.0f);
            DrawTextEx(fontInDam, shortTL, { xCot_TheLoai + 6.0f, (float)yHang + 7 }, 13.5f, 1.0f, C_TEXT);

            char shortTG[64];
            catNganChuoiUTF8(danhSachHienThi[i]->tacGia, shortTG, sizeof(shortTG), fontInDam, 13.5f, doRongCot_TacGia - 10.0f);
            DrawTextEx(fontInDam, shortTG, { xCot_TacGia + 6.0f, (float)yHang + 7 }, 13.5f, 1.0f, C_TEXT);

            snprintf(buf, sizeof(buf), "%d", danhSachHienThi[i]->namXuatBan);
            DrawTextEx(fontInDam, buf, { xCot_NamXB + 6.0f, (float)yHang + 7 }, 13.5f, 1.0f, C_TEXT);

            snprintf(buf, sizeof(buf), "%d", danhSachHienThi[i]->soTrang);
            DrawTextEx(fontInDam, buf, { xCot_SoTrang + 6.0f, (float)yHang + 7 }, 13.5f, 1.0f, C_TEXT);

            int soLuongKhaDung = demSoLuongChoMuonDuoc(danhSachHienThi[i]);
            int tongSoBanSao = demSoLuongBanSao(danhSachHienThi[i]);
            snprintf(buf, sizeof(buf), "%d/%d", soLuongKhaDung, tongSoBanSao);
            StatusPillType kieuHuyHieuSoLuong = (tongSoBanSao == 0) ? PILL_MUTED : (soLuongKhaDung > 0 ? PILL_SUCCESS : PILL_DANGER);
            Rectangle vungHuyHieuSoLuong = { xCot_ConTong + 2.0f, (float)yHang + 4.0f, timMin(doRongCot_ConTong - 6.0f, 65.0f), 24.0f };
            GuiStatusPill(vungHuyHieuSoLuong, buf, kieuHuyHieuSoLuong, 12.0f, false);
        }
    }

    if (menuNguCanh.open && stateDauSach.contextMenuKind == 1 && stateDauSach.contextTargetIdx >= 0 && stateDauSach.contextTargetIdx < countHienThi) {
        const char* menuItems[3] = { "Sao chép", "Sửa", "Xóa đầu sách" };
        bool coTheChinhSua = (stateDauSach.contextTargetField >= 1 && stateDauSach.contextTargetField <= 5);
        int soLuongMucMenu = coTheChinhSua ? 3 : 2;
        if (!coTheChinhSua) menuItems[1] = "Xóa đầu sách";
        int mucMenuDaChon = RenderContextMenu(menuItems, soLuongMucMenu);
        if (mucMenuDaChon >= 0 || mucMenuDaChon == -2) {
            menuNguCanh.open = false;
            khoaNhapLieuModal = true;
        }
        if (mucMenuDaChon == 0) {
            DauSach* book = danhSachHienThi[stateDauSach.contextTargetIdx];
            char value[256] = "";
            switch (stateDauSach.contextTargetField) {
                case 0: saoChepChuoi(value, book->ISBN, sizeof(value)); break;
                case 1: saoChepChuoi(value, book->tenSach, sizeof(value)); break;
                case 2: saoChepChuoi(value, book->theLoai, sizeof(value)); break;
                case 3: saoChepChuoi(value, book->tacGia, sizeof(value)); break;
                case 4: snprintf(value, sizeof(value), "%d", book->namXuatBan); break;
                case 5: snprintf(value, sizeof(value), "%d", book->soTrang); break;
                case 6: snprintf(value, sizeof(value), "%d/%d", demSoLuongChoMuonDuoc(book), demSoLuongBanSao(book)); break;
            }
            SetClipboardText(value);
            char toastMsg[384];
            snprintf(toastMsg, sizeof(toastMsg), "Đã sao chép: \"%.180s\"", value);
            ShowToast(toastMsg, POPUP_SUCCESS, 1.8f);
        } else if (mucMenuDaChon == 1 && !coTheChinhSua) {
            thucHienXoaDauSach(rootDocGia, dsDauSach, danhSachHienThi, countHienThi, stateDauSach, stateDauSach.contextTargetIdx);
        } else if (mucMenuDaChon == 1 && coTheChinhSua) {
            stateDauSach.selectedIdx = stateDauSach.contextTargetIdx;
            batDauSuaDauSach(danhSachHienThi, countHienThi, stateDauSach, stateDauSach.contextTargetIdx);
            stateDauSach.editingField = stateDauSach.contextTargetField;
            stateDauSach.activeInputId = 500 + stateDauSach.contextTargetField;
        } else if (mucMenuDaChon == 2) {
            thucHienXoaDauSach(rootDocGia, dsDauSach, danhSachHienThi, countHienThi, stateDauSach, stateDauSach.contextTargetIdx);
        }
    }

    if (countHienThi == 0 && !stateDauSach.isAdding) {
        float yTheTrong = (float)yHangBatDau + 18.0f;
        float chieuCaoTheTrong = 100.0f;
        Rectangle vungTheTrong = { panelRect.x + 20.0f, yTheTrong, chieuRongBang, chieuCaoTheTrong };
        DrawRectangleRounded(vungTheTrong, 0.12f, 6, C_PANEL_ALT);
        DrawRectangleRoundedLinesEx(vungTheTrong, 0.12f, 6, 1.0f, C_PANEL_BORDER);

        if (countGoc == 0) {
            const char* title = "Kho thư viện hiện chưa có đầu sách nào.";
            const char* sub = "Nhấn nút '+ Thêm Sách' ở trên (hoặc bấm Ctrl+N / Insert) để tạo đầu sách mới.";
            Vector2 tSz = MeasureTextEx(fontInDam, title, 15.0f, 1.0f);
            Vector2 sSz = MeasureTextEx(fontMacDinh, sub, 13.5f, 1.0f);
            DrawTextEx(fontInDam, title, { vungTheTrong.x + (vungTheTrong.width - tSz.x) / 2.0f, vungTheTrong.y + 26.0f }, 15.0f, 1.0f, C_TEXT);
            DrawTextEx(fontMacDinh, sub, { vungTheTrong.x + (vungTheTrong.width - sSz.x) / 2.0f, vungTheTrong.y + 54.0f }, 13.5f, 1.0f, C_MUTED);
        } else {
            const char* title = "Không tìm thấy đầu sách nào phù hợp với bộ lọc hiện tại.";
            const char* sub = "Thử thay đổi điều kiện lọc hoặc nhấn phím F5 (Ctrl+R) / nút 'Xóa Lọc' để xem lại toàn bộ danh mục.";
            Vector2 tSz = MeasureTextEx(fontInDam, title, 15.0f, 1.0f);
            Vector2 sSz = MeasureTextEx(fontMacDinh, sub, 13.5f, 1.0f);
            DrawTextEx(fontInDam, title, { vungTheTrong.x + (vungTheTrong.width - tSz.x) / 2.0f, vungTheTrong.y + 26.0f }, 15.0f, 1.0f, C_TEXT);
            DrawTextEx(fontMacDinh, sub, { vungTheTrong.x + (vungTheTrong.width - sSz.x) / 2.0f, vungTheTrong.y + 54.0f }, 13.5f, 1.0f, C_MUTED);
        }
    }

    char chuoiPhanTrang[64];
    if (coLocDauSach) {
        snprintf(chuoiPhanTrang, sizeof(chuoiPhanTrang), "Trang %d / %d (Khớp: %d / Tổng: %d đầu sách)",
                 stateDauSach.currentPage + 1, tongSoTrang, countHienThi, countGoc);
    } else {
        snprintf(chuoiPhanTrang, sizeof(chuoiPhanTrang), "Trang %d / %d (%d đầu sách)",
                 stateDauSach.currentPage + 1, tongSoTrang, countHienThi);
    }
    Vector2 kichThuocChuoiPhanTrang = MeasureTextEx(fontInDam, chuoiPhanTrang, 14.0f, 1.0f);
    DrawTextEx(fontInDam, chuoiPhanTrang, { panelRect.x + (panelRect.width - kichThuocChuoiPhanTrang.x) / 2.0f, panelRect.y + panelRect.height - 35 }, 14.0f, 1.0f, C_TEXT);

    bool voHieuHoaNutTruoc = (stateDauSach.currentPage <= 0);
    bool voHieuHoaNutSau = (stateDauSach.currentPage >= tongSoTrang - 1);

    if (GuiButton({ panelRect.x + 20.0f, panelRect.y + panelRect.height - 42.0f, 95.0f, 30.0f }, "< Trước", C_PANEL_ALT, C_TEXT, 13, false, 0.35f, voHieuHoaNutTruoc)) {
        if (stateDauSach.currentPage > 0) stateDauSach.currentPage--;
    }
    if (GuiButton({ panelRect.x + panelRect.width - 115.0f, panelRect.y + panelRect.height - 42.0f, 95.0f, 30.0f }, "Sau >", C_PANEL_ALT, C_TEXT, 13, false, 0.35f, voHieuHoaNutSau)) {
        if (stateDauSach.currentPage < tongSoTrang - 1) stateDauSach.currentPage++;
    }

    // Modal danh muc sach
    if (stateDauSach.showDMSModal && stateDauSach.selectedIdx >= 0 && stateDauSach.selectedIdx < countHienThi) {
        float dt = GetFrameTime();
        if (dt <= 0.0f || dt > 0.1f) dt = 0.016f;
        stateDauSach.dmsModalAnim = cheDoGiamChuyenDong ? 1.0f : timMin(1.0f, stateDauSach.dmsModalAnim + dt * 14.0f);
        float ease = 1.0f - (1.0f - stateDauSach.dmsModalAnim) * (1.0f - stateDauSach.dmsModalAnim);

        if (stateDauSach.dmsWaitingMouseRelease) {
            if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                stateDauSach.dmsWaitingMouseRelease = false;
            }
        }
        bool allowInteraction = !stateDauSach.dmsModalOpenedThisFrame && !stateDauSach.dmsWaitingMouseRelease && (stateDauSach.dmsModalAnim >= 0.5f);
        stateDauSach.dmsModalOpenedThisFrame = false;
        ModalInputScope modalInputScope(allowInteraction);

        float chieuRongModalDMS = timMin(1200.0f, timMax(780.0f, (float)screenW - 80.0f));
        float chieuCaoModalDMS = timMin(840.0f, timMax(520.0f, (float)screenH - 60.0f));
        float xModalDMS = (screenW - chieuRongModalDMS) / 2.0f;
        float doLechY = cheDoGiamChuyenDong ? 0.0f : (1.0f - ease) * -10.0f;
        float yModalDMS = (screenH - chieuCaoModalDMS) / 2.0f + doLechY;
        Rectangle vungModalDMS = { xModalDMS, yModalDMS, chieuRongModalDMS, chieuCaoModalDMS };

        bool daBamNutDongModal = veKhungModal(vungModalDMS, screenW, screenH, C_PRIMARY, true, ease);

        if (daBamNutDongModal) {
            stateDauSach.showDMSModal = false;
            stateDauSach.dmsModalCooldown = 0.0f;
            stateDauSach.dmsWaitingMouseRelease = false;
            stateDauSach.dmsModalAnim = 0.0f;
            ConsumeMouseClick(MOUSE_BUTTON_LEFT);
        }

        DauSach* dauSachDangChon = danhSachHienThi[stateDauSach.selectedIdx];
        DrawTextEx(fontInDam, "CHI TIẾT DANH MỤC SÁCH", { xModalDMS + 24.0f, yModalDMS + 18.0f }, 17.5f, 1.0f, C_TEXT);

        // Thong ke nhanh phan bo trang thai cac ban sao
        int cntSanSang = 0, cntDangMuon = 0, cntThanhLy = 0;
        for (NodeDanhMucSach* p = dauSachDangChon->dms; p != nullptr; p = p->pNext) {
            if (p->data.trangThai == SACH_CHO_MUON) cntSanSang++;
            else if (p->data.trangThai == SACH_DA_MUON) cntDangMuon++;
            else if (p->data.trangThai == SACH_THANH_LY) cntThanhLy++;
        }

        float doRongHuyHieu = 104.0f;
        float chieuCaoHuyHieu = 22.0f;
        float xHuyHieuThanhLy = xModalDMS + chieuRongModalDMS - 55.0f - doRongHuyHieu;
        float xHuyHieuDangMuon = xHuyHieuThanhLy - doRongHuyHieu - 8.0f;
        float xHuyHieuSanSang = xHuyHieuDangMuon - doRongHuyHieu - 8.0f;

        char bufSS[32], bufDM[32], bufTL[32];
        snprintf(bufSS, sizeof(bufSS), "%d sẵn sàng", cntSanSang);
        snprintf(bufDM, sizeof(bufDM), "%d đang mượn", cntDangMuon);
        snprintf(bufTL, sizeof(bufTL), "%d thanh lý", cntThanhLy);

        if (xHuyHieuSanSang > xModalDMS + 250.0f) {
            GuiStatusPill({ xHuyHieuSanSang, yModalDMS + 16.0f, doRongHuyHieu, chieuCaoHuyHieu }, bufSS, PILL_SUCCESS, 11.5f, true);
            GuiStatusPill({ xHuyHieuDangMuon, yModalDMS + 16.0f, doRongHuyHieu, chieuCaoHuyHieu }, bufDM, PILL_WARNING, 11.5f, true);
            GuiStatusPill({ xHuyHieuThanhLy, yModalDMS + 16.0f, doRongHuyHieu, chieuCaoHuyHieu }, bufTL, PILL_DANGER, 11.5f, true);
        }

        char strThongTinDS[256];
        snprintf(strThongTinDS, sizeof(strThongTinDS), "Đầu sách: %s   |   ISBN: %s   |   Thể loại: %s   |   Lượt mượn: %d",
                 dauSachDangChon->tenSach, dauSachDangChon->ISBN, dauSachDangChon->theLoai, dauSachDangChon->soLuotMuon);
        DrawTextEx(fontMacDinh, strThongTinDS, { xModalDMS + 24.0f, yModalDMS + 44.0f }, 13.0f, 1.0f, C_MUTED);

        DrawLine((int)xModalDMS + 24, (int)yModalDMS + 68, (int)xModalDMS + (int)chieuRongModalDMS - 24, (int)yModalDMS + 68, C_PANEL_BORDER);

        int yBangDanhMucSach = (int)yModalDMS + 78;
        DrawRectangleRounded({ xModalDMS + 24.0f, (float)yBangDanhMucSach, chieuRongModalDMS - 48.0f, 28.0f }, 0.25f, 6, C_SIDEBAR);
        DrawTextEx(fontInDam, "STT", { xModalDMS + 35.0f, (float)yBangDanhMucSach + 6.0f }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(fontInDam, "Mã Sách", { xModalDMS + 85.0f, (float)yBangDanhMucSach + 6.0f }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(fontInDam, "Vị Trí", { xModalDMS + 260.0f, (float)yBangDanhMucSach + 6.0f }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(fontInDam, "Trạng Thái Cuốn Sách", { xModalDMS + chieuRongModalDMS - 270.0f, (float)yBangDanhMucSach + 6.0f }, 13.5f, 1.0f, C_TEXT);

        // Footer va thanh phan trang
        int yThanhThemBanSao = (int)yModalDMS + (int)chieuCaoModalDMS - 46;
        float yPhanTrangDMS = (float)yThanhThemBanSao - 42.0f;

        // Tinh so hang hien thi theo chieu cao modal
        float chieuCaoKhaDungBangDMS = (yPhanTrangDMS - 6.0f) - ((float)yBangDanhMucSach + 32.0f);
        stateDauSach.dmsPageSize = timMin(25, timMax(6, (int)(chieuCaoKhaDungBangDMS / 32.0f)));

        // Thu thap cac ban sao theo phan trang
        DanhMucSach danhSachBanSaoHienThi[32];
        int tongSoBanSaoCuaDauSach = 0;
        int soLuongBanSaoTrenTrang = layTrangDanhMucSach(dauSachDangChon, stateDauSach.dmsPage, stateDauSach.dmsPageSize, danhSachBanSaoHienThi, tongSoBanSaoCuaDauSach);

        int tongSoTrangDanhMucSach = (tongSoBanSaoCuaDauSach + stateDauSach.dmsPageSize - 1) / stateDauSach.dmsPageSize;
        if (tongSoTrangDanhMucSach <= 0) tongSoTrangDanhMucSach = 1;
        if (stateDauSach.dmsPage >= tongSoTrangDanhMucSach) stateDauSach.dmsPage = tongSoTrangDanhMucSach - 1;
        if (stateDauSach.dmsPage < 0) stateDauSach.dmsPage = 0;
        int skip = stateDauSach.dmsPage * stateDauSach.dmsPageSize;
        if (stateDauSach.selectedDmsIdx >= soLuongBanSaoTrenTrang) stateDauSach.selectedDmsIdx = timMax(0, soLuongBanSaoTrenTrang - 1);

        // Dieu huong ban phim trong modal DMS
        bool kichHoatThanhLy = false;
        if (!menuNguCanh.open && stateDauSach.activeInputId == -1) {
            bool ctrl = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
            if (soLuongBanSaoTrenTrang > 0) {
                if (IsKeyPressed(KEY_DOWN) || IsKeyPressedRepeat(KEY_DOWN)) {
                    if (stateDauSach.selectedDmsIdx < soLuongBanSaoTrenTrang - 1) stateDauSach.selectedDmsIdx++;
                    else stateDauSach.selectedDmsIdx = 0;
                }
                if (IsKeyPressed(KEY_UP) || IsKeyPressedRepeat(KEY_UP)) {
                    if (stateDauSach.selectedDmsIdx > 0) stateDauSach.selectedDmsIdx--;
                    else stateDauSach.selectedDmsIdx = soLuongBanSaoTrenTrang - 1;
                }
                if (IsKeyPressed(KEY_DELETE)) {
                    if (stateDauSach.selectedDmsIdx >= 0 && stateDauSach.selectedDmsIdx < soLuongBanSaoTrenTrang) {
                        kichHoatThanhLy = true;
                    }
                }
            }
            if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_PAGE_UP)) {
                if (stateDauSach.dmsPage > 0) { stateDauSach.dmsPage--; stateDauSach.selectedDmsIdx = 0; }
            }
            if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_PAGE_DOWN)) {
                if (stateDauSach.dmsPage < tongSoTrangDanhMucSach - 1) { stateDauSach.dmsPage++; stateDauSach.selectedDmsIdx = 0; }
            }
            if ((ctrl && IsKeyPressed(KEY_N)) || IsKeyPressed(KEY_INSERT)) {
                stateDauSach.activeInputId = 601; // Focus o nhap SL ban sao
            }
        }

        for (int k = 0; k < soLuongBanSaoTrenTrang; ++k) {
            const DanhMucSach& banSaoSach = danhSachBanSaoHienThi[k];
            int soThuTu = skip + k + 1;
            float yHang = (float)yBangDanhMucSach + 32.0f + (float)k * 32.0f;
            Rectangle vungHang = { xModalDMS + 24.0f, yHang, chieuRongModalDMS - 48.0f, 28.0f };
            Rectangle vungNutThanhLy = { xModalDMS + chieuRongModalDMS - 135.0f, yHang + 2.0f, 85.0f, 24.0f };

            bool banSaoDangChon = (k == stateDauSach.selectedDmsIdx);
            Vector2 toaDoChuot = GetMousePosition();
            bool chuotTrenNutThanhLy = (banSaoSach.trangThai == SACH_CHO_MUON) && CheckCollisionPointRec(toaDoChuot, vungNutThanhLy);
            int oCotDangChon = -1;
            if (toaDoChuot.x >= xModalDMS + 85.0f && toaDoChuot.x < xModalDMS + 240.0f) oCotDangChon = 0;
            else if (toaDoChuot.x >= xModalDMS + 260.0f && toaDoChuot.x < xModalDMS + chieuRongModalDMS - 270.0f) oCotDangChon = 1;
            else if (toaDoChuot.x >= xModalDMS + chieuRongModalDMS - 270.0f && toaDoChuot.x < xModalDMS + chieuRongModalDMS - 45.0f) oCotDangChon = 2;
            if (!IsUIInputBlocked() && !chuotTrenNutThanhLy && CheckCollisionPointRec(toaDoChuot, vungHang) && oCotDangChon >= 0 && IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
                menuNguCanh.open = true;
                menuNguCanh.position = toaDoChuot;
                khoaNhapLieuModal = true;
                stateDauSach.contextMenuKind = 2;
                stateDauSach.contextTargetField = oCotDangChon;
                saoChepChuoi(stateDauSach.contextTargetMaSach, banSaoSach.maSach, sizeof(stateDauSach.contextTargetMaSach));
                stateDauSach.selectedDmsIdx = k;
            }
            bool chuotTrenHangBanSao = !IsUIInputBlocked() && !chuotTrenNutThanhLy && CheckCollisionPointRec(toaDoChuot, vungHang);
            if (chuotTrenHangBanSao && IsMouseClickAvailable(MOUSE_BUTTON_LEFT)) {
                ConsumeMouseClick(MOUSE_BUTTON_LEFT);
                stateDauSach.selectedDmsIdx = k;
                stateDauSach.activeInputId = -1;
            }

            Color mauNenHangBanSao = banSaoDangChon ? C_SELECTED_BG : (k % 2 ? C_PANEL_ALT : C_PANEL);
            if (chuotTrenHangBanSao && !banSaoDangChon) {
                mauNenHangBanSao = GetRowHoverBg(mauNenHangBanSao);
            }
            DrawRectangleRounded(vungHang, 0.22f, 6, mauNenHangBanSao);
            if (banSaoDangChon) {
                DrawRectangleRoundedLinesEx(vungHang, 0.22f, 6, 1.0f, C_SELECTED_BORDER);
            }

            char strSoThuTu[16];
            snprintf(strSoThuTu, sizeof(strSoThuTu), "%d", soThuTu);
            DrawTextEx(fontInDam, strSoThuTu, { xModalDMS + 35.0f, yHang + 6.0f }, 13.5f, 1.0f, C_TEXT);
            DrawTextEx(fontInDam, banSaoSach.maSach, { xModalDMS + 85.0f, yHang + 6.0f }, 13.5f, 1.0f, C_PRIMARY);
            DrawTextEx(fontInDam, banSaoSach.viTri, { xModalDMS + 260.0f, yHang + 6.0f }, 13.5f, 1.0f, C_TEXT);

            bool thucHienThanhLyCuonNay = false;
            if (banSaoSach.trangThai == SACH_CHO_MUON) {
                Rectangle vungHuyHieuBanSao = { xModalDMS + chieuRongModalDMS - 268.0f, yHang + 3.0f, 122.0f, 22.0f };
                GuiStatusPill(vungHuyHieuBanSao, "Chưa cho mượn", PILL_SUCCESS, 11.5f, true);
                if (GuiButton(vungNutThanhLy, "Thanh Lý", C_PANEL_ALT, C_DANGER, 12.5f, true, 0.35f)) {
                    thucHienThanhLyCuonNay = true;
                }
                if (kichHoatThanhLy && banSaoDangChon) {
                    thucHienThanhLyCuonNay = true;
                }
                if (thucHienThanhLyCuonNay) {
                    yeuCauThanhLySach(dsDauSach, stateDauSach, dauSachDangChon, banSaoSach.maSach, banSaoSach.viTri);
                }
            } else if (banSaoSach.trangThai == SACH_DA_MUON) {
                Rectangle vungHuyHieuBanSao = { xModalDMS + chieuRongModalDMS - 268.0f, yHang + 3.0f, 115.0f, 22.0f };
                GuiStatusPill(vungHuyHieuBanSao, "Đã cho mượn", PILL_WARNING, 11.5f, true);
            } else {
                Rectangle vungHuyHieuBanSao = { xModalDMS + chieuRongModalDMS - 268.0f, yHang + 3.0f, 115.0f, 22.0f };
                GuiStatusPill(vungHuyHieuBanSao, "Đã thanh lý", PILL_DANGER, 11.5f, true);
            }
        }

        if (tongSoBanSaoCuaDauSach == 0) {
            Rectangle theTrongDanhMucSach = { xModalDMS + 35.0f, (float)yBangDanhMucSach + 40.0f, chieuRongModalDMS - 70.0f, 68.0f };
            DrawRectangleRounded(theTrongDanhMucSach, 0.12f, 6, C_PANEL);
            DrawRectangleRoundedLinesEx(theTrongDanhMucSach, 0.12f, 6, 1.0f, C_PANEL_BORDER);
            DrawTextEx(fontInDam, "Đầu sách này hiện chưa có bản sao (cuốn sách) nào trong kho.", { theTrongDanhMucSach.x + 18.0f, theTrongDanhMucSach.y + 14.0f }, 14.0f, 1.0f, C_WARNING);
            DrawTextEx(fontMacDinh, "Nhập số lượng & vị trí ở thanh công cụ phía dưới rồi bấm '+ Thêm Cuốn Sách' để nhập kho bản in.", { theTrongDanhMucSach.x + 18.0f, theTrongDanhMucSach.y + 38.0f }, 13.0f, 1.0f, C_MUTED);
        }

        // Thanh phan trang cho modal Danh muc sach
        char strPhanTrangDms[64];
        snprintf(strPhanTrangDms, sizeof(strPhanTrangDms), "Trang %d / %d (Tổng %d bản sao)", stateDauSach.dmsPage + 1, tongSoTrangDanhMucSach, tongSoBanSaoCuaDauSach);
        DrawTextEx(fontInDam, strPhanTrangDms, { xModalDMS + 35.0f, yPhanTrangDMS + 4.0f }, 13.0f, 1.0f, C_MUTED);

        if (tongSoTrangDanhMucSach > 1) {
            if (GuiButton({ xModalDMS + chieuRongModalDMS - 240.0f, yPhanTrangDMS, 95.0f, 26.0f }, "< Trước", C_PANEL_ALT, C_TEXT, 12.5f, true, 0.35f, stateDauSach.dmsPage <= 0)) {
                if (stateDauSach.dmsPage > 0) { stateDauSach.dmsPage--; stateDauSach.selectedDmsIdx = 0; }
            }
            if (GuiButton({ xModalDMS + chieuRongModalDMS - 135.0f, yPhanTrangDMS, 95.0f, 26.0f }, "Sau >", C_PANEL_ALT, C_TEXT, 12.5f, true, 0.35f, stateDauSach.dmsPage >= tongSoTrangDanhMucSach - 1)) {
                if (stateDauSach.dmsPage < tongSoTrangDanhMucSach - 1) { stateDauSach.dmsPage++; stateDauSach.selectedDmsIdx = 0; }
            }
        }

        // Footer: Them ban sao (cuon sach) moi cho dau sach nay
        DrawLine((int)xModalDMS + 24, yThanhThemBanSao - 10, (int)xModalDMS + (int)chieuRongModalDMS - 24, yThanhThemBanSao - 10, C_PANEL_BORDER);

        DrawTextEx(fontInDam, "+ Bản sao:", { xModalDMS + 24.0f, (float)yThanhThemBanSao + 6.0f }, 13.5f, 1.0f, C_TEXT);
        GuiTextInput({ xModalDMS + 95.0f, (float)yThanhThemBanSao + 2.0f, 45.0f, 28.0f }, stateDauSach.addDmsSoLuong, (int)sizeof(stateDauSach.addDmsSoLuong), 601, stateDauSach.activeInputId, "SL", true);
        DrawTextEx(fontInDam, "Vị trí:", { xModalDMS + 148.0f, (float)yThanhThemBanSao + 6.0f }, 13.5f, 1.0f, C_TEXT);
        float doRongOTruongViTri = timMin(260.0f, timMax(140.0f, chieuRongModalDMS - 550.0f));
        GuiTextInput({ xModalDMS + 192.0f, (float)yThanhThemBanSao + 2.0f, doRongOTruongViTri, 28.0f }, stateDauSach.addDmsViTri, MAX_VITRI, 602, stateDauSach.activeInputId, "Vị trí...");

        bool thucHienThemBanSaoMoi = GuiButton({ xModalDMS + 192.0f + doRongOTruongViTri + 10.0f, (float)yThanhThemBanSao + 2.0f, 145.0f, 28.0f }, "+ Thêm Cuốn Sách", C_SUCCESS, C_TEXT, 13.0f, true, 0.35f);
        if ((stateDauSach.activeInputId == 601 || stateDauSach.activeInputId == 602) && IsEnterPressed()) thucHienThemBanSaoMoi = true;
        if (thucHienThemBanSaoMoi) {
            xoaKhoangTrangThua(stateDauSach.addDmsViTri);
            loaiBoKyTuPhanTach(stateDauSach.addDmsViTri);
            if (stateDauSach.addDmsViTri[0] == '\0') saoChepChuoi(stateDauSach.addDmsViTri, "A-01", sizeof(stateDauSach.addDmsViTri));

            int soLuongSach = 0;
            if (!laSoLuongSachHopLe(stateDauSach.addDmsSoLuong, soLuongSach)) {
                stateDauSach.activeInputId = -1;
                showPopup(POPUP_ERROR, "Lỗi", "Số lượng bản sao phải là chữ số lớn hơn 0 và tối đa 100 (không chứa chữ)!");
            } else {
                char thongBaoLoi[MAX_THONGBAOLOI] = "";
                if (themDanhMucSach(dauSachDangChon, soLuongSach, stateDauSach.addDmsViTri, thongBaoLoi, sizeof(thongBaoLoi))) {
                    stateDauSach.dirty = true;
                    stateDauSach.addDmsSoLuong[0] = '\0';
                    stateDauSach.addDmsViTri[0] = '\0';
                    stateDauSach.activeInputId = -1;
                    char thongBaoThanhCong[MAX_THONGBAOLOI];
                    snprintf(thongBaoThanhCong, sizeof(thongBaoThanhCong), "Đã thêm thành công %d cuốn sách mới cho đầu sách này!", soLuongSach);
                    showPopup(POPUP_SUCCESS, "Thành Công", thongBaoThanhCong);
                } else {
                    stateDauSach.activeInputId = -1;
                    showPopup(POPUP_ERROR, "Lỗi", thongBaoLoi[0] != '\0' ? thongBaoLoi : "Không thể tạo thêm bản sao sách!");
                }
            }
        }

        if (GuiDialogButton({ xModalDMS + chieuRongModalDMS - 130.0f, (float)yThanhThemBanSao + 2.0f, 106.0f, 28.0f }, "Đóng (ESC)", C_PRIMARY, Color{ 255, 255, 255, 255 }, Color{ 0, 0, 0, 0 }, 13.0f, true, 0.35f) ||
            (!menuNguCanh.open && IsKeyPressed(KEY_ESCAPE))) {
            stateDauSach.showDMSModal = false;
            stateDauSach.dmsModalCooldown = 0.0f;
            stateDauSach.dmsWaitingMouseRelease = false;
            stateDauSach.dmsModalAnim = 0.0f;
            ConsumeMouseClick(MOUSE_BUTTON_LEFT);
        }

        if (menuNguCanh.open && stateDauSach.contextMenuKind == 2) {
            DanhMucSach target;
            bool timThay = timCuonSachTrongDauSach(dauSachDangChon, stateDauSach.contextTargetMaSach, target);
            bool coTheThanhLy = timThay && (target.trangThai == SACH_CHO_MUON);
            const char* menuItems[2] = { "Sao chép", "Thanh lý cuốn sách" };
            int mucMenuDaChon = RenderContextMenu(menuItems, coTheThanhLy ? 2 : 1);
            if (mucMenuDaChon >= 0 || mucMenuDaChon == -2) {
                menuNguCanh.open = false;
                khoaNhapLieuModal = true;
            }
            if (mucMenuDaChon == 0 && timThay) {
                char value[128] = "";
                switch (stateDauSach.contextTargetField) {
                    case 0: saoChepChuoi(value, target.maSach, sizeof(value)); break;
                    case 1: saoChepChuoi(value, target.viTri, sizeof(value)); break;
                    case 2:
                        saoChepChuoi(value, target.trangThai == SACH_CHO_MUON ? "Chưa cho mượn" :
                                           target.trangThai == SACH_DA_MUON ? "Đã cho mượn" : "Đã thanh lý", sizeof(value));
                        break;
                }
                SetClipboardText(value);
                char toastMsg[256];
                snprintf(toastMsg, sizeof(toastMsg), "Đã sao chép: \"%s\"", value);
                ShowToast(toastMsg, POPUP_SUCCESS, 1.8f);
            } else if (mucMenuDaChon == 1 && coTheThanhLy) {
                yeuCauThanhLySach(dsDauSach, stateDauSach, dauSachDangChon, target.maSach, target.viTri);
            }
        }
    }

    // Menu tha xuong (Dropdown Overlay)
    if (!stateDauSach.showDMSModal) {
        GuiDropdownOverlay(viewDropRect, viewOptions, 2, stateDauSach.viewMode, stateDauSach.viewDropdownOpen);
        GuiDropdownOverlay(vungChonLocTinhTrang, filterTinhTrangOpts, 3, stateDauSach.filterTinhTrang, stateDauSach.filterTinhTrangOpen);
    }
}

#endif // UI_TAB_DAUSACH_H
