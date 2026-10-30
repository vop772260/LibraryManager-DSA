#pragma once
#ifndef UI_TAB_DOCGIA_H
#define UI_TAB_DOCGIA_H

#include "raylib.h"
#include "UIConfig.h"
#include "UIWidgets.h"
#include "UIState.h"
#include "../DocGia/DocGia.h"

#include <cstdio>
#include <cstring>

// ============================================================================
// File: UITabDocGia.h - Giao dien quan ly the doc gia
// ============================================================================

static void thucHienXacNhanXoaDocGia(ConfirmContextXoaDocGia* ctx) {
    if (!ctx || !ctx->gocCayDocGia || !ctx->trangThaiDocGia) return;
    ctx->trangThaiDocGia->selectedMaThe = -1;
    if (ctx->trangThaiDocGia->editingMaThe == ctx->maThe) ctx->trangThaiDocGia->editingMaThe = -1;
    ctx->trangThaiDocGia->dirty = true;
    char thongBaoLoi[MAX_THONGBAOLOI] = "";
    if (xoaDocGiaTheoMa(ctx->gocCayDocGia, ctx->maThe, thongBaoLoi, sizeof(thongBaoLoi))) {
        showPopup(POPUP_SUCCESS, "Thành Công", "Đã xóa vĩnh viễn thẻ độc giả khỏi hệ thống!");
    } else {
        showPopup(POPUP_ERROR, "Lỗi", thongBaoLoi[0] != '\0' ? thongBaoLoi : "Không thể xóa thẻ độc giả này!");
    }
}

static void xoaBoLocDocGia(StateDocGia& stateDocGia, bool coThongBaoToast = true) {
    bool coLoc = (stateDocGia.filterMaThe[0] != '\0' || stateDocGia.filterHo[0] != '\0' ||
                  stateDocGia.filterTen[0] != '\0' || stateDocGia.filterPhai != 0 ||
                  stateDocGia.filterTrangThai != 0 || stateDocGia.filterMuon != 0);
    stateDocGia.filterMaThe[0] = '\0';
    stateDocGia.filterHo[0] = '\0';
    stateDocGia.filterTen[0] = '\0';
    stateDocGia.filterPhai = 0;
    stateDocGia.filterTrangThai = 0;
    stateDocGia.filterMuon = 0;
    stateDocGia.currentPage = 0;
    if (coThongBaoToast && coLoc) {
        ShowToast("Đã xóa bộ lọc, hiển thị toàn bộ độc giả", POPUP_INFO, 1.8f);
    }
}

static void batDauSuaDocGia(TreeDocGia rootDocGia, StateDocGia& stateDocGia, int maThe) {
    TheDocGia thongTinDocGia;
    if (timThongTinDocGia(rootDocGia, maThe, thongTinDocGia)) {
        stateDocGia.editingMaThe = thongTinDocGia.maThe;
        stateDocGia.editingField = -1;
        saoChepChuoi(stateDocGia.editHo, thongTinDocGia.ho, MAX_HO);
        saoChepChuoi(stateDocGia.editTen, thongTinDocGia.ten, MAX_TEN);
        stateDocGia.editPhai = (strcmp(thongTinDocGia.phai, "Nu") == 0 ? 1 : 0);
        stateDocGia.editTrangThai = thongTinDocGia.trangThai;
        stateDocGia.isAdding = false;
        stateDocGia.phaiDropdownOpen = false;
        stateDocGia.trangThaiDropdownOpen = false;
        stateDocGia.activeInputId = 201;
    }
}

static void thucHienXoaDocGia(TreeDocGia& rootDocGia, StateDocGia& stateDocGia, int maThe) {
    if (maThe <= 0) {
        showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng click chọn 1 hàng độc giả trong bảng để xóa (hoặc bấm phím Delete)!");
        return;
    }
    char thongBaoLoiKiemTra[MAX_THONGBAOLOI] = "";
    if (!coTheXoaDocGia(rootDocGia, maThe, thongBaoLoiKiemTra, sizeof(thongBaoLoiKiemTra))) {
        showPopup(POPUP_ERROR, "Lỗi", thongBaoLoiKiemTra[0] != '\0' ? thongBaoLoiKiemTra : "Không thể xóa thẻ độc giả này!");
        return;
    }
    TheDocGia thongTinDocGia;
    if (!timThongTinDocGia(rootDocGia, maThe, thongTinDocGia)) {
        showPopup(POPUP_ERROR, "Lỗi", "Mã thẻ độc giả không tồn tại trong hệ thống!");
        return;
    }
    char msg[512];
    snprintf(msg, sizeof(msg),
             "Bạn có chắc chắn muốn xóa Thẻ Độc Giả sau khỏi hệ thống?\n"
             "• Mã thẻ độc giả: %d\n"
             "• Họ và tên: %s %s\n"
             "• Giới tính: %s   |   Trạng thái: %s",
             thongTinDocGia.maThe, thongTinDocGia.ho, thongTinDocGia.ten,
             (strcmp(thongTinDocGia.phai, "Nu") == 0 ? "Nữ" : "Nam"),
             (thongTinDocGia.trangThai == THE_HOAT_DONG ? "Đang hoạt động" : "Bị khóa"));

    showConfirmXoaDocGia(&rootDocGia, &stateDocGia, maThe, "Cảnh Báo", msg, "Xác Nhận", "Hủy Bỏ");
}

static void luuSuaDocGia(TreeDocGia& rootDocGia, StateDocGia& stateDocGia) {
    xoaKhoangTrangThua(stateDocGia.editHo);
    xoaKhoangTrangThua(stateDocGia.editTen);
    loaiBoKyTuPhanTach(stateDocGia.editHo);
    loaiBoKyTuPhanTach(stateDocGia.editTen);

    if (stateDocGia.editHo[0] == '\0' || stateDocGia.editTen[0] == '\0') {
        stateDocGia.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi", "Họ đệm và Tên độc giả không được để trống hoặc chỉ chứa khoảng trắng!");
        return;
    }

    char thongBaoLoi[MAX_THONGBAOLOI] = "";
    const char* phaiStr = (stateDocGia.editPhai == 0) ? "Nam" : "Nu";
    if (hieuChinhDocGia(rootDocGia, stateDocGia.editingMaThe, stateDocGia.editHo, stateDocGia.editTen, phaiStr, stateDocGia.editTrangThai, thongBaoLoi, sizeof(thongBaoLoi))) {
        showPopup(POPUP_SUCCESS, "Thành Công", "Đã lưu thay đổi thông tin độc giả!");
        stateDocGia.dirty = true;
        stateDocGia.editingMaThe = -1;
        stateDocGia.editingField = -1;
        stateDocGia.activeInputId = -1;
        stateDocGia.phaiDropdownOpen = false;
        stateDocGia.trangThaiDropdownOpen = false;
    } else {
        stateDocGia.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi", thongBaoLoi[0] != '\0' ? thongBaoLoi : "Không thể lưu thông tin! Kiểm tra lại họ tên.");
    }
}

