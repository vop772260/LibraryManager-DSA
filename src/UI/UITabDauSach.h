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

struct ContextXoaDauSach {
    DanhSachDauSach* pDs;
    StateDauSach* pState;
    char isbn[MAX_ISBN];
};

static void thucHienXacNhanXoaDauSach(ContextXoaDauSach* ctx) {
    ctx->pState->showDMSModal = false;
    ctx->pState->selectedIdx = -1;
    ctx->pState->editingISBN[0] = '\0';
    ctx->pState->dirty = true;
    char thongBaoLoi[MAX_THONGBAOLOI] = "";
    if (xoaDauSach(*ctx->pDs, ctx->isbn, thongBaoLoi, sizeof(thongBaoLoi))) {
        showPopup(POPUP_SUCCESS, "Thành Công", "Đã xóa vĩnh viễn đầu sách và toàn bộ danh mục sách liên kết!");
    } else {
        showPopup(POPUP_ERROR, "Lỗi",
                  thongBaoLoi[0] != '\0' ? thongBaoLoi : "Không thể xóa đầu sách này!");
    }
}

struct ContextThanhLySach {
    DanhSachDauSach* pDs;
    StateDauSach* pState;
    char maSach[MAX_MASACH];
};

static void thucHienXacNhanThanhLy(ContextThanhLySach* ctx) {
    ctx->pState->dirty = true;
    char thongBaoLoi[MAX_THONGBAOLOI] = "";
    if (thanhLySachTheoMa(*ctx->pDs, ctx->maSach, thongBaoLoi, sizeof(thongBaoLoi))) {
        showPopup(POPUP_SUCCESS, "Thành Công", "Cuốn sách đã chuyển vĩnh viễn sang trạng thái ĐÃ THANH LÝ!");
    } else {
        showPopup(POPUP_ERROR, "Lỗi", thongBaoLoi[0] != '\0' ? thongBaoLoi : "Không thể thanh lý cuốn sách này!");
    }
}

static void xoaBoLocDauSach(StateDauSach& stDS) {
    stDS.filterISBN[0] = '\0';
    stDS.filterTenSach[0] = '\0';
    stDS.filterTheLoai[0] = '\0';
    stDS.filterTacGia[0] = '\0';
    stDS.filterNamXB[0] = '\0';
    stDS.filterSoTrang[0] = '\0';
    stDS.filterTinhTrang = 0;
    stDS.currentPage = 0;
}

static void batDauSuaDauSach(DauSach* danhSachHienThi[], int countHienThi, StateDauSach& stDS, int idx) {
    if (idx >= 0 && idx < countHienThi) {
        DauSach* sel = danhSachHienThi[idx];
        stDS.editingField = -1;
        saoChepChuoi(stDS.editingISBN, sel->ISBN, MAX_ISBN);
        saoChepChuoi(stDS.editTenSach, sel->tenSach, MAX_TENSACH);
        saoChepChuoi(stDS.editTheLoai, sel->theLoai, MAX_THELOAI);
        saoChepChuoi(stDS.editTacGia, sel->tacGia, MAX_TACGIA);
        snprintf(stDS.editNamXB, sizeof(stDS.editNamXB), "%d", sel->namXuatBan);
        snprintf(stDS.editSoTrang, sizeof(stDS.editSoTrang), "%d", sel->soTrang);
        stDS.isAdding = false;
        stDS.activeInputId = 501;
    }
}

static void thucHienXoaDauSach(TreeDocGia& rootDocGia, DanhSachDauSach& dsDauSach, DauSach* danhSachHienThi[], int countHienThi, StateDauSach& stDS, int idx) {
    if (idx < 0 || idx >= countHienThi) {
        showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng click chọn 1 đầu sách trong bảng để xóa (hoặc bấm phím Delete)!");
        return;
    }
    DauSach* sel = danhSachHienThi[idx];
    if (sel == nullptr) return;

    char thongBaoLoi[MAX_THONGBAOLOI] = "";
    if (!coTheXoaDauSach(dsDauSach, sel->ISBN, thongBaoLoi, sizeof(thongBaoLoi))) {
        showPopup(POPUP_ERROR, "Lỗi", thongBaoLoi[0] != '\0' ? thongBaoLoi : "Không thể xóa đầu sách này!");
        return;
    }

    if (kiemTraDauSachCoTrongLichSu(rootDocGia, sel->ISBN)) {
        showPopup(POPUP_ERROR, "Lỗi",
                  "Không thể xóa đầu sách này!\n"
                  "Nguyên nhân: Các cuốn sách thuộc đầu sách này đã từng phát sinh lịch sử mượn trả trong hệ thống.\n"
                  "Quy định: Để bảo toàn lịch sử giao dịch độc giả, không được xóa đầu sách đã có lịch sử.");
        return;
    }

    int totalCopies = demSoLuongBanSao(sel);

    char msg[512];
    snprintf(msg, sizeof(msg),
             "Bạn có chắc chắn muốn xóa Đầu Sách này khỏi thư viện?\n"
             "• ISBN: %s\n"
             "• Tên sách: %s\n"
             "• Tác giả: %s   |   Thể loại: %s\n"
             "• Tổng số bản sao trong kho: %d cuốn",
             sel->ISBN, sel->tenSach, sel->tacGia, sel->theLoai, totalCopies);

    ContextXoaDauSach ctx;
    ctx.pDs = &dsDauSach;
    ctx.pState = &stDS;
    saoChepChuoi(ctx.isbn, sel->ISBN, sizeof(ctx.isbn));

    showConfirmDanger("Cảnh Báo", msg, thucHienXacNhanXoaDauSach, ctx, "Xác Nhận", "Hủy Bỏ");
}

static void luuSuaDauSach(DanhSachDauSach& dsDauSach, StateDauSach& stDS) {
    int namHT = layNamHienTai();
    char trimmedNam[32];
    saoChepChuoi(trimmedNam, stDS.editNamXB, sizeof(trimmedNam));
    xoaKhoangTrangDauCuoi(trimmedNam);
    bool laSo = (trimmedNam[0] != '\0');
    for (int i = 0; trimmedNam[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)trimmedNam[i])) { laSo = false; break; }
    }
    if (laSo && std::atoi(trimmedNam) > namHT) {
        char tmp[16];
        snprintf(tmp, sizeof(tmp), "%d", namHT);
        saoChepChuoi(stDS.editNamXB, tmp, sizeof(stDS.editNamXB));
        char warnMsg[MAX_THONGBAOLOI];
        snprintf(warnMsg, sizeof(warnMsg),
                 "Năm xuất bản không được lớn hơn năm hiện tại (%d)!\nHệ thống đã tự động điều chỉnh về năm %d.",
                 namHT, namHT);
        stDS.activeInputId = -1;
        showPopup(POPUP_WARNING, "Cảnh Báo", warnMsg);
        return;
    }

    int nxb = 0;
    if (!laNamXBHopLe(stDS.editNamXB, nxb)) {
        stDS.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi",
                  "Năm xuất bản không hợp lệ!\nNăm XB phải là số nguyên dương từ năm 1000 đến năm hiện tại.");
        return;
    }

    int trang = 0;
    if (!laSoTrangHopLe(stDS.editSoTrang, trang)) {
        stDS.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi",
                  "Số trang không hợp lệ!\nSố trang phải là số nguyên dương lớn hơn 0 (không chứa chữ).");
        return;
    }

    char thongBaoLoi[MAX_THONGBAOLOI] = "";
    if (hieuChinhDauSach(dsDauSach, stDS.editingISBN, stDS.editTenSach, trang, stDS.editTacGia, nxb, stDS.editTheLoai, thongBaoLoi, sizeof(thongBaoLoi))) {
        showPopup(POPUP_SUCCESS, "Thành Công", "Đã lưu thay đổi thông tin đầu sách!");
        stDS.dirty = true;
        stDS.editingISBN[0] = '\0';
        stDS.editingField = -1;
        stDS.activeInputId = -1;
    } else {
        stDS.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi", thongBaoLoi[0] != '\0' ? thongBaoLoi : "Không thể lưu thông tin! Vui lòng kiểm tra lại thông tin nhập.");
    }
}