static void luuThemDocGia(TreeDocGia& rootDocGia, StateDocGia& stateDocGia) {
    xoaKhoangTrangThua(stateDocGia.editHo);
    xoaKhoangTrangThua(stateDocGia.editTen);
    loaiBoKyTuPhanTach(stateDocGia.editHo);
    loaiBoKyTuPhanTach(stateDocGia.editTen);

    if (stateDocGia.editHo[0] == '\0' || stateDocGia.editTen[0] == '\0') {
        stateDocGia.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi", "Họ đệm và Tên độc giả không được để trống hoặc chỉ chứa khoảng trắng!");
        return;
    }

    char thongBaoLoi[MAX_THONGBAOLOI] = "";
    int maTheMoi = -1;
    const char* phaiStr = (stateDocGia.editPhai == 0) ? "Nam" : "Nu";
    if (nhapVaoDocGia(&rootDocGia, stateDocGia.editHo, stateDocGia.editTen, phaiStr, stateDocGia.editTrangThai, &maTheMoi, thongBaoLoi, sizeof(thongBaoLoi))) {
        char msg[MAX_THONGBAOLOI];
        snprintf(msg, sizeof(msg), "Thêm độc giả thành công!\nMã thẻ mới được tự động cấp: %d", maTheMoi);
        showPopup(POPUP_SUCCESS, "Thành Công", msg);
        stateDocGia.dirty = true;
        stateDocGia.isAdding = false;
        stateDocGia.selectedMaThe = maTheMoi;
        stateDocGia.activeInputId = -1;
        stateDocGia.phaiDropdownOpen = false;
        stateDocGia.trangThaiDropdownOpen = false;
    } else {
        stateDocGia.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi", thongBaoLoi[0] != '\0' ? thongBaoLoi : "Không thể thêm độc giả! Vui lòng kiểm tra lại dữ liệu.");
    }
}

inline void renderTabDocGia(TreeDocGia& rootDocGia, StateDocGia& stateDocGia, Rectangle panelRect) {
    GuiPanel(panelRect, "QUẢN LÝ THẺ ĐỘC GIẢ");

    const char* const phaiOptions[] = { "Nam", "Nữ" };
    const char* const trangThaiOptions[] = { "Hoạt động", "Bị khóa" };
    const Color trangThaiColors[] = { C_SUCCESS, C_DANGER };

    Rectangle vungDropdownPhaiHienTai = { 0, 0, 0, 0 };
    Rectangle vungDropdownTrangThaiHienTai = { 0, 0, 0, 0 };

    // Thu thap du lieu doc gia va luu cache
    static DanhSachDocGiaTam cachedDsTam;
    if (stateDocGia.dirty || stateDocGia.lastSortMode != stateDocGia.sortMode) {
        cachedDsTam.n = 0;
        chuyenCaySangDanhSachTam(rootDocGia, &cachedDsTam);
        if (stateDocGia.sortMode == 1) {
            sapXepDanhSachTamTheoTenHo(&cachedDsTam);
        }
        stateDocGia.dirty = false;
        stateDocGia.lastSortMode = stateDocGia.sortMode;
    }
    const DanhSachDocGiaTam& dsDocGiaTam = cachedDsTam;

    bool coLocDocGia = (stateDocGia.filterMaThe[0] != '\0' || stateDocGia.filterHo[0] != '\0' ||
                        stateDocGia.filterTen[0] != '\0' || stateDocGia.filterPhai != 0 ||
                        stateDocGia.filterTrangThai != 0 || stateDocGia.filterMuon != 0);
    // Thanh cong cu
    float yThanhCongCu = 126.0f;

    // Menu chon thu tu sap xep
    DrawTextEx(fontInDam, "Thứ tự:", { panelRect.x + 20.0f, yThanhCongCu + 7.0f }, 14.5f, 1.0f, C_TEXT);
    const char* const sortOptions[] = { "Mã thẻ tăng dần", "Tên + Họ tăng dần" };
    Rectangle sortDropRect = { panelRect.x + 85.0f, yThanhCongCu, 185.0f, 32.0f };
    bool prevSortOpen = stateDocGia.sortDropdownOpen;
    GuiDropdown(sortDropRect, sortOptions, 2, stateDocGia.sortMode, stateDocGia.sortDropdownOpen);
    if (stateDocGia.sortDropdownOpen && !prevSortOpen) {
        stateDocGia.phaiDropdownOpen = false;
        stateDocGia.trangThaiDropdownOpen = false;
    }

    if (coLocDocGia) {
        if (GuiButton({ panelRect.x + 280.0f, yThanhCongCu, 82.0f, 32.0f }, "Xóa Lọc", C_PANEL_ALT, C_WARNING, 13.0f, true, 0.35f)) {
            xoaBoLocDocGia(stateDocGia);
        }
    }

    // Cac nut thao tac
    float doRongNutThem = 135.0f;
    float doRongNutSua = 90.0f;
    float doRongNutXoa = 90.0f;
    float khoangCachNut = 8.0f;
    float doRongNhomNut = doRongNutThem + khoangCachNut + doRongNutSua + khoangCachNut + doRongNutXoa;
    float xNhomNut = panelRect.x + panelRect.width - 20.0f - doRongNhomNut;

    if (GuiButton({ xNhomNut, yThanhCongCu, doRongNutThem, 32.0f }, "+ Thêm Độc Giả", C_PRIMARY, C_TEXT, 13.5f, true, 0.35f)) {
        if (!conMaTheKhaDung()) {
            showPopup(POPUP_ERROR, "Lỗi", "Hệ thống đã hết mã thẻ khả dụng (con trỏ cấp mã thẻ đã đạt giới hạn tối đa 10.000)!\nKhông thể thêm mới độc giả.");
        } else {
            stateDocGia.isAdding = true;
            stateDocGia.editingMaThe = -1;
            stateDocGia.editHo[0] = '\0';
            stateDocGia.editTen[0] = '\0';
            stateDocGia.editPhai = 0;
            stateDocGia.editTrangThai = 1;
            stateDocGia.phaiDropdownOpen = false;
            stateDocGia.trangThaiDropdownOpen = false;
            stateDocGia.activeInputId = 101;
        }
    }

    if (GuiButton({ xNhomNut + doRongNutThem + khoangCachNut, yThanhCongCu, doRongNutSua, 32.0f }, "Sửa (F2)", C_WARNING, C_TEXT, 13.5f, true, 0.35f)) {
        if (stateDocGia.selectedMaThe <= 0) {
            showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng click chọn 1 hàng độc giả trong bảng để sửa (hoặc bấm F2)!");
        } else {
            batDauSuaDocGia(rootDocGia, stateDocGia, stateDocGia.selectedMaThe);
        }
    }

    if (GuiButton({ xNhomNut + doRongNutThem + khoangCachNut + doRongNutSua + khoangCachNut, yThanhCongCu, doRongNutXoa, 32.0f }, "Xóa (Del)", C_DANGER, C_TEXT, 13.5f, true, 0.35f)) {
        thucHienXoaDocGia(rootDocGia, stateDocGia, stateDocGia.selectedMaThe);
    }

    // Bang hien thi danh sach doc gia
    float chieuRongBang = panelRect.width - 40.0f;
    float doRongCot_STT = 44.0f;
    float doRongCot_MaThe = 76.0f;
    float doRongCot_Phai = 70.0f;
    float doRongCot_TrangThai = 125.0f;
    float doRongCot_DangMuon = 110.0f;
    float tongDoRongCotCoDinh = doRongCot_STT + doRongCot_MaThe + doRongCot_Phai + doRongCot_TrangThai + doRongCot_DangMuon;
    float doRongTenCoGian = timMax(160.0f, chieuRongBang - tongDoRongCotCoDinh);
    float doRongCot_Ho = doRongTenCoGian * 0.60f;
    float doRongCot_Ten = doRongTenCoGian - doRongCot_Ho;

    float xCot_STT = panelRect.x + 20.0f;
    float xCot_MaThe = xCot_STT + doRongCot_STT;
    float xCot_Ho = xCot_MaThe + doRongCot_MaThe;
    float xCot_Ten = xCot_Ho + doRongCot_Ho;
    float xCot_Phai = xCot_Ten + doRongCot_Ten;
    float xCot_TrangThai = xCot_Phai + doRongCot_Phai;
    float xCot_DangMuon = xCot_TrangThai + doRongCot_TrangThai;

    int yBangDocGia = 175;
    DrawRectangleRounded({ panelRect.x + 20.0f, (float)yBangDocGia, chieuRongBang, 32.0f }, 0.25f, 6, C_SIDEBAR);
    DrawTextEx(fontInDam, "STT", { xCot_STT + 8.0f, (float)yBangDocGia + 7 }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(fontInDam, "Mã Thẻ", { xCot_MaThe + 6.0f, (float)yBangDocGia + 7 }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(fontInDam, "Họ & Tên Đệm", { xCot_Ho + 6.0f, (float)yBangDocGia + 7 }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(fontInDam, "Tên", { xCot_Ten + 6.0f, (float)yBangDocGia + 7 }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(fontInDam, "Phái", { xCot_Phai + 6.0f, (float)yBangDocGia + 7 }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(fontInDam, "Trạng Thái Thẻ", { xCot_TrangThai + 6.0f, (float)yBangDocGia + 7 }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(fontInDam, "Đang Mượn", { xCot_DangMuon + 6.0f, (float)yBangDocGia + 7 }, 13.5f, 1.0f, C_TEXT);

    // ------------------------------------------------------------------------
    // THANH TIM KIEM & LOC DA TRUONG (NGAY DUOI THANH TIEU DE BANG)
    // ------------------------------------------------------------------------
    float yThanhBoLoc = (float)yBangDocGia + 34.0f;
    DrawRectangleRounded({ panelRect.x + 20.0f, yThanhBoLoc, chieuRongBang, 32.0f }, 0.25f, 6, C_PANEL_ALT);
    DrawRectangleRoundedLinesEx({ panelRect.x + 20.0f, yThanhBoLoc, chieuRongBang, 32.0f }, 0.25f, 6, 1.0f, C_PANEL_BORDER);

    if (coLocDocGia) {
        if (GuiButton({ xCot_STT + 4.0f, yThanhBoLoc + 3, doRongCot_STT - 8.0f, 26.0f }, "X", C_DANGER, C_TEXT, 13.0f, true, 0.35f)) {
            xoaBoLocDocGia(stateDocGia);
        }
    } else {
        DrawTextEx(fontInDam, "Lọc:", { xCot_STT + 8.0f, yThanhBoLoc + 8 }, 13.0f, 1.0f, C_PRIMARY);
    }

    // Loc Ma The
    GuiTextInput({ xCot_MaThe, yThanhBoLoc + 3, doRongCot_MaThe - 6.0f, 26 }, stateDocGia.filterMaThe, MAX_MADOCGIA, 151, stateDocGia.activeInputId, "", true);

    // Loc Ho dem
    GuiTextInput({ xCot_Ho, yThanhBoLoc + 3, doRongCot_Ho - 6.0f, 26 }, stateDocGia.filterHo, MAX_HO, 152, stateDocGia.activeInputId, "");

    // Loc Ten
    GuiTextInput({ xCot_Ten, yThanhBoLoc + 3, doRongCot_Ten - 6.0f, 26 }, stateDocGia.filterTen, MAX_TEN, 153, stateDocGia.activeInputId, "");

    // Loc Phai
    const char* const filterPhaiOpts[] = { "Tất cả", "Nam", "Nữ" };
    Rectangle vungChonLocPhai = { xCot_Phai, yThanhBoLoc + 3, doRongCot_Phai - 4.0f, 26.0f };
    bool trangThaiMenuPhaiCu = stateDocGia.filterPhaiOpen;
    GuiDropdown(vungChonLocPhai, filterPhaiOpts, 3, stateDocGia.filterPhai, stateDocGia.filterPhaiOpen);
    if (stateDocGia.filterPhaiOpen && !trangThaiMenuPhaiCu) {
        stateDocGia.filterTrangThaiOpen = false;
        stateDocGia.filterMuonOpen = false;
        stateDocGia.sortDropdownOpen = false;
        stateDocGia.phaiDropdownOpen = false;
        stateDocGia.trangThaiDropdownOpen = false;
    }

    // Loc Trang thai the
    const char* const filterTTOpts[] = { "Tất cả", "Hoạt động", "Bị khóa" };
    Rectangle vungChonLocTrangThai = { xCot_TrangThai, yThanhBoLoc + 3, doRongCot_TrangThai - 4.0f, 26.0f };
    bool trangThaiMenuTrangThaiCu = stateDocGia.filterTrangThaiOpen;
    GuiDropdown(vungChonLocTrangThai, filterTTOpts, 3, stateDocGia.filterTrangThai, stateDocGia.filterTrangThaiOpen);
    if (stateDocGia.filterTrangThaiOpen && !trangThaiMenuTrangThaiCu) {
        stateDocGia.filterPhaiOpen = false;
        stateDocGia.filterMuonOpen = false;
        stateDocGia.sortDropdownOpen = false;
        stateDocGia.phaiDropdownOpen = false;
        stateDocGia.trangThaiDropdownOpen = false;
    }

    // Loc Dang muon
    const char* const filterMuonOpts[] = { "Tất cả", "Đang mượn", "Chưa mượn" };
    Rectangle vungChonLocMuon = { xCot_DangMuon, yThanhBoLoc + 3, doRongCot_DangMuon, 26.0f };
    bool trangThaiMenuMuonCu = stateDocGia.filterMuonOpen;
    GuiDropdown(vungChonLocMuon, filterMuonOpts, 3, stateDocGia.filterMuon, stateDocGia.filterMuonOpen);
    if (stateDocGia.filterMuonOpen && !trangThaiMenuMuonCu) {
        stateDocGia.filterPhaiOpen = false;
        stateDocGia.filterTrangThaiOpen = false;
        stateDocGia.sortDropdownOpen = false;
        stateDocGia.phaiDropdownOpen = false;
        stateDocGia.trangThaiDropdownOpen = false;
    }

    // Ap dung bo loc da truong
    static TheDocGia* dsDocGiaThoaLoc[MAX_DOCGIA];
    int soDocGiaThoaLoc = 0;
    for (int i = 0; i < dsDocGiaTam.n; ++i) {
        TheDocGia* docGia = dsDocGiaTam.nodes[i];
        if (stateDocGia.filterMaThe[0] != '\0') {
            char sMa[MAX_MADOCGIA];
            snprintf(sMa, sizeof(sMa), "%d", docGia->maThe);
            if (!chuaChuoiConKhongPhanBietHoaThuong(sMa, stateDocGia.filterMaThe)) continue;
        }
        if (stateDocGia.filterHo[0] != '\0') {
            if (!chuaChuoiConKhongPhanBietHoaThuong(docGia->ho, stateDocGia.filterHo)) continue;
        }
        if (stateDocGia.filterTen[0] != '\0') {
            if (!chuaChuoiConKhongPhanBietHoaThuong(docGia->ten, stateDocGia.filterTen)) continue;
        }
        if (stateDocGia.filterPhai == 1 && strcmp(docGia->phai, "Nam") != 0) continue;
        if (stateDocGia.filterPhai == 2 && strcmp(docGia->phai, "Nu") != 0) continue;
        if (stateDocGia.filterTrangThai == 1 && docGia->trangThai != THE_HOAT_DONG) continue;
        if (stateDocGia.filterTrangThai == 2 && docGia->trangThai != THE_KHOA) continue;
        if (stateDocGia.filterMuon != 0) {
            int soSachDangMuon = demSachDangMuonDocGia(*docGia);
            if (stateDocGia.filterMuon == 1 && soSachDangMuon == 0) continue;
            if (stateDocGia.filterMuon == 2 && soSachDangMuon > 0) continue;
        }
        dsDocGiaThoaLoc[soDocGiaThoaLoc++] = docGia;
    }

    int yHangBatDau = (int)yThanhBoLoc + 44;

    // Hang nhap lieu khi them moi
    if (stateDocGia.isAdding) {
        Rectangle vungHangThemMoi = { panelRect.x + 20, (float)yHangBatDau, chieuRongBang, 36.0f };
        DrawRectangleRounded(vungHangThemMoi, 0.25f, 6, C_PANEL_ALT);
        DrawRectangleRoundedLinesEx(vungHangThemMoi, 0.25f, 6, 1.0f, C_PRIMARY);

        DrawTextEx(fontInDam, "+", { xCot_STT + 12.0f, (float)yHangBatDau + 8 }, 16, 1.0f, C_PRIMARY);
        DrawTextEx(fontInDam, "(Tự cấp)", { xCot_MaThe + 6.0f, (float)yHangBatDau + 9 }, 13.0f, 1.0f, C_WARNING);

        // O nhap Ho dem
        GuiTextInput({ xCot_Ho, (float)yHangBatDau + 4, doRongCot_Ho - 6.0f, 28 }, stateDocGia.editHo, MAX_HO, 101, stateDocGia.activeInputId, "Họ đệm...");
        // O nhap Ten
        GuiTextInput({ xCot_Ten, (float)yHangBatDau + 4, doRongCot_Ten - 6.0f, 28 }, stateDocGia.editTen, MAX_TEN, 102, stateDocGia.activeInputId, "Tên...");

        // Dropdown Phai Nam/Nu
        vungDropdownPhaiHienTai = { xCot_Phai, (float)yHangBatDau + 4, doRongCot_Phai - 4.0f, 28.0f };
        bool prevPhaiOpen = stateDocGia.phaiDropdownOpen;
        GuiDropdown(vungDropdownPhaiHienTai, phaiOptions, 2, stateDocGia.editPhai, stateDocGia.phaiDropdownOpen);
        if (stateDocGia.phaiDropdownOpen && !prevPhaiOpen) {
            stateDocGia.trangThaiDropdownOpen = false;
            stateDocGia.sortDropdownOpen = false;
        }

        // Dropdown Trang Thai The
        vungDropdownTrangThaiHienTai = { xCot_TrangThai, (float)yHangBatDau + 4, doRongCot_TrangThai - 4.0f, 28.0f };
        int editTrangThaiIdx = (stateDocGia.editTrangThai == THE_HOAT_DONG ? 0 : 1);
        Color curTTCol = (stateDocGia.editTrangThai == THE_HOAT_DONG ? C_SUCCESS : C_DANGER);
        bool prevTTOpen = stateDocGia.trangThaiDropdownOpen;
        GuiDropdown(vungDropdownTrangThaiHienTai, trangThaiOptions, 2, editTrangThaiIdx, stateDocGia.trangThaiDropdownOpen, curTTCol);
        stateDocGia.editTrangThai = (editTrangThaiIdx == 0 ? THE_HOAT_DONG : THE_KHOA);
        if (stateDocGia.trangThaiDropdownOpen && !prevTTOpen) {
            stateDocGia.phaiDropdownOpen = false;
            stateDocGia.sortDropdownOpen = false;
        }

        float doRongNutLuuHuy = (doRongCot_DangMuon - 6.0f) / 2.0f;
        if (GuiButton({ xCot_DangMuon, (float)yHangBatDau + 4, doRongNutLuuHuy, 28 }, "Lưu", C_SUCCESS, C_TEXT, 12, true, 0.35f)) {
            luuThemDocGia(rootDocGia, stateDocGia);
        }
        if ((stateDocGia.activeInputId == 101 || stateDocGia.activeInputId == 102) && IsEnterPressed()) {
            luuThemDocGia(rootDocGia, stateDocGia);
        }
        if (GuiButton({ xCot_DangMuon + doRongNutLuuHuy + 6.0f, (float)yHangBatDau + 4, doRongNutLuuHuy, 28 }, "Hủy", C_PANEL_BORDER, C_TEXT, 12, false, 0.35f)) {
            stateDocGia.isAdding = false;
            stateDocGia.phaiDropdownOpen = false;
            stateDocGia.trangThaiDropdownOpen = false;
        }

        yHangBatDau += 40;
    }

    int tongSoTrang = (soDocGiaThoaLoc == 0) ? 1 : ((soDocGiaThoaLoc + stateDocGia.pageSize - 1) / stateDocGia.pageSize);
    if (stateDocGia.currentPage >= tongSoTrang) stateDocGia.currentPage = tongSoTrang - 1;
    if (stateDocGia.currentPage < 0) stateDocGia.currentPage = 0;

    int chiSoBatDau = stateDocGia.currentPage * stateDocGia.pageSize;
    int soHangToiDaTrenTrang = stateDocGia.isAdding ? (stateDocGia.pageSize - 1) : stateDocGia.pageSize;
    int chiSoKetThuc = timMin(chiSoBatDau + soHangToiDaTrenTrang, soDocGiaThoaLoc);

    // ========================================================================
    // DIEU HUONG BAN PHIM VA PHIM TAT CHO TAB DOC GIA
    // ========================================================================
    if (!IsUIInputBlocked() && !stateDocGia.isAdding) {
        bool ctrl = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);

        if (stateDocGia.editingMaThe != -1) {
            // Dang o che do sua dong truc tiep
            if (IsEnterPressed()) {
                luuSuaDocGia(rootDocGia, stateDocGia);
            } else if (IsKeyPressed(KEY_ESCAPE)) {
                stateDocGia.editingMaThe = -1;
                stateDocGia.activeInputId = -1;
                stateDocGia.phaiDropdownOpen = false;
                stateDocGia.trangThaiDropdownOpen = false;
            }
        } else if (stateDocGia.activeInputId == -1) {
            // Khi khong co o input nao dang focus:
            // Phim mui ten Len / Xuong: Chon dong trong bang
            if (soDocGiaThoaLoc > 0) {
                int viTriHienTai = -1;
                for (int i = 0; i < soDocGiaThoaLoc; ++i) {
                    if (dsDocGiaThoaLoc[i]->maThe == stateDocGia.selectedMaThe) {
                        viTriHienTai = i;
                        break;
                    }
                }

                if (IsKeyPressed(KEY_DOWN) || IsKeyPressedRepeat(KEY_DOWN)) {
                    if (viTriHienTai == -1) viTriHienTai = chiSoBatDau;
                    else if (viTriHienTai < soDocGiaThoaLoc - 1) viTriHienTai++;
                    stateDocGia.selectedMaThe = dsDocGiaThoaLoc[viTriHienTai]->maThe;
                    stateDocGia.currentPage = viTriHienTai / stateDocGia.pageSize;
                }
                if (IsKeyPressed(KEY_UP) || IsKeyPressedRepeat(KEY_UP)) {
                    if (viTriHienTai == -1) viTriHienTai = chiSoKetThuc - 1;
                    else if (viTriHienTai > 0) viTriHienTai--;
                    stateDocGia.selectedMaThe = dsDocGiaThoaLoc[viTriHienTai]->maThe;
                    stateDocGia.currentPage = viTriHienTai / stateDocGia.pageSize;
                }
                if (IsKeyPressed(KEY_HOME)) {
                    viTriHienTai = chiSoBatDau;
                    if (viTriHienTai < soDocGiaThoaLoc) stateDocGia.selectedMaThe = dsDocGiaThoaLoc[viTriHienTai]->maThe;
                }
                if (IsKeyPressed(KEY_END)) {
                    viTriHienTai = chiSoKetThuc - 1;
                    if (viTriHienTai >= 0 && viTriHienTai < soDocGiaThoaLoc) stateDocGia.selectedMaThe = dsDocGiaThoaLoc[viTriHienTai]->maThe;
                }
                // Left / Right hoac PageUp / PageDown chuyen trang
                if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_PAGE_UP)) {
                    if (stateDocGia.currentPage > 0) {
                        stateDocGia.currentPage--;
                        int viTriMoi = stateDocGia.currentPage * stateDocGia.pageSize;
                        if (viTriMoi < soDocGiaThoaLoc) stateDocGia.selectedMaThe = dsDocGiaThoaLoc[viTriMoi]->maThe;
                    }
                }
                if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_PAGE_DOWN)) {
                    if (stateDocGia.currentPage < tongSoTrang - 1) {
                        stateDocGia.currentPage++;
                        int viTriMoi = stateDocGia.currentPage * stateDocGia.pageSize;
                        if (viTriMoi < soDocGiaThoaLoc) stateDocGia.selectedMaThe = dsDocGiaThoaLoc[viTriMoi]->maThe;
                    }
                }
            }

            // Enter hoac F2 hoac Ctrl + E: Bat dau sua doc gia dang chon
            if (IsEnterPressed() || IsKeyPressed(KEY_F2) || (ctrl && IsKeyPressed(KEY_E))) {
                if (stateDocGia.selectedMaThe > 0) batDauSuaDocGia(rootDocGia, stateDocGia, stateDocGia.selectedMaThe);
                else showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng chọn 1 hàng độc giả trong bảng rồi bấm Enter hoặc F2 để sửa!");
            }

            // Delete hoac Ctrl + D: Xoa doc gia dang chon
            if (IsKeyPressed(KEY_DELETE) || (ctrl && IsKeyPressed(KEY_D))) {
                if (stateDocGia.selectedMaThe > 0) thucHienXoaDocGia(rootDocGia, stateDocGia, stateDocGia.selectedMaThe);
                else showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng chọn 1 hàng độc giả trong bảng rồi bấm Delete để xóa!");
            }

            // Ctrl + N hoac Insert: Mo form them moi doc gia
            if ((ctrl && IsKeyPressed(KEY_N)) || IsKeyPressed(KEY_INSERT)) {
                if (!conMaTheKhaDung()) {
                    showPopup(POPUP_ERROR, "Lỗi", "Hệ thống đã hết mã thẻ khả dụng (con trỏ cấp mã thẻ đã đạt giới hạn tối đa 10.000)!\nKhông thể thêm mới độc giả.");
                } else {
                    stateDocGia.isAdding = true;
                    stateDocGia.editingMaThe = -1;
                    stateDocGia.editHo[0] = '\0';
                    stateDocGia.editTen[0] = '\0';
                    stateDocGia.editPhai = 0;
                    stateDocGia.editTrangThai = 1;
                    stateDocGia.activeInputId = 101;
                }
            }

            // Ctrl + F: Focus nhanh vao bo loc
            if (ctrl && IsKeyPressed(KEY_F)) {
                stateDocGia.activeInputId = 151; // Loc ma the
            }

            // F5 hoac Ctrl + R: Reset bo loc
            if (IsKeyPressed(KEY_F5) || (ctrl && IsKeyPressed(KEY_R))) {
                xoaBoLocDocGia(stateDocGia);
            }
        }
    }

    for (int i = chiSoBatDau; i < chiSoKetThuc; ++i) {
        int yHang = yHangBatDau + (i - chiSoBatDau) * 34;
        Rectangle vungHang = { panelRect.x + 20, (float)yHang, chieuRongBang, 32.0f };

        TheDocGia* docGiaHienTai = dsDocGiaThoaLoc[i];
        bool hangNayDangSua = (docGiaHienTai->maThe == stateDocGia.editingMaThe);
        bool hangNayDangChon = (docGiaHienTai->maThe == stateDocGia.selectedMaThe);

        Vector2 toaDoChuot = GetMousePosition();
        bool chuotTrenHang = !IsUIInputBlocked() && (toaDoChuot.y >= (float)yHang && toaDoChuot.y < (float)yHang + 34.0f && toaDoChuot.x >= panelRect.x + 20 && toaDoChuot.x < panelRect.x + panelRect.width - 20);

        Color bg = hangNayDangSua ? C_SELECTED_BG : (hangNayDangChon ? C_SELECTED_BG : (((i - chiSoBatDau) % 2) ? C_PANEL_ALT : C_PANEL));
        if (chuotTrenHang && !hangNayDangChon && !hangNayDangSua) {
            bg = GetRowHoverBg(bg);
        }

        bool coMenuThaXuongDangMo = stateDocGia.phaiDropdownOpen || stateDocGia.trangThaiDropdownOpen || stateDocGia.sortDropdownOpen ||
                                    stateDocGia.filterPhaiOpen || stateDocGia.filterTrangThaiOpen || stateDocGia.filterMuonOpen;
        int oCotDangChon = 0;
        if (toaDoChuot.x < xCot_MaThe) oCotDangChon = 0;
        else if (toaDoChuot.x < xCot_Ho) oCotDangChon = 0;
        else if (toaDoChuot.x < xCot_Ten) oCotDangChon = 1;
        else if (toaDoChuot.x < xCot_Phai) oCotDangChon = 2;
        else if (toaDoChuot.x < xCot_TrangThai) oCotDangChon = 3;
        else if (toaDoChuot.x < xCot_DangMuon) oCotDangChon = 4;
        else oCotDangChon = 5;

        if (!IsUIInputBlocked() && chuotTrenHang && IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
            menuNguCanh.open = true;
            menuNguCanh.position = toaDoChuot;
            khoaNhapLieuModal = true;
            stateDocGia.contextTargetMaThe = docGiaHienTai->maThe;
            stateDocGia.contextTargetField = oCotDangChon;
            stateDocGia.selectedMaThe = docGiaHienTai->maThe;
        }
        if (!IsUIInputBlocked() && chuotTrenHang && !coMenuThaXuongDangMo && !hangNayDangSua &&
            IsMouseClickAvailable(MOUSE_BUTTON_LEFT)) {
            ConsumeMouseClick(MOUSE_BUTTON_LEFT);
            bool doubleClick = IsDoubleClickTarget(1000000 + docGiaHienTai->maThe);
            stateDocGia.selectedMaThe = docGiaHienTai->maThe;
            stateDocGia.activeInputId = -1;
            if (doubleClick) {
                int cotCanChinhSua = (oCotDangChon >= 1 && oCotDangChon <= 4) ? oCotDangChon : 1;
                batDauSuaDocGia(rootDocGia, stateDocGia, docGiaHienTai->maThe);
                stateDocGia.editingField = cotCanChinhSua;
                if (cotCanChinhSua == 1) stateDocGia.activeInputId = 201;
                else if (cotCanChinhSua == 2) stateDocGia.activeInputId = 202;
                else if (cotCanChinhSua == 3) stateDocGia.phaiDropdownOpen = true;
                else stateDocGia.trangThaiDropdownOpen = true;
            }
        }

        DrawRectangleRounded(vungHang, 0.25f, 6, bg);
        if (hangNayDangChon && !hangNayDangSua) {
            DrawRectangleRoundedLinesEx(vungHang, 0.25f, 6, 1.0f, C_SELECTED_BORDER);
        }

        char buf[32];
        snprintf(buf, sizeof(buf), "%d", i + 1);
        DrawTextEx(fontInDam, buf, { xCot_STT + 8.0f, (float)yHang + 7 }, 13.5f, 1.0f, C_TEXT);

        snprintf(buf, sizeof(buf), "%d", docGiaHienTai->maThe);
        DrawTextEx(fontInDam, buf, { xCot_MaThe + 6.0f, (float)yHang + 7 }, 14, 1.0f, C_PRIMARY);

        // Che do chinh sua
        if (hangNayDangSua) {
            bool dangSuaHo = (stateDocGia.editingField == -1 || stateDocGia.editingField == 1);
            bool dangSuaTen = (stateDocGia.editingField == -1 || stateDocGia.editingField == 2);
            bool dangSuaPhai = (stateDocGia.editingField == -1 || stateDocGia.editingField == 3);
            bool dangSuaTrangThai = (stateDocGia.editingField == -1 || stateDocGia.editingField == 4);

            if (dangSuaHo) GuiTextInput({ xCot_Ho, (float)yHang + 3, doRongCot_Ho - 6.0f, 26 }, stateDocGia.editHo, MAX_HO, 201, stateDocGia.activeInputId, "Họ đệm...");
            else {
                char shortHo[64];
                catNganChuoiUTF8(docGiaHienTai->ho, shortHo, sizeof(shortHo), fontInDam, 13.5f, doRongCot_Ho - 10.0f);
                DrawTextEx(fontInDam, shortHo, { xCot_Ho + 6.0f, (float)yHang + 7 }, 13.5f, 1.0f, C_TEXT);
            }
            if (dangSuaTen) GuiTextInput({ xCot_Ten, (float)yHang + 3, doRongCot_Ten - 6.0f, 26 }, stateDocGia.editTen, MAX_TEN, 202, stateDocGia.activeInputId, "Tên...");
            else {
                char shortTen[32];
                catNganChuoiUTF8(docGiaHienTai->ten, shortTen, sizeof(shortTen), fontInDam, 13.5f, doRongCot_Ten - 10.0f);
                DrawTextEx(fontInDam, shortTen, { xCot_Ten + 6.0f, (float)yHang + 7 }, 13.5f, 1.0f, C_TEXT);
            }

            if (dangSuaPhai) {
                vungDropdownPhaiHienTai = { xCot_Phai, (float)yHang + 3, doRongCot_Phai - 4.0f, 26.0f };
                bool prevPhaiOpen = stateDocGia.phaiDropdownOpen;
                GuiDropdown(vungDropdownPhaiHienTai, phaiOptions, 2, stateDocGia.editPhai, stateDocGia.phaiDropdownOpen);
                if (stateDocGia.phaiDropdownOpen && !prevPhaiOpen) {
                    stateDocGia.trangThaiDropdownOpen = false;
                    stateDocGia.sortDropdownOpen = false;
                }
            } else DrawTextEx(fontInDam, strcmp(docGiaHienTai->phai, "Nu") == 0 ? "Nữ" : "Nam", { xCot_Phai + 6.0f, (float)yHang + 7 }, 13.5f, 1.0f, C_TEXT);

            if (dangSuaTrangThai) {
                vungDropdownTrangThaiHienTai = { xCot_TrangThai, (float)yHang + 3, doRongCot_TrangThai - 4.0f, 26.0f };
                int editTrangThaiIdx = (stateDocGia.editTrangThai == THE_HOAT_DONG ? 0 : 1);
                Color curTTCol = (stateDocGia.editTrangThai == THE_HOAT_DONG ? C_SUCCESS : C_DANGER);
                bool prevTTOpen = stateDocGia.trangThaiDropdownOpen;
                GuiDropdown(vungDropdownTrangThaiHienTai, trangThaiOptions, 2, editTrangThaiIdx, stateDocGia.trangThaiDropdownOpen, curTTCol);
                stateDocGia.editTrangThai = (editTrangThaiIdx == 0 ? THE_HOAT_DONG : THE_KHOA);
                if (stateDocGia.trangThaiDropdownOpen && !prevTTOpen) {
                    stateDocGia.phaiDropdownOpen = false;
                    stateDocGia.sortDropdownOpen = false;
                }
            } else {
                Rectangle vungHuyHieuTrangThai = { xCot_TrangThai + 2.0f, (float)yHang + 4.0f, timMin(doRongCot_TrangThai - 8.0f, 96.0f), 24.0f };
                GuiStatusPill(vungHuyHieuTrangThai, docGiaHienTai->trangThai == THE_HOAT_DONG ? "Hoạt động" : "Bị khóa",
                              docGiaHienTai->trangThai == THE_HOAT_DONG ? PILL_SUCCESS : PILL_DANGER, 12.0f, true);
            }

            float doRongNutLuuHuy = (doRongCot_DangMuon - 6.0f) / 2.0f;
            if (GuiButton({ xCot_DangMuon, (float)yHang + 3, doRongNutLuuHuy, 26 }, "Lưu", C_SUCCESS, C_TEXT, 12, true, 0.35f)) {
                luuSuaDocGia(rootDocGia, stateDocGia);
            }
            if ((stateDocGia.activeInputId == 201 || stateDocGia.activeInputId == 202) && IsEnterPressed()) {
                luuSuaDocGia(rootDocGia, stateDocGia);
            }
            if (GuiButton({ xCot_DangMuon + doRongNutLuuHuy + 6.0f, (float)yHang + 3, doRongNutLuuHuy, 26 }, "Hủy", C_PANEL_BORDER, C_TEXT, 12, false, 0.35f)) {
                stateDocGia.editingMaThe = -1;
                stateDocGia.activeInputId = -1;
                stateDocGia.phaiDropdownOpen = false;
                stateDocGia.trangThaiDropdownOpen = false;
            }
        } else {
            // Hien thi du lieu dong
            char shortHo[64];
            catNganChuoiUTF8(docGiaHienTai->ho, shortHo, sizeof(shortHo), fontInDam, 13.5f, doRongCot_Ho - 10.0f);
            DrawTextEx(fontInDam, shortHo, { xCot_Ho + 6.0f, (float)yHang + 7 }, 13.5f, 1.0f, C_TEXT);

            char shortTen[32];
            catNganChuoiUTF8(docGiaHienTai->ten, shortTen, sizeof(shortTen), fontInDam, 13.5f, doRongCot_Ten - 10.0f);
            DrawTextEx(fontInDam, shortTen, { xCot_Ten + 6.0f, (float)yHang + 7 }, 13.5f, 1.0f, C_TEXT);

            DrawTextEx(fontInDam, strcmp(docGiaHienTai->phai, "Nu") == 0 ? "Nữ" : "Nam", { xCot_Phai + 6.0f, (float)yHang + 7 }, 13.5f, 1.0f, C_TEXT);

            if (docGiaHienTai->trangThai == THE_HOAT_DONG) {
                Rectangle vungHuyHieuTrangThai = { xCot_TrangThai + 2.0f, (float)yHang + 4.0f, timMin(doRongCot_TrangThai - 8.0f, 96.0f), 24.0f };
                GuiStatusPill(vungHuyHieuTrangThai, "Hoạt động", PILL_SUCCESS, 12.0f, true);
            } else {
                Rectangle vungHuyHieuTrangThai = { xCot_TrangThai + 2.0f, (float)yHang + 4.0f, timMin(doRongCot_TrangThai - 8.0f, 88.0f), 24.0f };
                GuiStatusPill(vungHuyHieuTrangThai, "Bị khóa", PILL_DANGER, 12.0f, true);
            }

            int soLuongDangMuon = demSachDangMuonDocGia(*docGiaHienTai);
            snprintf(buf, sizeof(buf), "%d / 3 cuốn", soLuongDangMuon);
            StatusPillType kieuHuyHieuSoLuong = (soLuongDangMuon >= 3) ? PILL_DANGER : ((soLuongDangMuon > 0) ? PILL_PRIMARY : PILL_MUTED);
            Rectangle vungHuyHieuSoLuong = { xCot_DangMuon + 2.0f, (float)yHang + 4.0f, timMin(doRongCot_DangMuon - 8.0f, 88.0f), 24.0f };
            GuiStatusPill(vungHuyHieuSoLuong, buf, kieuHuyHieuSoLuong, 12.0f, false);
        }
    }

    if (menuNguCanh.open && stateDocGia.contextTargetMaThe > 0) {
        const char* menuItems[3] = { "Sao chép", "Sửa", "Xóa độc giả" };
        bool coTheChinhSua = (stateDocGia.contextTargetField >= 1 && stateDocGia.contextTargetField <= 4);
        int soLuongMucMenu = coTheChinhSua ? 3 : 2;
        if (!coTheChinhSua) menuItems[1] = "Xóa độc giả";
        int mucMenuDaChon = RenderContextMenu(menuItems, soLuongMucMenu);
        if (mucMenuDaChon >= 0 || mucMenuDaChon == -2) {
            menuNguCanh.open = false;
            khoaNhapLieuModal = true;
        }
        if (mucMenuDaChon == 0) {
            TheDocGia thongTinDocGia;
            if (timThongTinDocGia(rootDocGia, stateDocGia.contextTargetMaThe, thongTinDocGia)) {
                char value[128] = "";
                switch (stateDocGia.contextTargetField) {
                    case 0: snprintf(value, sizeof(value), "%d", thongTinDocGia.maThe); break;
                    case 1: saoChepChuoi(value, thongTinDocGia.ho, sizeof(value)); break;
                    case 2: saoChepChuoi(value, thongTinDocGia.ten, sizeof(value)); break;
                    case 3: saoChepChuoi(value, strcmp(thongTinDocGia.phai, "Nu") == 0 ? "Nữ" : "Nam", sizeof(value)); break;
                    case 4: saoChepChuoi(value, thongTinDocGia.trangThai == THE_HOAT_DONG ? "Hoạt động" : "Bị khóa", sizeof(value)); break;
                    case 5: snprintf(value, sizeof(value), "%d / 3 cuốn", demSachDangMuonDocGia(thongTinDocGia)); break;
                }
                SetClipboardText(value);
                char toastMsg[256];
                snprintf(toastMsg, sizeof(toastMsg), "Đã sao chép: \"%s\"", value);
                ShowToast(toastMsg, POPUP_SUCCESS, 1.8f);
            }
        } else if (mucMenuDaChon == 1 && !coTheChinhSua) {
            thucHienXoaDocGia(rootDocGia, stateDocGia, stateDocGia.contextTargetMaThe);
        } else if (mucMenuDaChon == 1 && coTheChinhSua) {
            stateDocGia.selectedMaThe = stateDocGia.contextTargetMaThe;
            batDauSuaDocGia(rootDocGia, stateDocGia, stateDocGia.contextTargetMaThe);
            stateDocGia.editingField = stateDocGia.contextTargetField;
            if (stateDocGia.contextTargetField == 1) stateDocGia.activeInputId = 201;
            else if (stateDocGia.contextTargetField == 2) stateDocGia.activeInputId = 202;
            else if (stateDocGia.contextTargetField == 3) stateDocGia.phaiDropdownOpen = true;
            else if (stateDocGia.contextTargetField == 4) stateDocGia.trangThaiDropdownOpen = true;
        } else if (mucMenuDaChon == 2) {
            thucHienXoaDocGia(rootDocGia, stateDocGia, stateDocGia.contextTargetMaThe);
        }
    }

    if (soDocGiaThoaLoc == 0 && !stateDocGia.isAdding) {
        float yTheTrong = (float)yHangBatDau + 18.0f;
        float chieuCaoTheTrong = 100.0f;
        Rectangle vungTheTrong = { panelRect.x + 20.0f, yTheTrong, chieuRongBang, chieuCaoTheTrong };
        DrawRectangleRounded(vungTheTrong, 0.12f, 6, C_PANEL_ALT);
        DrawRectangleRoundedLinesEx(vungTheTrong, 0.12f, 6, 1.0f, C_PANEL_BORDER);

        if (dsDocGiaTam.n == 0) {
            const char* title = "Hệ thống thư viện hiện chưa có thẻ độc giả nào.";
            const char* sub = "Nhấn nút '+ Thêm Độc Giả' ở trên (hoặc bấm Ctrl+N / Insert) để tạo thẻ mới.";
            Vector2 tSz = MeasureTextEx(fontInDam, title, 15.0f, 1.0f);
            Vector2 sSz = MeasureTextEx(fontMacDinh, sub, 13.5f, 1.0f);
            DrawTextEx(fontInDam, title, { vungTheTrong.x + (vungTheTrong.width - tSz.x) / 2.0f, vungTheTrong.y + 26.0f }, 15.0f, 1.0f, C_TEXT);
            DrawTextEx(fontMacDinh, sub, { vungTheTrong.x + (vungTheTrong.width - sSz.x) / 2.0f, vungTheTrong.y + 54.0f }, 13.5f, 1.0f, C_MUTED);
        } else {
            const char* title = "Không tìm thấy thẻ độc giả nào phù hợp với bộ lọc hiện tại.";
            const char* sub = "Thử thay đổi điều kiện lọc hoặc nhấn phím F5 (Ctrl+R) / nút 'Xóa Lọc' để xem lại toàn bộ danh sách.";
            Vector2 tSz = MeasureTextEx(fontInDam, title, 15.0f, 1.0f);
            Vector2 sSz = MeasureTextEx(fontMacDinh, sub, 13.5f, 1.0f);
            DrawTextEx(fontInDam, title, { vungTheTrong.x + (vungTheTrong.width - tSz.x) / 2.0f, vungTheTrong.y + 26.0f }, 15.0f, 1.0f, C_TEXT);
            DrawTextEx(fontMacDinh, sub, { vungTheTrong.x + (vungTheTrong.width - sSz.x) / 2.0f, vungTheTrong.y + 54.0f }, 13.5f, 1.0f, C_MUTED);
        }
    }

    // Phan trang
    char chuoiPhanTrang[64];
    if (coLocDocGia) {
        snprintf(chuoiPhanTrang, sizeof(chuoiPhanTrang), "Trang %d / %d (Khớp: %d / Tổng: %d độc giả)",
                 stateDocGia.currentPage + 1, tongSoTrang, soDocGiaThoaLoc, dsDocGiaTam.n);
    } else {
        snprintf(chuoiPhanTrang, sizeof(chuoiPhanTrang), "Trang %d / %d (Tổng: %d độc giả)",
                 stateDocGia.currentPage + 1, tongSoTrang, dsDocGiaTam.n);
    }
    Vector2 kichThuocChuoiPhanTrang = MeasureTextEx(fontInDam, chuoiPhanTrang, 14.0f, 1.0f);
    DrawTextEx(fontInDam, chuoiPhanTrang, { panelRect.x + (panelRect.width - kichThuocChuoiPhanTrang.x) / 2.0f, panelRect.y + panelRect.height - 35 }, 14.0f, 1.0f, C_TEXT);

    bool voHieuHoaNutTruoc = (stateDocGia.currentPage <= 0);
    bool voHieuHoaNutSau = (stateDocGia.currentPage >= tongSoTrang - 1);

    if (GuiButton({ panelRect.x + 20.0f, panelRect.y + panelRect.height - 42.0f, 95.0f, 30.0f }, "< Trước", C_PANEL_ALT, C_TEXT, 13, false, 0.35f, voHieuHoaNutTruoc)) {
        if (stateDocGia.currentPage > 0) {
            stateDocGia.currentPage--;
            stateDocGia.phaiDropdownOpen = false;
            stateDocGia.trangThaiDropdownOpen = false;
        }
    }
    if (GuiButton({ panelRect.x + panelRect.width - 115.0f, panelRect.y + panelRect.height - 42.0f, 95.0f, 30.0f }, "Sau >", C_PANEL_ALT, C_TEXT, 13, false, 0.35f, voHieuHoaNutSau)) {
        if (stateDocGia.currentPage < tongSoTrang - 1) {
            stateDocGia.currentPage++;
            stateDocGia.phaiDropdownOpen = false;
            stateDocGia.trangThaiDropdownOpen = false;
        }
    }

    // Menu tha xuong (Dropdown Overlay)
    GuiDropdownOverlay(sortDropRect, sortOptions, 2, stateDocGia.sortMode, stateDocGia.sortDropdownOpen);
    GuiDropdownOverlay(vungChonLocPhai, filterPhaiOpts, 3, stateDocGia.filterPhai, stateDocGia.filterPhaiOpen);
    GuiDropdownOverlay(vungChonLocTrangThai, filterTTOpts, 3, stateDocGia.filterTrangThai, stateDocGia.filterTrangThaiOpen);
    GuiDropdownOverlay(vungChonLocMuon, filterMuonOpts, 3, stateDocGia.filterMuon, stateDocGia.filterMuonOpen);

    if (vungDropdownPhaiHienTai.width > 0) {
        GuiDropdownOverlay(vungDropdownPhaiHienTai, phaiOptions, 2, stateDocGia.editPhai, stateDocGia.phaiDropdownOpen);
    }
    if (vungDropdownTrangThaiHienTai.width > 0) {
        int editTrangThaiIdx = (stateDocGia.editTrangThai == THE_HOAT_DONG ? 0 : 1);
        int prevIdx = editTrangThaiIdx;
        GuiDropdownOverlay(vungDropdownTrangThaiHienTai, trangThaiOptions, 2, editTrangThaiIdx, stateDocGia.trangThaiDropdownOpen, trangThaiColors);
        if (editTrangThaiIdx != prevIdx) {
            stateDocGia.editTrangThai = (editTrangThaiIdx == 0 ? THE_HOAT_DONG : THE_KHOA);
        }
    }
}

#endif // UI_TAB_DOCGIA_H