static void luuThemDauSach(DanhSachDauSach& dsDauSach, StateDauSach& stDS) {
    int namHT = layNamHienTai();
    char trimmedNam[32];
    saoChepChuoi(trimmedNam, stDS.addNamXB, sizeof(trimmedNam));
    xoaKhoangTrangDauCuoi(trimmedNam);
    bool laSo = (trimmedNam[0] != '\0');
    for (int i = 0; trimmedNam[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)trimmedNam[i])) { laSo = false; break; }
    }
    if (laSo && std::atoi(trimmedNam) > namHT) {
        char tmp[16];
        snprintf(tmp, sizeof(tmp), "%d", namHT);
        saoChepChuoi(stDS.addNamXB, tmp, sizeof(stDS.addNamXB));
        char warnMsg[MAX_THONGBAOLOI];
        snprintf(warnMsg, sizeof(warnMsg),
                 "Năm xuất bản không được lớn hơn năm hiện tại (%d)!\nHệ thống đã tự động điều chỉnh về năm %d.",
                 namHT, namHT);
        stDS.activeInputId = -1;
        showPopup(POPUP_WARNING, "Cảnh Báo", warnMsg);
        return;
    }

    int nxb = 0;
    if (!laNamXBHopLe(stDS.addNamXB, nxb)) {
        stDS.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi",
                  "Năm xuất bản không hợp lệ!\nNăm XB phải là số nguyên dương từ năm 1000 đến năm hiện tại.");
        return;
    }

    int trang = 0;
    if (!laSoTrangHopLe(stDS.addSoTrang, trang)) {
        stDS.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi",
                  "Số trang không hợp lệ!\nSố trang phải là số nguyên dương lớn hơn 0 (không chứa chữ).");
        return;
    }

    int sl = 0;
    if (stDS.addSoLuong[0] != '\0' && !laSoLuongKhoiTaoHopLe(stDS.addSoLuong, sl)) {
        stDS.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi",
                  "Số lượng sách khởi tạo không hợp lệ!\nSố lượng phải là chữ số từ 0 đến 100.");
        return;
    }

    char thongBaoLoi[MAX_THONGBAOLOI] = "";
    if (themDauSach(dsDauSach, stDS.addISBN, stDS.addTenSach, trang, stDS.addTacGia, nxb, stDS.addTheLoai, sl, stDS.addViTri, thongBaoLoi, sizeof(thongBaoLoi))) {
        char msg[MAX_THONGBAOLOI];
        if (sl > 0) {
            snprintf(msg, sizeof(msg), "Đã thêm đầu sách mới thành công kèm %d bản in trong kho!", sl);
        } else {
            snprintf(msg, sizeof(msg), "Đã thêm đầu sách mới thành công (hiện có 0 cuốn)!\nNhấp đúp vào dòng đầu sách để mở Danh Mục Sách và thêm bản in.");
        }
        showPopup(POPUP_SUCCESS, "Thành Công", msg);
        stDS.dirty = true;
        stDS.isAdding = false;
        stDS.activeInputId = -1;
        stDS.addISBN[0] = '\0';
        stDS.addTenSach[0] = '\0';
        stDS.addTheLoai[0] = '\0';
        stDS.addTacGia[0] = '\0';
        stDS.addNamXB[0] = '\0';
        stDS.addSoTrang[0] = '\0';
    } else {
        stDS.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi",
                  thongBaoLoi[0] != '\0' ? thongBaoLoi : "Không thể thêm đầu sách!\nVui lòng kiểm tra lại thông tin nhập.");
    }
}

static void yeuCauThanhLySach(DanhSachDauSach& dsDauSach, StateDauSach& stDS, const DauSach* dauSachDangChon, const char* maSach, const char* viTri) {
    char msg[512];
    snprintf(msg, sizeof(msg),
             "Bạn có chắc chắn muốn THANH LÝ cuốn sách sau?\n"
             "• Mã sách: %s\n"
             "• Đầu sách: %s\n"
             "• Vị trí: %s",
             maSach, dauSachDangChon->tenSach, viTri);

    ContextThanhLySach ctx;
    ctx.pDs = &dsDauSach;
    ctx.pState = &stDS;
    saoChepChuoi(ctx.maSach, maSach, sizeof(ctx.maSach));

    showConfirmDanger("Cảnh Báo", msg, thucHienXacNhanThanhLy, ctx, "Xác Nhận", "Hủy Bỏ");
}

inline void renderTabDauSach(TreeDocGia& rootDocGia, DanhSachDauSach& dsDauSach, StateDauSach& stDS, Rectangle panelRect, int screenW, int screenH) {
    GuiPanel(panelRect, "QUẢN LÝ ĐẦU SÁCH VÀ DANH MỤC SÁCH");

    static DauSach* cachedDanhSachGoc[MAX_DAUSACH];
    static int cachedCountGoc = 0;
    if (stDS.dirty || stDS.lastViewMode != stDS.viewMode) {
        if (stDS.viewMode == 1) {
            sapXepTheoTheLoai(dsDauSach, cachedDanhSachGoc);
            cachedCountGoc = dsDauSach.n;
        } else {
            for (int i = 0; i < dsDauSach.n; ++i) cachedDanhSachGoc[i] = dsDauSach.nodes[i];
            cachedCountGoc = dsDauSach.n;
        }
        stDS.dirty = false;
        stDS.lastViewMode = stDS.viewMode;
    }
    DauSach** danhSachGoc = cachedDanhSachGoc;
    int countGoc = cachedCountGoc;

    // Ap dung bo loc da truong vao danhSachHienThi
    bool coLocDauSach = (stDS.filterISBN[0] != '\0' || stDS.filterTenSach[0] != '\0' ||
                         stDS.filterTheLoai[0] != '\0' || stDS.filterTacGia[0] != '\0' ||
                         stDS.filterNamXB[0] != '\0' || stDS.filterSoTrang[0] != '\0' ||
                         stDS.filterTinhTrang != 0);

    DauSach* danhSachHienThi[MAX_DAUSACH];
    int countHienThi = 0;
    for (int i = 0; i < countGoc; ++i) {
        DauSach* ds = danhSachGoc[i];
        if (stDS.filterISBN[0] != '\0') {
            if (!chuaChuoiConKhongPhanBietHoaThuong(ds->ISBN, stDS.filterISBN)) continue;
        }
        if (stDS.filterTenSach[0] != '\0') {
            if (!chuaChuoiConKhongPhanBietHoaThuong(ds->tenSach, stDS.filterTenSach)) continue;
        }
        if (stDS.filterTheLoai[0] != '\0') {
            if (!chuaChuoiConKhongPhanBietHoaThuong(ds->theLoai, stDS.filterTheLoai)) continue;
        }
        if (stDS.filterTacGia[0] != '\0') {
            if (!chuaChuoiConKhongPhanBietHoaThuong(ds->tacGia, stDS.filterTacGia)) continue;
        }
        if (stDS.filterNamXB[0] != '\0') {
            char sNam[16];
            snprintf(sNam, sizeof(sNam), "%d", ds->namXuatBan);
            if (!chuaChuoiConKhongPhanBietHoaThuong(sNam, stDS.filterNamXB)) continue;
        }
        if (stDS.filterSoTrang[0] != '\0') {
            char sTrang[16];
            snprintf(sTrang, sizeof(sTrang), "%d", ds->soTrang);
            if (!chuaChuoiConKhongPhanBietHoaThuong(sTrang, stDS.filterSoTrang)) continue;
        }
        if (stDS.filterTinhTrang != 0) {
            int soCuonChoMuonDuoc = demSoLuongChoMuonDuoc(ds);
            if (stDS.filterTinhTrang == 1 && soCuonChoMuonDuoc <= 0) continue; // Con sach (soCuonChoMuonDuoc > 0)
            if (stDS.filterTinhTrang == 2 && soCuonChoMuonDuoc > 0) continue;  // Het sach (soCuonChoMuonDuoc == 0)
        }
        danhSachHienThi[countHienThi++] = ds;
    }

    // Thanh cong cu
    float barY = panelRect.y + 51.0f;

    // Che do xem
    DrawTextEx(g_fontBold, "Thứ tự:", { panelRect.x + 20.0f, barY + 7.0f }, 14.5f, 1.0f, C_TEXT);
    const char* const viewOptions[] = { "Tên sách tăng dần", "Theo từng thể loại" };
    Rectangle viewDropRect = { panelRect.x + 85.0f, barY, 180.0f, 32.0f };
    int prevView = stDS.viewMode;
    GuiDropdown(viewDropRect, viewOptions, 2, stDS.viewMode, stDS.viewDropdownOpen);
    if (stDS.viewMode != prevView) stDS.currentPage = 0;

    if (coLocDauSach) {
        if (GuiButton({ panelRect.x + 275.0f, barY, 82.0f, 32.0f }, "Xóa Lọc", C_PANEL_ALT, C_WARNING, 13.0f, true, 0.35f)) {
            xoaBoLocDauSach(stDS);
        }
    }

    // Cac nut thao tac
    float doRongNutThemDS = 125.0f;
    float doRongNutSuaDS = 85.0f;
    float doRongNutXoaDS = 85.0f;
    float doRongNutXemDmsDS = 150.0f;
    float khoangCachNutDS = 7.0f;
    float tongDoRongNhomNutDS = doRongNutThemDS + khoangCachNutDS + doRongNutSuaDS + khoangCachNutDS + doRongNutXoaDS + khoangCachNutDS + doRongNutXemDmsDS;
    float toaDoXNhomNutDS = panelRect.x + panelRect.width - 20.0f - tongDoRongNhomNutDS;

    if (GuiButton({ toaDoXNhomNutDS, barY, doRongNutThemDS, 32.0f }, "+ Thêm Sách", C_PRIMARY, C_TEXT, 13.5f, true, 0.35f)) {
        if (dsDauSach.n >= MAX_DAUSACH) {
            showPopup(POPUP_ERROR, "Lỗi", "Hệ thống đã đạt giới hạn tối đa đầu sách (10.000 đầu sách)!\nKhông thể thêm mới sách.");
        } else {
            stDS.isAdding = true;
            stDS.editingISBN[0] = '\0';
            stDS.addISBN[0] = '\0';
            stDS.addTenSach[0] = '\0';
            stDS.addTacGia[0] = '\0';
            stDS.addTheLoai[0] = '\0';
            stDS.addSoTrang[0] = '\0';
            stDS.addNamXB[0] = '\0';
            saoChepChuoi(stDS.addSoLuong, "0", sizeof(stDS.addSoLuong));
            saoChepChuoi(stDS.addViTri, "A-01", sizeof(stDS.addViTri));
            stDS.activeInputId = 301;
        }
    }

    if (GuiButton({ toaDoXNhomNutDS + doRongNutThemDS + khoangCachNutDS, barY, doRongNutSuaDS, 32.0f }, "Sửa (F2)", C_WARNING, C_TEXT, 13.5f, true, 0.35f)) {
        if (stDS.selectedIdx < 0 || stDS.selectedIdx >= countHienThi) {
            showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng click chọn 1 đầu sách trong bảng để sửa (hoặc bấm F2)!");
        } else {
            batDauSuaDauSach(danhSachHienThi, countHienThi, stDS, stDS.selectedIdx);
        }
    }

    if (GuiButton({ toaDoXNhomNutDS + doRongNutThemDS + khoangCachNutDS + doRongNutSuaDS + khoangCachNutDS, barY, doRongNutXoaDS, 32.0f }, "Xóa (Del)", C_DANGER, C_TEXT, 13.5f, true, 0.35f)) {
        thucHienXoaDauSach(rootDocGia, dsDauSach, danhSachHienThi, countHienThi, stDS, stDS.selectedIdx);
    }

    if (GuiButton({ toaDoXNhomNutDS + doRongNutThemDS + khoangCachNutDS + doRongNutSuaDS + khoangCachNutDS + doRongNutXoaDS + khoangCachNutDS, barY, doRongNutXemDmsDS, 32.0f }, "Xem Danh Mục Sách", C_PANEL_ALT, C_WARNING, 13.5f, true, 0.35f)) {
        if (stDS.selectedIdx < 0 || stDS.selectedIdx >= countHienThi) {
            showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng click chọn 1 đầu sách trong bảng để xem chi tiết danh mục sách!");
        } else {
            stDS.showDMSModal = true;
            stDS.dmsModalOpenedThisFrame = true;
            stDS.dmsWaitingMouseRelease = true;
            stDS.dmsModalCooldown = 0.20f;
            g_modalInputLock = true;
            ConsumeMouseClick(MOUSE_BUTTON_LEFT);
        }
    }

    float doRongCotTenSach = timMax(160.0f, (panelRect.width - 615.0f) - 195.0f - 10.0f);

    // Bang hien thi day du
    int tableY = (int)panelRect.y + 100;
    DrawRectangleRounded({ panelRect.x + 20.0f, (float)tableY, panelRect.width - 40.0f, 32.0f }, 0.25f, 6, C_SIDEBAR);
    DrawTextEx(g_fontBold, "STT", { panelRect.x + 30, (float)tableY + 7 }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "ISBN", { panelRect.x + 70, (float)tableY + 7 }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "Tên Sách", { panelRect.x + 195, (float)tableY + 7 }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "Thể Loại", { panelRect.x + panelRect.width - 615, (float)tableY + 7 }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "Tác Giả", { panelRect.x + panelRect.width - 415, (float)tableY + 7 }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "Năm XB", { panelRect.x + panelRect.width - 275, (float)tableY + 7 }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "Số Trang", { panelRect.x + panelRect.width - 205, (float)tableY + 7 }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "Còn/Tổng", { panelRect.x + panelRect.width - 135, (float)tableY + 7 }, 13.5f, 1.0f, C_TEXT);

    // ------------------------------------------------------------------------
    // THANH TIM KIEM & LOC DA TRUONG (NGAY DUOI THANH TIEU DE BANG)
    // ------------------------------------------------------------------------
    float filterBarY = (float)tableY + 34.0f;
    DrawRectangleRounded({ panelRect.x + 20.0f, filterBarY, panelRect.width - 40.0f, 32.0f }, 0.25f, 6, C_PANEL_ALT);
    DrawRectangleRoundedLinesEx({ panelRect.x + 20.0f, filterBarY, panelRect.width - 40.0f, 32.0f }, 0.25f, 6, 1.0f, C_PANEL_BORDER);

    if (coLocDauSach) {
        if (GuiButton({ panelRect.x + 24.0f, filterBarY + 3, 40.0f, 26.0f }, "X", C_DANGER, C_TEXT, 13.0f, true, 0.35f)) {
            xoaBoLocDauSach(stDS);
        }
    } else {
        DrawTextEx(g_fontBold, "Lọc:", { panelRect.x + 30, filterBarY + 8 }, 13.0f, 1.0f, C_PRIMARY);
    }

    // 1. Loc ISBN
    GuiTextInput({ panelRect.x + 70, filterBarY + 3, 115, 26 }, stDS.filterISBN, MAX_ISBN, 401, stDS.activeInputId, "");

    // 2. Loc Ten sach
    GuiTextInput({ panelRect.x + 195, filterBarY + 3, doRongCotTenSach, 26 }, stDS.filterTenSach, MAX_TENSACH, 402, stDS.activeInputId, "");

    // 3. Loc The loai
    GuiTextInput({ panelRect.x + panelRect.width - 615, filterBarY + 3, 190, 26 }, stDS.filterTheLoai, MAX_THELOAI, 403, stDS.activeInputId, "");

    // 4. Loc Tac gia
    GuiTextInput({ panelRect.x + panelRect.width - 415, filterBarY + 3, 130, 26 }, stDS.filterTacGia, MAX_TACGIA, 404, stDS.activeInputId, "");

    // 5. Loc Nam XB
    GuiTextInput({ panelRect.x + panelRect.width - 275, filterBarY + 3, 60, 26 }, stDS.filterNamXB, (int)sizeof(stDS.filterNamXB), 405, stDS.activeInputId, "", true);

    // 6. Loc So Trang
    GuiTextInput({ panelRect.x + panelRect.width - 205, filterBarY + 3, 60, 26 }, stDS.filterSoTrang, (int)sizeof(stDS.filterSoTrang), 406, stDS.activeInputId, "", true);

    // 7. Loc Tinh trang sach (Con / Het)
    const char* const filterTinhTrangOpts[] = { "Tất cả", "Còn sách", "Hết sách" };
    Rectangle filterTinhTrangRect = { panelRect.x + panelRect.width - 135.0f, filterBarY + 3, 110.0f, 26.0f };
    bool trangThaiMenuTinhTrangCu = stDS.filterTinhTrangOpen;
    GuiDropdown(filterTinhTrangRect, filterTinhTrangOpts, 3, stDS.filterTinhTrang, stDS.filterTinhTrangOpen);
    if (stDS.filterTinhTrangOpen && !trangThaiMenuTinhTrangCu) {
        stDS.viewDropdownOpen = false;
    }

    int startRowY = (int)filterBarY + 44;

    // Hang nhap lieu khi them moi
    if (stDS.isAdding) {
        Rectangle addRowRect = { panelRect.x + 20, (float)startRowY, panelRect.width - 40, 36.0f };
        DrawRectangleRounded(addRowRect, 0.25f, 6, C_PANEL_ALT);
        DrawRectangleRoundedLinesEx(addRowRect, 0.25f, 6, 1.0f, C_PRIMARY);

        DrawTextEx(g_fontBold, "+", { panelRect.x + 30, (float)startRowY + 8 }, 16, 1.0f, C_PRIMARY);

        GuiTextInput({ panelRect.x + 70, (float)startRowY + 4, 115, 28 }, stDS.addISBN, MAX_ISBN, 301, stDS.activeInputId, "ISBN...");
        GuiTextInput({ panelRect.x + 195, (float)startRowY + 4, doRongCotTenSach, 28 }, stDS.addTenSach, MAX_TENSACH, 302, stDS.activeInputId, "Tên sách...");
        GuiTextInput({ panelRect.x + panelRect.width - 615, (float)startRowY + 4, 190, 28 }, stDS.addTheLoai, MAX_THELOAI, 303, stDS.activeInputId, "Thể loại...");
        GuiTextInput({ panelRect.x + panelRect.width - 415, (float)startRowY + 4, 130, 28 }, stDS.addTacGia, MAX_TACGIA, 304, stDS.activeInputId, "Tác giả...");
        GuiTextInput({ panelRect.x + panelRect.width - 275, (float)startRowY + 4, 60, 28 }, stDS.addNamXB, (int)sizeof(stDS.addNamXB), 305, stDS.activeInputId, "Năm", true);
        GuiTextInput({ panelRect.x + panelRect.width - 205, (float)startRowY + 4, 60, 28 }, stDS.addSoTrang, (int)sizeof(stDS.addSoTrang), 306, stDS.activeInputId, "Trang", true);

        if (GuiButton({ panelRect.x + panelRect.width - 135, (float)startRowY + 4, 52, 28 }, "Lưu", C_SUCCESS, C_TEXT, 12, true, 0.35f)) {
            luuThemDauSach(dsDauSach, stDS);
        }
        if ((stDS.activeInputId >= 301 && stDS.activeInputId <= 306) && IsEnterPressed()) {
            luuThemDauSach(dsDauSach, stDS);
        }
        if (GuiButton({ panelRect.x + panelRect.width - 77, (float)startRowY + 4, 52, 28 }, "Hủy", C_PANEL_BORDER, C_TEXT, 12, false, 0.35f)) {
            stDS.isAdding = false;
        }

        startRowY += 40;
    }

    int totalPages = (countHienThi == 0) ? 1 : ((countHienThi + stDS.pageSize - 1) / stDS.pageSize);
    if (stDS.currentPage >= totalPages) stDS.currentPage = totalPages - 1;
    if (stDS.currentPage < 0) stDS.currentPage = 0;

    int startIdx = stDS.currentPage * stDS.pageSize;
    int maxRowsOnPage = stDS.isAdding ? (stDS.pageSize - 1) : stDS.pageSize;
    int endIdx = timMin(startIdx + maxRowsOnPage, countHienThi);

    // ========================================================================
    // DIEU HUONG BAN PHIM VA PHIM TAT CHO TAB DAU SACH
    // ========================================================================
    if (!IsUIInputBlocked() && !stDS.isAdding && !stDS.showDMSModal) {
        bool ctrl = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);

        if (stDS.editingISBN[0] != '\0') {
            if (IsEnterPressed()) {
                luuSuaDauSach(dsDauSach, stDS);
            } else if (IsKeyPressed(KEY_ESCAPE)) {
                stDS.editingISBN[0] = '\0';
                stDS.activeInputId = -1;
            }
        } else if (stDS.activeInputId == -1) {
            // Khi khong co o input nao dang focus:
            // 1. Phim mui ten Len / Xuong: Chon dong dau sach trong bang
            if (countHienThi > 0) {
                if (IsKeyPressed(KEY_DOWN) || IsKeyPressedRepeat(KEY_DOWN)) {
                    if (stDS.selectedIdx < 0) stDS.selectedIdx = startIdx;
                    else if (stDS.selectedIdx < countHienThi - 1) stDS.selectedIdx++;
                    stDS.currentPage = stDS.selectedIdx / stDS.pageSize;
                }
                if (IsKeyPressed(KEY_UP) || IsKeyPressedRepeat(KEY_UP)) {
                    if (stDS.selectedIdx < 0) stDS.selectedIdx = endIdx - 1;
                    else if (stDS.selectedIdx > 0) stDS.selectedIdx--;
                    stDS.currentPage = stDS.selectedIdx / stDS.pageSize;
                }
                if (IsKeyPressed(KEY_HOME)) {
                    stDS.selectedIdx = startIdx;
                }
                if (IsKeyPressed(KEY_END)) {
                    stDS.selectedIdx = endIdx - 1;
                }
                // Left / Right hoac PageUp / PageDown chuyen trang
                if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_PAGE_UP)) {
                    if (stDS.currentPage > 0) {
                        stDS.currentPage--;
                        stDS.selectedIdx = stDS.currentPage * stDS.pageSize;
                    }
                }
                if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_PAGE_DOWN)) {
                    if (stDS.currentPage < totalPages - 1) {
                        stDS.currentPage++;
                        stDS.selectedIdx = stDS.currentPage * stDS.pageSize;
                    }
                }
            }

            // 2. Enter hoac Space: Mo chi tiet Danh Muc Sach
            if (IsEnterPressed() || IsKeyPressed(KEY_SPACE)) {
                if (stDS.selectedIdx >= 0 && stDS.selectedIdx < countHienThi) {
                    stDS.showDMSModal = true;
                    stDS.dmsModalOpenedThisFrame = true;
                    stDS.dmsWaitingMouseRelease = false;
                    stDS.dmsModalCooldown = 0.15f;
                    g_modalInputLock = true;
                    stDS.selectedDmsIdx = -1;
                    ConsumeMouseClick(MOUSE_BUTTON_LEFT);
                } else {
                    showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng chọn 1 đầu sách trong bảng rồi bấm Enter để xem danh mục sách!");
                }
            }

            // 3. F2 hoac Ctrl + E: Sua dau sach
            if (IsKeyPressed(KEY_F2) || (ctrl && IsKeyPressed(KEY_E))) {
                if (stDS.selectedIdx >= 0 && stDS.selectedIdx < countHienThi) {
                    batDauSuaDauSach(danhSachHienThi, countHienThi, stDS, stDS.selectedIdx);
                } else {
                    showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng chọn 1 đầu sách trong bảng rồi bấm F2 để sửa!");
                }
            }

            // 4. Delete hoac Ctrl + D: Xoa dau sach
            if (IsKeyPressed(KEY_DELETE) || (ctrl && IsKeyPressed(KEY_D))) {
                if (stDS.selectedIdx >= 0 && stDS.selectedIdx < countHienThi) {
                    thucHienXoaDauSach(rootDocGia, dsDauSach, danhSachHienThi, countHienThi, stDS, stDS.selectedIdx);
                } else {
                    showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng chọn 1 đầu sách trong bảng rồi bấm Delete để xóa!");
                }
            }

            // 5. Ctrl + N hoac Insert: Them moi dau sach
            if ((ctrl && IsKeyPressed(KEY_N)) || IsKeyPressed(KEY_INSERT)) {
                if (dsDauSach.n >= MAX_DAUSACH) {
                    showPopup(POPUP_ERROR, "Lỗi", "Hệ thống đã đạt giới hạn tối đa đầu sách (10.000 đầu sách)!\nKhông thể thêm mới sách.");
                } else {
                    stDS.isAdding = true;
                    stDS.editingISBN[0] = '\0';
                    stDS.addISBN[0] = '\0';
                    stDS.addTenSach[0] = '\0';
                    stDS.addSoTrang[0] = '\0';
                    stDS.addTacGia[0] = '\0';
                    stDS.addNamXB[0] = '\0';
                    stDS.addTheLoai[0] = '\0';
                    stDS.activeInputId = 301;
                }
            }

            // 6. Ctrl + F: Focus nhanh vao bo loc
            if (ctrl && IsKeyPressed(KEY_F)) {
                stDS.activeInputId = 401; // Loc ISBN
            }

            // 7. F5 hoac Ctrl + R: Reset bo loc
            if (IsKeyPressed(KEY_F5) || (ctrl && IsKeyPressed(KEY_R))) {
                xoaBoLocDauSach(stDS);
            }
        }
    }

    for (int i = startIdx; i < endIdx; ++i) {
        int rY = startRowY + (i - startIdx) * 34;
        Rectangle rRect = { panelRect.x + 20, (float)rY, panelRect.width - 40, 32.0f };

        bool isEditingThisRow = (strcmp(danhSachHienThi[i]->ISBN, stDS.editingISBN) == 0);
        bool isSelected = (i == stDS.selectedIdx);

        Color bg = isEditingThisRow ? C_SELECTED_BG : (isSelected ? C_SELECTED_BG : (((i - startIdx) % 2) ? C_PANEL_ALT : C_PANEL));

        bool dropdownOpen = stDS.viewDropdownOpen || stDS.filterTinhTrangOpen;
        Vector2 mouse = GetMousePosition();
        int cellField = 0;
        if (mouse.x < panelRect.x + 190.0f) cellField = 0;
        else if (mouse.x < panelRect.x + panelRect.width - 520.0f) cellField = 1;
        else if (mouse.x < panelRect.x + panelRect.width - 350.0f) cellField = 2;
        else if (mouse.x < panelRect.x + panelRect.width - 245.0f) cellField = 3;
        else if (mouse.x < panelRect.x + panelRect.width - 175.0f) cellField = 4;
        else if (mouse.x < panelRect.x + panelRect.width - 95.0f) cellField = 5;
        else cellField = 6;

        bool rowHovered = (mouse.y >= (float)rY && mouse.y < (float)rY + 32.0f && mouse.x >= panelRect.x + 20 && mouse.x < panelRect.x + panelRect.width - 20);
        if (!IsUIInputBlocked() && rowHovered && IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
            g_contextMenu.open = true;
            g_contextMenu.position = mouse;
            g_modalInputLock = true;
            stDS.contextMenuKind = 1;
            stDS.contextTargetIdx = i;
            stDS.contextTargetField = cellField;
            stDS.selectedIdx = i;
        }
        if (!IsUIInputBlocked() && rowHovered && !dropdownOpen && !isEditingThisRow &&
            IsMouseClickAvailable(MOUSE_BUTTON_LEFT)) {
            ConsumeMouseClick(MOUSE_BUTTON_LEFT);
            bool doubleClick = IsDoubleClickTarget(2000000 + i);
            stDS.selectedIdx = i;
            stDS.activeInputId = -1;
            if (doubleClick) {
                int fieldToEdit = (cellField >= 1 && cellField <= 5) ? cellField : 1;
                batDauSuaDauSach(danhSachHienThi, countHienThi, stDS, i);
                stDS.editingField = fieldToEdit;
                stDS.activeInputId = 500 + fieldToEdit;
            }
        }

        DrawRectangleRounded(rRect, 0.25f, 6, bg);
        if (isSelected && !isEditingThisRow) {
            DrawRectangleRoundedLinesEx(rRect, 0.25f, 6, 1.0f, C_SELECTED_BORDER);
        }

        char buf[32];
        snprintf(buf, sizeof(buf), "%d", i + 1);
        DrawTextEx(g_fontReg, buf, { panelRect.x + 30, (float)rY + 7 }, 13, 1.0f, C_TEXT);
        DrawTextEx(g_fontBold, danhSachHienThi[i]->ISBN, { panelRect.x + 70, (float)rY + 7 }, 13, 1.0f, C_PRIMARY);

        // Che do chinh sua
        if (isEditingThisRow) {
            if (stDS.editingField == -1 || stDS.editingField == 1)
                GuiTextInput({ panelRect.x + 195, (float)rY + 3, doRongCotTenSach, 26 }, stDS.editTenSach, MAX_TENSACH, 501, stDS.activeInputId, "Tên sách...");
            else {
                char shortTen[MAX_TENSACH];
                catNganChuoiUTF8(danhSachHienThi[i]->tenSach, shortTen, sizeof(shortTen), g_fontBold, 13.5f, doRongCotTenSach);
                DrawTextEx(g_fontBold, shortTen, { panelRect.x + 195, (float)rY + 7 }, 13.5f, 1.0f, C_TEXT);
            }
            if (stDS.editingField == -1 || stDS.editingField == 2)
                GuiTextInput({ panelRect.x + panelRect.width - 615, (float)rY + 3, 190, 26 }, stDS.editTheLoai, MAX_THELOAI, 502, stDS.activeInputId, "Thể loại...");
            else {
                char shortTL[64];
                catNganChuoiUTF8(danhSachHienThi[i]->theLoai, shortTL, sizeof(shortTL), g_fontBold, 13.5f, 190.0f);
                DrawTextEx(g_fontBold, shortTL, { panelRect.x + panelRect.width - 615, (float)rY + 7 }, 13.5f, 1.0f, C_PRIMARY);
            }
            if (stDS.editingField == -1 || stDS.editingField == 3)
                GuiTextInput({ panelRect.x + panelRect.width - 415, (float)rY + 3, 130, 26 }, stDS.editTacGia, MAX_TACGIA, 503, stDS.activeInputId, "Tác giả...");
            else {
                char shortTG[64];
                catNganChuoiUTF8(danhSachHienThi[i]->tacGia, shortTG, sizeof(shortTG), g_fontBold, 13.5f, 130.0f);
                DrawTextEx(g_fontBold, shortTG, { panelRect.x + panelRect.width - 415, (float)rY + 7 }, 13.5f, 1.0f, C_TEXT);
            }
            if (stDS.editingField == -1 || stDS.editingField == 4)
                GuiTextInput({ panelRect.x + panelRect.width - 275, (float)rY + 3, 60, 26 }, stDS.editNamXB, (int)sizeof(stDS.editNamXB), 504, stDS.activeInputId, "Năm", true);
            else {
                snprintf(buf, sizeof(buf), "%d", danhSachHienThi[i]->namXuatBan);
                DrawTextEx(g_fontBold, buf, { panelRect.x + panelRect.width - 275, (float)rY + 7 }, 13.5f, 1.0f, C_TEXT);
            }
            if (stDS.editingField == -1 || stDS.editingField == 5)
                GuiTextInput({ panelRect.x + panelRect.width - 205, (float)rY + 3, 60, 26 }, stDS.editSoTrang, (int)sizeof(stDS.editSoTrang), 505, stDS.activeInputId, "Trang", true);
            else {
                snprintf(buf, sizeof(buf), "%d", danhSachHienThi[i]->soTrang);
                DrawTextEx(g_fontBold, buf, { panelRect.x + panelRect.width - 205, (float)rY + 7 }, 13.5f, 1.0f, C_TEXT);
            }

            if (GuiButton({ panelRect.x + panelRect.width - 135, (float)rY + 3, 52, 26 }, "Lưu", C_SUCCESS, C_TEXT, 12, true, 0.35f)) {
                luuSuaDauSach(dsDauSach, stDS);
            }
            if ((stDS.activeInputId >= 501 && stDS.activeInputId <= 505) && IsEnterPressed()) {
                luuSuaDauSach(dsDauSach, stDS);
            }
            if (GuiButton({ panelRect.x + panelRect.width - 77, (float)rY + 3, 52, 26 }, "Hủy", C_PANEL_BORDER, C_TEXT, 12, false, 0.35f)) {
                stDS.editingISBN[0] = '\0';
                stDS.editingField = -1;
                stDS.activeInputId = -1;
            }
        } else {
            // Hien thi du lieu dong
            char shortTen[MAX_TENSACH];
            catNganChuoiUTF8(danhSachHienThi[i]->tenSach, shortTen, sizeof(shortTen), g_fontBold, 13.5f, doRongCotTenSach);
            DrawTextEx(g_fontBold, shortTen, { panelRect.x + 195, (float)rY + 7 }, 13.5f, 1.0f, C_TEXT);

            char shortTL[64];
            catNganChuoiUTF8(danhSachHienThi[i]->theLoai, shortTL, sizeof(shortTL), g_fontBold, 13.5f, 190.0f);
            DrawTextEx(g_fontBold, shortTL, { panelRect.x + panelRect.width - 615, (float)rY + 7 }, 13.5f, 1.0f, C_PRIMARY);

            char shortTG[64];
            catNganChuoiUTF8(danhSachHienThi[i]->tacGia, shortTG, sizeof(shortTG), g_fontBold, 13.5f, 130.0f);
            DrawTextEx(g_fontBold, shortTG, { panelRect.x + panelRect.width - 415, (float)rY + 7 }, 13.5f, 1.0f, C_TEXT);

            snprintf(buf, sizeof(buf), "%d", danhSachHienThi[i]->namXuatBan);
            DrawTextEx(g_fontBold, buf, { panelRect.x + panelRect.width - 275, (float)rY + 7 }, 13.5f, 1.0f, C_TEXT);

            snprintf(buf, sizeof(buf), "%d", danhSachHienThi[i]->soTrang);
            DrawTextEx(g_fontBold, buf, { panelRect.x + panelRect.width - 205, (float)rY + 7 }, 13.5f, 1.0f, C_TEXT);

            int avail = demSoLuongChoMuonDuoc(danhSachHienThi[i]);
            int total = demSoLuongBanSao(danhSachHienThi[i]);
            snprintf(buf, sizeof(buf), "%d/%d", avail, total);
            DrawTextEx(g_fontBold, buf, { panelRect.x + panelRect.width - 135, (float)rY + 7 }, 13.5f, 1.0f, avail > 0 ? C_SUCCESS : C_DANGER);
        }
    }

    if (g_contextMenu.open && stDS.contextMenuKind == 1 && stDS.contextTargetIdx >= 0 && stDS.contextTargetIdx < countHienThi) {
        const char* menuItems[3] = { "Sao chép", "Sửa", "Xóa đầu sách" };
        bool canEdit = (stDS.contextTargetField >= 1 && stDS.contextTargetField <= 5);
        int itemCount = canEdit ? 3 : 2;
        if (!canEdit) menuItems[1] = "Xóa đầu sách";
        int chosen = RenderContextMenu(menuItems, itemCount);
        if (chosen >= 0 || chosen == -2) {
            g_contextMenu.open = false;
            g_modalInputLock = true;
        }
        if (chosen == 0) {
            DauSach* book = danhSachHienThi[stDS.contextTargetIdx];
            char value[256] = "";
            switch (stDS.contextTargetField) {
                case 0: saoChepChuoi(value, book->ISBN, sizeof(value)); break;
                case 1: saoChepChuoi(value, book->tenSach, sizeof(value)); break;
                case 2: saoChepChuoi(value, book->theLoai, sizeof(value)); break;
                case 3: saoChepChuoi(value, book->tacGia, sizeof(value)); break;
                case 4: snprintf(value, sizeof(value), "%d", book->namXuatBan); break;
                case 5: snprintf(value, sizeof(value), "%d", book->soTrang); break;
                case 6: snprintf(value, sizeof(value), "%d/%d", demSoLuongChoMuonDuoc(book), demSoLuongBanSao(book)); break;
            }
            SetClipboardText(value);
        } else if (chosen == 1 && !canEdit) {
            thucHienXoaDauSach(rootDocGia, dsDauSach, danhSachHienThi, countHienThi, stDS, stDS.contextTargetIdx);
        } else if (chosen == 1 && canEdit) {
            stDS.selectedIdx = stDS.contextTargetIdx;
            batDauSuaDauSach(danhSachHienThi, countHienThi, stDS, stDS.contextTargetIdx);
            stDS.editingField = stDS.contextTargetField;
            stDS.activeInputId = 500 + stDS.contextTargetField;
        } else if (chosen == 2) {
            thucHienXoaDauSach(rootDocGia, dsDauSach, danhSachHienThi, countHienThi, stDS, stDS.contextTargetIdx);
        }
    }

    if (countHienThi == 0 && !stDS.isAdding) {
        DrawTextEx(g_fontBold, "Không tìm thấy đầu sách nào phù hợp với bộ lọc!",
                   { panelRect.x + 280, (float)startRowY + 30 }, 14.0f, 1.0f, C_MUTED);
    }

    char pageStr[64];
    if (coLocDauSach) {
        snprintf(pageStr, sizeof(pageStr), "Trang %d / %d (Khớp: %d / Tổng: %d đầu sách)",
                 stDS.currentPage + 1, totalPages, countHienThi, countGoc);
    } else {
        snprintf(pageStr, sizeof(pageStr), "Trang %d / %d (%d đầu sách)",
                 stDS.currentPage + 1, totalPages, countHienThi);
    }
    Vector2 pageSz = MeasureTextEx(g_fontBold, pageStr, 14.0f, 1.0f);
    DrawTextEx(g_fontBold, pageStr, { panelRect.x + (panelRect.width - pageSz.x) / 2.0f, panelRect.y + panelRect.height - 35 }, 14.0f, 1.0f, C_TEXT);

    bool prevDisabled = (stDS.currentPage <= 0);
    bool nextDisabled = (stDS.currentPage >= totalPages - 1);

    if (GuiButton({ panelRect.x + 210, panelRect.y + panelRect.height - 42, 100, 30 }, "< Trước", C_PANEL_ALT, C_TEXT, 13, false, 0.35f, prevDisabled)) {
        if (stDS.currentPage > 0) stDS.currentPage--;
    }
    if (GuiButton({ panelRect.x + panelRect.width - 310, panelRect.y + panelRect.height - 42, 100, 30 }, "Sau >", C_PANEL_ALT, C_TEXT, 13, false, 0.35f, nextDisabled)) {
        if (stDS.currentPage < totalPages - 1) stDS.currentPage++;
    }

    // Modal danh muc sach
    if (stDS.showDMSModal && stDS.selectedIdx >= 0 && stDS.selectedIdx < countHienThi) {
        if (stDS.dmsWaitingMouseRelease) {
            if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                stDS.dmsWaitingMouseRelease = false;
            }
        }
        bool allowInteraction = !stDS.dmsModalOpenedThisFrame && !stDS.dmsWaitingMouseRelease && (stDS.dmsModalCooldown <= 0.0f);
        stDS.dmsModalOpenedThisFrame = false;
        ModalInputScope modalInputScope(allowInteraction);

        float dmsW = timMin(1200.0f, timMax(780.0f, (float)screenW - 80.0f));
        float dmsH = timMin(840.0f, timMax(520.0f, (float)screenH - 60.0f));
        float dmsX = (screenW - dmsW) / 2.0f;
        float dmsY = (screenH - dmsH) / 2.0f;
        Rectangle boxRect = { dmsX, dmsY, dmsW, dmsH };

        bool clickedClose = veKhungModalChuan(boxRect, screenW, screenH, C_PRIMARY, true);

        if (clickedClose) {
            stDS.showDMSModal = false;
            stDS.dmsModalCooldown = 0.0f;
            stDS.dmsWaitingMouseRelease = false;
            ConsumeMouseClick(MOUSE_BUTTON_LEFT);
        }

        DauSach* dauSachDangChon = danhSachHienThi[stDS.selectedIdx];
        DrawTextEx(g_fontBold, "CHI TIẾT DANH MỤC SÁCH", { dmsX + 24.0f, dmsY + 18.0f }, 17.5f, 1.0f, C_TEXT);

        char chuoiThongTinDauSach[256];
        snprintf(chuoiThongTinDauSach, sizeof(chuoiThongTinDauSach), "Đầu sách: %s   |   ISBN: %s   |   Thể loại: %s   |   Lượt mượn: %d",
                 dauSachDangChon->tenSach, dauSachDangChon->ISBN, dauSachDangChon->theLoai, dauSachDangChon->soLuotMuon);
        DrawTextEx(g_fontReg, chuoiThongTinDauSach, { dmsX + 24.0f, dmsY + 44.0f }, 13.0f, 1.0f, C_MUTED);

        DrawLine((int)dmsX + 24, (int)dmsY + 68, (int)dmsX + (int)dmsW - 24, (int)dmsY + 68, C_PANEL_BORDER);

        int dmsTableY = (int)dmsY + 78;
        DrawRectangleRounded({ dmsX + 24.0f, (float)dmsTableY, dmsW - 48.0f, 28.0f }, 0.25f, 6, C_SIDEBAR);
        DrawTextEx(g_fontBold, "STT", { dmsX + 35.0f, (float)dmsTableY + 6.0f }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(g_fontBold, "Mã Sách", { dmsX + 85.0f, (float)dmsTableY + 6.0f }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(g_fontBold, "Vị Trí", { dmsX + 260.0f, (float)dmsTableY + 6.0f }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(g_fontBold, "Trạng Thái Cuốn Sách", { dmsX + dmsW - 270.0f, (float)dmsTableY + 6.0f }, 13.5f, 1.0f, C_TEXT);

        // Footer va thanh phan trang
        int addDmsY = (int)dmsY + (int)dmsH - 46;
        float pagY = (float)addDmsY - 42.0f;

        // Tinh so hang hien thi theo chieu cao modal
        float vungBangDMS = (pagY - 6.0f) - ((float)dmsTableY + 32.0f);
        stDS.dmsPageSize = timMin(25, timMax(6, (int)(vungBangDMS / 32.0f)));

        // Thu thap cac ban sao theo phan trang
        DanhMucSach dmsList[32];
        int tongSoCuonSachDMS = 0;
        int dmsCount = layTrangDanhMucSach(dauSachDangChon, stDS.dmsPage, stDS.dmsPageSize, dmsList, tongSoCuonSachDMS);

        int tongSoTrangDMS = (tongSoCuonSachDMS + stDS.dmsPageSize - 1) / stDS.dmsPageSize;
        if (tongSoTrangDMS <= 0) tongSoTrangDMS = 1;
        if (stDS.dmsPage >= tongSoTrangDMS) stDS.dmsPage = tongSoTrangDMS - 1;
        if (stDS.dmsPage < 0) stDS.dmsPage = 0;
        int skip = stDS.dmsPage * stDS.dmsPageSize;
        if (stDS.selectedDmsIdx >= dmsCount) stDS.selectedDmsIdx = timMax(0, dmsCount - 1);

        // Dieu huong ban phim trong modal DMS
        bool triggerThanhLy = false;
        if (!g_contextMenu.open && stDS.activeInputId == -1) {
            bool ctrl = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
            if (dmsCount > 0) {
                if (IsKeyPressed(KEY_DOWN) || IsKeyPressedRepeat(KEY_DOWN)) {
                    if (stDS.selectedDmsIdx < dmsCount - 1) stDS.selectedDmsIdx++;
                    else stDS.selectedDmsIdx = 0;
                }
                if (IsKeyPressed(KEY_UP) || IsKeyPressedRepeat(KEY_UP)) {
                    if (stDS.selectedDmsIdx > 0) stDS.selectedDmsIdx--;
                    else stDS.selectedDmsIdx = dmsCount - 1;
                }
                if (IsKeyPressed(KEY_DELETE)) {
                    if (stDS.selectedDmsIdx >= 0 && stDS.selectedDmsIdx < dmsCount) {
                        triggerThanhLy = true;
                    }
                }
            }
            if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_PAGE_UP)) {
                if (stDS.dmsPage > 0) { stDS.dmsPage--; stDS.selectedDmsIdx = 0; }
            }
            if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_PAGE_DOWN)) {
                if (stDS.dmsPage < tongSoTrangDMS - 1) { stDS.dmsPage++; stDS.selectedDmsIdx = 0; }
            }
            if ((ctrl && IsKeyPressed(KEY_N)) || IsKeyPressed(KEY_INSERT)) {
                stDS.activeInputId = 601; // Focus o nhap SL ban sao
            }
        }

        for (int k = 0; k < dmsCount; ++k) {
            const DanhMucSach& q = dmsList[k];
            int stt = skip + k + 1;
            float rowY = (float)dmsTableY + 32.0f + (float)k * 32.0f;
            Rectangle rRect = { dmsX + 24.0f, rowY, dmsW - 48.0f, 28.0f };
            Rectangle btnThanhLyRect = { dmsX + dmsW - 135.0f, rowY + 2.0f, 85.0f, 24.0f };

            bool isDmsSel = (k == stDS.selectedDmsIdx);
            Vector2 mouse = GetMousePosition();
            bool overBtnThanhLy = (q.trangThai == SACH_CHO_MUON) && CheckCollisionPointRec(mouse, btnThanhLyRect);
            int cellField = -1;
            if (mouse.x >= dmsX + 85.0f && mouse.x < dmsX + 240.0f) cellField = 0;
            else if (mouse.x >= dmsX + 260.0f && mouse.x < dmsX + dmsW - 270.0f) cellField = 1;
            else if (mouse.x >= dmsX + dmsW - 270.0f && mouse.x < dmsX + dmsW - 45.0f) cellField = 2;
            if (!IsUIInputBlocked() && !overBtnThanhLy && CheckCollisionPointRec(mouse, rRect) && cellField >= 0 && IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
                g_contextMenu.open = true;
                g_contextMenu.position = mouse;
                g_modalInputLock = true;
                stDS.contextMenuKind = 2;
                stDS.contextTargetField = cellField;
                saoChepChuoi(stDS.contextTargetMaSach, q.maSach, sizeof(stDS.contextTargetMaSach));
                stDS.selectedDmsIdx = k;
            }
            if (!IsUIInputBlocked() && !overBtnThanhLy && CheckCollisionPointRec(mouse, rRect) && IsMouseClickAvailable(MOUSE_BUTTON_LEFT)) {
                ConsumeMouseClick(MOUSE_BUTTON_LEFT);
                stDS.selectedDmsIdx = k;
                stDS.activeInputId = -1;
            }

            Color rowBg = isDmsSel ? C_SELECTED_BG : (k % 2 ? C_PANEL_ALT : C_PANEL);
            DrawRectangleRounded(rRect, 0.22f, 6, rowBg);
            if (isDmsSel) {
                DrawRectangleRoundedLinesEx(rRect, 0.22f, 6, 1.0f, C_SELECTED_BORDER);
            }

            char num[16];
            snprintf(num, sizeof(num), "%d", stt);
            DrawTextEx(g_fontBold, num, { dmsX + 35.0f, rowY + 6.0f }, 13.5f, 1.0f, C_TEXT);
            DrawTextEx(g_fontBold, q.maSach, { dmsX + 85.0f, rowY + 6.0f }, 13.5f, 1.0f, C_PRIMARY);
            DrawTextEx(g_fontBold, q.viTri, { dmsX + 260.0f, rowY + 6.0f }, 13.5f, 1.0f, C_TEXT);

            bool doThanhLyThis = false;
            if (q.trangThai == SACH_CHO_MUON) {
                DrawTextEx(g_fontBold, "0: Chưa cho mượn", { dmsX + dmsW - 260.0f, rowY + 6.0f }, 13.5f, 1.0f, C_SUCCESS);
                if (GuiButton(btnThanhLyRect, "Thanh Lý", C_PANEL_ALT, C_DANGER, 12.5f, true, 0.35f)) {
                    doThanhLyThis = true;
                }
                if (triggerThanhLy && isDmsSel) {
                    doThanhLyThis = true;
                }
                if (doThanhLyThis) {
                    yeuCauThanhLySach(dsDauSach, stDS, dauSachDangChon, q.maSach, q.viTri);
                }
            } else if (q.trangThai == SACH_DA_MUON) {
                DrawTextEx(g_fontBold, "1: Đã cho mượn", { dmsX + dmsW - 260.0f, rowY + 6.0f }, 13.5f, 1.0f, C_WARNING);
            } else {
                DrawTextEx(g_fontBold, "2: Đã thanh lý", { dmsX + dmsW - 260.0f, rowY + 6.0f }, 13.5f, 1.0f, C_DANGER);
            }
        }

        if (tongSoCuonSachDMS == 0) {
            DrawTextEx(g_fontBold, "Đầu sách này hiện chưa có cuốn sách nào trong kho.", { dmsX + 35.0f, (float)dmsTableY + 45.0f }, 14, 1.0f, C_MUTED);
            DrawTextEx(g_fontBold, "Nhập số lượng & vị trí ở hàng dưới để thêm các bản sao cụ thể.", { dmsX + 35.0f, (float)dmsTableY + 75.0f }, 13.5f, 1.0f, C_TEXT);
        }

        // Thanh phan trang cho modal Danh muc sach
        char pStr[64];
        snprintf(pStr, sizeof(pStr), "Trang %d / %d (Tổng %d bản sao)", stDS.dmsPage + 1, tongSoTrangDMS, tongSoCuonSachDMS);
        DrawTextEx(g_fontBold, pStr, { dmsX + 35.0f, pagY + 4.0f }, 13.0f, 1.0f, C_MUTED);

        if (tongSoTrangDMS > 1) {
            if (GuiButton({ dmsX + dmsW - 240.0f, pagY, 95.0f, 26.0f }, "< Trước", C_PANEL_ALT, C_TEXT, 12.5f, true, 0.35f, stDS.dmsPage <= 0)) {
                if (stDS.dmsPage > 0) { stDS.dmsPage--; stDS.selectedDmsIdx = 0; }
            }
            if (GuiButton({ dmsX + dmsW - 135.0f, pagY, 95.0f, 26.0f }, "Sau >", C_PANEL_ALT, C_TEXT, 12.5f, true, 0.35f, stDS.dmsPage >= tongSoTrangDMS - 1)) {
                if (stDS.dmsPage < tongSoTrangDMS - 1) { stDS.dmsPage++; stDS.selectedDmsIdx = 0; }
            }
        }

        // Footer: Them ban sao (cuon sach) moi cho dau sach nay
        DrawLine((int)dmsX + 24, addDmsY - 10, (int)dmsX + (int)dmsW - 24, addDmsY - 10, C_PANEL_BORDER);

        DrawTextEx(g_fontBold, "+ Bản sao:", { dmsX + 24.0f, (float)addDmsY + 6.0f }, 13.5f, 1.0f, C_TEXT);
        GuiTextInput({ dmsX + 95.0f, (float)addDmsY + 2.0f, 45.0f, 28.0f }, stDS.addDmsSoLuong, (int)sizeof(stDS.addDmsSoLuong), 601, stDS.activeInputId, "SL", true);
        DrawTextEx(g_fontBold, "Vị trí:", { dmsX + 148.0f, (float)addDmsY + 6.0f }, 13.5f, 1.0f, C_TEXT);
        float viTriW = timMin(260.0f, timMax(140.0f, dmsW - 550.0f));
        GuiTextInput({ dmsX + 192.0f, (float)addDmsY + 2.0f, viTriW, 28.0f }, stDS.addDmsViTri, MAX_VITRI, 602, stDS.activeInputId, "Vị trí...");

        bool doAddCopy = GuiButton({ dmsX + 192.0f + viTriW + 10.0f, (float)addDmsY + 2.0f, 145.0f, 28.0f }, "+ Thêm Cuốn Sách", C_SUCCESS, C_TEXT, 13.0f, true, 0.35f);
        if ((stDS.activeInputId == 601 || stDS.activeInputId == 602) && IsEnterPressed()) doAddCopy = true;
        if (doAddCopy) {
            int sl = 0;
            if (!laSoLuongSachHopLe(stDS.addDmsSoLuong, sl)) {
                stDS.activeInputId = -1;
                showPopup(POPUP_ERROR, "Lỗi", "Số lượng bản sao phải là chữ số lớn hơn 0 và tối đa 100 (không chứa chữ)!");
            } else {
                char thongBaoLoi[MAX_THONGBAOLOI] = "";
                if (themDanhMucSach(dauSachDangChon, sl, stDS.addDmsViTri, thongBaoLoi, sizeof(thongBaoLoi))) {
                    stDS.dirty = true;
                    stDS.addDmsSoLuong[0] = '\0';
                    stDS.addDmsViTri[0] = '\0';
                    stDS.activeInputId = -1;
                    char m[MAX_THONGBAOLOI];
                    snprintf(m, sizeof(m), "Đã thêm thành công %d cuốn sách mới cho đầu sách này!", sl);
                    showPopup(POPUP_SUCCESS, "Thành Công", m);
                } else {
                    stDS.activeInputId = -1;
                    showPopup(POPUP_ERROR, "Lỗi", thongBaoLoi[0] != '\0' ? thongBaoLoi : "Không thể tạo thêm bản sao sách!");
                }
            }
        }

        if (GuiDialogButton({ dmsX + dmsW - 130.0f, (float)addDmsY + 2.0f, 106.0f, 28.0f }, "Đóng (ESC)", C_PRIMARY, Color{ 255, 255, 255, 255 }, Color{ 0, 0, 0, 0 }, 13.0f, true, 0.35f) ||
            (!g_contextMenu.open && IsKeyPressed(KEY_ESCAPE))) {
            stDS.showDMSModal = false;
            stDS.dmsModalCooldown = 0.0f;
            stDS.dmsWaitingMouseRelease = false;
            ConsumeMouseClick(MOUSE_BUTTON_LEFT);
        }

        if (g_contextMenu.open && stDS.contextMenuKind == 2) {
            DanhMucSach target;
            bool timThay = timCuonSachTrongDauSach(dauSachDangChon, stDS.contextTargetMaSach, target);
            bool canLiquidate = timThay && (target.trangThai == SACH_CHO_MUON);
            const char* menuItems[2] = { "Sao chép", "Thanh lý cuốn sách" };
            int chosen = RenderContextMenu(menuItems, canLiquidate ? 2 : 1);
            if (chosen >= 0 || chosen == -2) {
                g_contextMenu.open = false;
                g_modalInputLock = true;
            }
            if (chosen == 0 && timThay) {
                char value[128] = "";
                switch (stDS.contextTargetField) {
                    case 0: saoChepChuoi(value, target.maSach, sizeof(value)); break;
                    case 1: saoChepChuoi(value, target.viTri, sizeof(value)); break;
                    case 2:
                        saoChepChuoi(value, target.trangThai == SACH_CHO_MUON ? "Chưa cho mượn" :
                                           target.trangThai == SACH_DA_MUON ? "Đã cho mượn" : "Đã thanh lý", sizeof(value));
                        break;
                }
                SetClipboardText(value);
            } else if (chosen == 1 && canLiquidate) {
                yeuCauThanhLySach(dsDauSach, stDS, dauSachDangChon, target.maSach, target.viTri);
            }
        }
    }

    // Dropdown Overlay
    if (!stDS.showDMSModal) {
        GuiDropdownOverlay(viewDropRect, viewOptions, 2, stDS.viewMode, stDS.viewDropdownOpen);
        GuiDropdownOverlay(filterTinhTrangRect, filterTinhTrangOpts, 3, stDS.filterTinhTrang, stDS.filterTinhTrangOpen);
    }
}

#endif // UI_TAB_DAUSACH_H
