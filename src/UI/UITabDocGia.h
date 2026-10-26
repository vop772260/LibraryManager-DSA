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

struct ContextXoaDocGia {
    TreeDocGia* pRoot;
    StateDocGia* pState;
    int maThe;
};

static void thucHienXacNhanXoaDocGia(ContextXoaDocGia* ctx) {
    ctx->pState->selectedMaThe = -1;
    if (ctx->pState->editingMaThe == ctx->maThe) ctx->pState->editingMaThe = -1;
    ctx->pState->dirty = true;
    char thongBaoLoi[MAX_THONGBAOLOI] = "";
    if (xoaDocGiaTheoMa(ctx->pRoot, ctx->maThe, thongBaoLoi, sizeof(thongBaoLoi))) {
        showPopup(POPUP_SUCCESS, "Thành Công", "Đã xóa vĩnh viễn thẻ độc giả khỏi hệ thống!");
    } else {
        showPopup(POPUP_ERROR, "Lỗi", thongBaoLoi[0] != '\0' ? thongBaoLoi : "Không thể xóa thẻ độc giả này!");
    }
}

static void xoaBoLocDocGia(StateDocGia& stDG) {
    stDG.filterMaThe[0] = '\0';
    stDG.filterHo[0] = '\0';
    stDG.filterTen[0] = '\0';
    stDG.filterPhai = 0;
    stDG.filterTrangThai = 0;
    stDG.filterMuon = 0;
    stDG.currentPage = 0;
}

static void batDauSuaDocGia(TreeDocGia rootDocGia, StateDocGia& stDG, int maThe) {
    NodeDocGia* p = timKiemDocGia(rootDocGia, maThe);
    if (p != nullptr) {
        stDG.editingMaThe = p->data.maThe;
        stDG.editingField = -1;
        saoChepChuoi(stDG.editHo, p->data.ho, MAX_HO);
        saoChepChuoi(stDG.editTen, p->data.ten, MAX_TEN);
        stDG.editPhai = (strcmp(p->data.phai, "Nu") == 0 ? 1 : 0);
        stDG.editTrangThai = p->data.trangThai;
        stDG.isAdding = false;
        stDG.phaiDropdownOpen = false;
        stDG.trangThaiDropdownOpen = false;
        stDG.activeInputId = 201;
    }
}

static void thucHienXoaDocGia(TreeDocGia& rootDocGia, StateDocGia& stDG, int maThe) {
    if (maThe <= 0) {
        showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng click chọn 1 hàng độc giả trong bảng để xóa (hoặc bấm phím Delete)!");
        return;
    }
    char thongBaoLoiKiemTra[MAX_THONGBAOLOI] = "";
    if (!coTheXoaDocGia(rootDocGia, maThe, thongBaoLoiKiemTra, sizeof(thongBaoLoiKiemTra))) {
        showPopup(POPUP_ERROR, "Lỗi", thongBaoLoiKiemTra[0] != '\0' ? thongBaoLoiKiemTra : "Không thể xóa thẻ độc giả này!");
        return;
    }
    NodeDocGia* p = timKiemDocGia(rootDocGia, maThe);
    if (p == nullptr) {
        showPopup(POPUP_ERROR, "Lỗi", "Mã thẻ độc giả không tồn tại trong hệ thống!");
        return;
    }
    char msg[512];
    snprintf(msg, sizeof(msg),
             "Bạn có chắc chắn muốn xóa Thẻ Độc Giả sau khỏi hệ thống?\n"
             "• Mã thẻ độc giả: %d\n"
             "• Họ và tên: %s %s\n"
             "• Giới tính: %s   |   Trạng thái: %s",
             p->data.maThe, p->data.ho, p->data.ten,
             (strcmp(p->data.phai, "Nu") == 0 ? "Nữ" : "Nam"),
             (p->data.trangThai == THE_HOAT_DONG ? "Đang hoạt động" : "Bị khóa"));

    ContextXoaDocGia ctx;
    ctx.pRoot = &rootDocGia;
    ctx.pState = &stDG;
    ctx.maThe = maThe;

    showConfirmDanger("Cảnh Báo", msg, thucHienXacNhanXoaDocGia, ctx, "Xác Nhận", "Hủy Bỏ");
}

static void luuSuaDocGia(TreeDocGia& rootDocGia, StateDocGia& stDG) {
    char thongBaoLoi[MAX_THONGBAOLOI] = "";
    const char* phaiStr = (stDG.editPhai == 0) ? "Nam" : "Nu";
    if (hieuChinhDocGia(rootDocGia, stDG.editingMaThe, stDG.editHo, stDG.editTen, phaiStr, stDG.editTrangThai, thongBaoLoi, sizeof(thongBaoLoi))) {
        showPopup(POPUP_SUCCESS, "Thành Công", "Đã lưu thay đổi thông tin độc giả!");
        stDG.dirty = true;
        stDG.editingMaThe = -1;
        stDG.editingField = -1;
        stDG.activeInputId = -1;
        stDG.phaiDropdownOpen = false;
        stDG.trangThaiDropdownOpen = false;
    } else {
        stDG.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi", thongBaoLoi[0] != '\0' ? thongBaoLoi : "Không thể lưu thông tin! Kiểm tra lại họ tên.");
    }
}

static void luuThemDocGia(TreeDocGia& rootDocGia, StateDocGia& stDG) {
    char thongBaoLoi[MAX_THONGBAOLOI] = "";
    int maTheMoi = -1;
    const char* phaiStr = (stDG.editPhai == 0) ? "Nam" : "Nu";
    if (nhapVaoDocGia(&rootDocGia, stDG.editHo, stDG.editTen, phaiStr, stDG.editTrangThai, &maTheMoi, thongBaoLoi, sizeof(thongBaoLoi))) {
        char msg[MAX_THONGBAOLOI];
        snprintf(msg, sizeof(msg), "Thêm độc giả thành công!\nMã thẻ mới được tự động cấp: %d", maTheMoi);
        showPopup(POPUP_SUCCESS, "Thành Công", msg);
        stDG.dirty = true;
        stDG.isAdding = false;
        stDG.selectedMaThe = maTheMoi;
        stDG.activeInputId = -1;
        stDG.phaiDropdownOpen = false;
        stDG.trangThaiDropdownOpen = false;
    } else {
        stDG.activeInputId = -1;
        showPopup(POPUP_ERROR, "Lỗi", thongBaoLoi[0] != '\0' ? thongBaoLoi : "Không thể thêm độc giả! Vui lòng kiểm tra lại dữ liệu.");
    }
}

inline void renderTabDocGia(TreeDocGia& rootDocGia, StateDocGia& stDG, Rectangle panelRect) {
    GuiPanel(panelRect, "QUẢN LÝ THẺ ĐỘC GIẢ");

    const char* const phaiOptions[] = { "Nam", "Nữ" };
    const char* const trangThaiOptions[] = { "Hoạt động", "Bị khóa" };
    const Color trangThaiColors[] = { C_SUCCESS, C_DANGER };

    Rectangle activePhaiDropRect = { 0, 0, 0, 0 };
    Rectangle activeTrangThaiDropRect = { 0, 0, 0, 0 };

    // Thu thap du lieu doc gia co caching giam tai 60 FPS
    static DanhSachDocGiaTam cachedDsTam;
    if (stDG.dirty || stDG.lastSortMode != stDG.sortMode) {
        cachedDsTam.n = 0;
        chuyenCaySangDanhSachTam(rootDocGia, &cachedDsTam);
        if (stDG.sortMode == 1) {
            sapXepDanhSachTamTheoTenHo(&cachedDsTam);
        }
        stDG.dirty = false;
        stDG.lastSortMode = stDG.sortMode;
    }
    const DanhSachDocGiaTam& dsTam = cachedDsTam;

    bool coLocDocGia = (stDG.filterMaThe[0] != '\0' || stDG.filterHo[0] != '\0' ||
                        stDG.filterTen[0] != '\0' || stDG.filterPhai != 0 ||
                        stDG.filterTrangThai != 0 || stDG.filterMuon != 0);
    // Thanh cong cu
    float barY = 126.0f;

    // Menu chon thu tu sap xep
    DrawTextEx(g_fontBold, "Thứ tự:", { panelRect.x + 20.0f, barY + 7.0f }, 14.5f, 1.0f, C_TEXT);
    const char* const sortOptions[] = { "Mã thẻ tăng dần", "Tên + Họ tăng dần" };
    Rectangle sortDropRect = { panelRect.x + 85.0f, barY, 185.0f, 32.0f };
    bool prevSortOpen = stDG.sortDropdownOpen;
    GuiDropdown(sortDropRect, sortOptions, 2, stDG.sortMode, stDG.sortDropdownOpen);
    if (stDG.sortDropdownOpen && !prevSortOpen) {
        stDG.phaiDropdownOpen = false;
        stDG.trangThaiDropdownOpen = false;
    }

    if (coLocDocGia) {
        if (GuiButton({ panelRect.x + 280.0f, barY, 82.0f, 32.0f }, "Xóa Lọc", C_PANEL_ALT, C_WARNING, 13.0f, true, 0.35f)) {
            xoaBoLocDocGia(stDG);
        }
    }

    // Cac nut thao tac
    float doRongNutThem = 135.0f;
    float doRongNutSua = 90.0f;
    float doRongNutXoa = 90.0f;
    float khoangCachNut = 8.0f;
    float tongDoRongNhomNut = doRongNutThem + khoangCachNut + doRongNutSua + khoangCachNut + doRongNutXoa;
    float toaDoXNhomNut = panelRect.x + panelRect.width - 20.0f - tongDoRongNhomNut;

    if (GuiButton({ toaDoXNhomNut, barY, doRongNutThem, 32.0f }, "+ Thêm Độc Giả", C_PRIMARY, C_TEXT, 13.5f, true, 0.35f)) {
        if (!conMaTheKhaDung()) {
            showPopup(POPUP_ERROR, "Lỗi", "Hệ thống đã hết mã thẻ khả dụng (con trỏ cấp mã thẻ đã đạt giới hạn tối đa 10.000)!\nKhông thể thêm mới độc giả.");
        } else {
            stDG.isAdding = true;
            stDG.editingMaThe = -1;
            stDG.editHo[0] = '\0';
            stDG.editTen[0] = '\0';
            stDG.editPhai = 0;
            stDG.editTrangThai = 1;
            stDG.phaiDropdownOpen = false;
            stDG.trangThaiDropdownOpen = false;
            stDG.activeInputId = 101;
        }
    }

    if (GuiButton({ toaDoXNhomNut + doRongNutThem + khoangCachNut, barY, doRongNutSua, 32.0f }, "Sửa (F2)", C_WARNING, C_TEXT, 13.5f, true, 0.35f)) {
        if (stDG.selectedMaThe <= 0) {
            showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng click chọn 1 hàng độc giả trong bảng để sửa (hoặc bấm F2)!");
        } else {
            batDauSuaDocGia(rootDocGia, stDG, stDG.selectedMaThe);
        }
    }

    if (GuiButton({ toaDoXNhomNut + doRongNutThem + khoangCachNut + doRongNutSua + khoangCachNut, barY, doRongNutXoa, 32.0f }, "Xóa (Del)", C_DANGER, C_TEXT, 13.5f, true, 0.35f)) {
        thucHienXoaDocGia(rootDocGia, stDG, stDG.selectedMaThe);
    }

    // Bang hien thi day du
    int tableY = 175;
    DrawRectangleRounded({ panelRect.x + 20.0f, (float)tableY, panelRect.width - 40.0f, 32.0f }, 0.25f, 6, C_SIDEBAR);
    DrawTextEx(g_fontBold, "STT", { panelRect.x + 30, (float)tableY + 7 }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "Mã Thẻ", { panelRect.x + 85, (float)tableY + 7 }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "Họ & Tên Đệm", { panelRect.x + 180, (float)tableY + 7 }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "Tên", { panelRect.x + 380, (float)tableY + 7 }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "Phái", { panelRect.x + 510, (float)tableY + 7 }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "Trạng Thái Thẻ", { panelRect.x + 610, (float)tableY + 7 }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "Đang Mượn", { panelRect.x + 735, (float)tableY + 7 }, 13.5f, 1.0f, C_TEXT);

    // ------------------------------------------------------------------------
    // THANH TIM KIEM & LOC DA TRUONG (NGAY DUOI THANH TIEU DE BANG)
    // ------------------------------------------------------------------------
    float filterBarY = (float)tableY + 34.0f;
    DrawRectangleRounded({ panelRect.x + 20.0f, filterBarY, panelRect.width - 40.0f, 32.0f }, 0.25f, 6, C_PANEL_ALT);
    DrawRectangleRoundedLinesEx({ panelRect.x + 20.0f, filterBarY, panelRect.width - 40.0f, 32.0f }, 0.25f, 6, 1.0f, C_PANEL_BORDER);

    if (coLocDocGia) {
        if (GuiButton({ panelRect.x + 24.0f, filterBarY + 3, 40.0f, 26.0f }, "X", C_DANGER, C_TEXT, 13.0f, true, 0.35f)) {
            xoaBoLocDocGia(stDG);
        }
    } else {
        DrawTextEx(g_fontBold, "Lọc:", { panelRect.x + 30, filterBarY + 8 }, 13.0f, 1.0f, C_PRIMARY);
    }

    // 1. Loc Ma The
    GuiTextInput({ panelRect.x + 85, filterBarY + 3, 80, 26 }, stDG.filterMaThe, MAX_MADOCGIA, 151, stDG.activeInputId, "", true);

    // 2. Loc Ho dem
    GuiTextInput({ panelRect.x + 180, filterBarY + 3, 180, 26 }, stDG.filterHo, MAX_HO, 152, stDG.activeInputId, "");

    // 3. Loc Ten
    GuiTextInput({ panelRect.x + 380, filterBarY + 3, 110, 26 }, stDG.filterTen, MAX_TEN, 153, stDG.activeInputId, "");

    // 4. Loc Phai
    const char* const filterPhaiOpts[] = { "Tất cả", "Nam", "Nữ" };
    Rectangle filterPhaiRect = { panelRect.x + 505.0f, filterBarY + 3, 85.0f, 26.0f };
    bool trangThaiMenuPhaiCu = stDG.filterPhaiOpen;
    GuiDropdown(filterPhaiRect, filterPhaiOpts, 3, stDG.filterPhai, stDG.filterPhaiOpen);
    if (stDG.filterPhaiOpen && !trangThaiMenuPhaiCu) {
        stDG.filterTrangThaiOpen = false;
        stDG.filterMuonOpen = false;
        stDG.sortDropdownOpen = false;
        stDG.phaiDropdownOpen = false;
        stDG.trangThaiDropdownOpen = false;
    }

    // 5. Loc Trang thai the
    const char* const filterTTOpts[] = { "Tất cả", "Hoạt động", "Bị khóa" };
    Rectangle filterTTRect = { panelRect.x + 595.0f, filterBarY + 3, 115.0f, 26.0f };
    bool trangThaiMenuTrangThaiCu = stDG.filterTrangThaiOpen;
    GuiDropdown(filterTTRect, filterTTOpts, 3, stDG.filterTrangThai, stDG.filterTrangThaiOpen);
    if (stDG.filterTrangThaiOpen && !trangThaiMenuTrangThaiCu) {
        stDG.filterPhaiOpen = false;
        stDG.filterMuonOpen = false;
        stDG.sortDropdownOpen = false;
        stDG.phaiDropdownOpen = false;
        stDG.trangThaiDropdownOpen = false;
    }

    // 6. Loc Dang muon
    const char* const filterMuonOpts[] = { "Tất cả", "Đang mượn", "Chưa mượn" };
    Rectangle filterMuonRect = { panelRect.x + 715.0f, filterBarY + 3, 125.0f, 26.0f };
    bool trangThaiMenuMuonCu = stDG.filterMuonOpen;
    GuiDropdown(filterMuonRect, filterMuonOpts, 3, stDG.filterMuon, stDG.filterMuonOpen);
    if (stDG.filterMuonOpen && !trangThaiMenuMuonCu) {
        stDG.filterPhaiOpen = false;
        stDG.filterTrangThaiOpen = false;
        stDG.sortDropdownOpen = false;
        stDG.phaiDropdownOpen = false;
        stDG.trangThaiDropdownOpen = false;
    }


    // Ap dung bo loc da truong
    static TheDocGia* dsDocGiaThoaLoc[MAX_DOCGIA];
    int soDocGiaThoaLoc = 0;
    for (int i = 0; i < dsTam.n; ++i) {
        TheDocGia* dg = dsTam.nodes[i];
        if (stDG.filterMaThe[0] != '\0') {
            char sMa[MAX_MADOCGIA];
            snprintf(sMa, sizeof(sMa), "%d", dg->maThe);
            if (!chuaChuoiConKhongPhanBietHoaThuong(sMa, stDG.filterMaThe)) continue;
        }
        if (stDG.filterHo[0] != '\0') {
            if (!chuaChuoiConKhongPhanBietHoaThuong(dg->ho, stDG.filterHo)) continue;
        }
        if (stDG.filterTen[0] != '\0') {
            if (!chuaChuoiConKhongPhanBietHoaThuong(dg->ten, stDG.filterTen)) continue;
        }
        if (stDG.filterPhai == 1 && strcmp(dg->phai, "Nam") != 0) continue;
        if (stDG.filterPhai == 2 && strcmp(dg->phai, "Nu") != 0) continue;
        if (stDG.filterTrangThai == 1 && dg->trangThai != THE_HOAT_DONG) continue;
        if (stDG.filterTrangThai == 2 && dg->trangThai != THE_KHOA) continue;
        if (stDG.filterMuon != 0) {
            int soSachDangMuon = demSachDangMuonDocGia(*dg);
            if (stDG.filterMuon == 1 && soSachDangMuon == 0) continue;
            if (stDG.filterMuon == 2 && soSachDangMuon > 0) continue;
        }
        dsDocGiaThoaLoc[soDocGiaThoaLoc++] = dg;
    }

    int startRowY = (int)filterBarY + 44;

    // Hang nhap lieu khi them moi
    if (stDG.isAdding) {
        Rectangle addRowRect = { panelRect.x + 20, (float)startRowY, panelRect.width - 40, 36.0f };
        DrawRectangleRounded(addRowRect, 0.25f, 6, C_PANEL_ALT);
        DrawRectangleRoundedLinesEx(addRowRect, 0.25f, 6, 1.0f, C_PRIMARY);

        DrawTextEx(g_fontBold, "+", { panelRect.x + 30, (float)startRowY + 8 }, 16, 1.0f, C_PRIMARY);
        DrawTextEx(g_fontBold, "(Tự cấp)", { panelRect.x + 85, (float)startRowY + 9 }, 13.5f, 1.0f, C_WARNING);

        // O nhap Ho dem
        GuiTextInput({ panelRect.x + 180, (float)startRowY + 4, 180, 28 }, stDG.editHo, MAX_HO, 101, stDG.activeInputId, "Họ đệm...");
        // O nhap Ten
        GuiTextInput({ panelRect.x + 380, (float)startRowY + 4, 110, 28 }, stDG.editTen, MAX_TEN, 102, stDG.activeInputId, "Tên...");

        // Dropdown Phai Nam/Nu
        activePhaiDropRect = { panelRect.x + 505.0f, (float)startRowY + 4, 85.0f, 28.0f };
        bool prevPhaiOpen = stDG.phaiDropdownOpen;
        GuiDropdown(activePhaiDropRect, phaiOptions, 2, stDG.editPhai, stDG.phaiDropdownOpen);
        if (stDG.phaiDropdownOpen && !prevPhaiOpen) {
            stDG.trangThaiDropdownOpen = false;
            stDG.sortDropdownOpen = false;
        }

        // Dropdown Trang Thai The
        activeTrangThaiDropRect = { panelRect.x + 600.0f, (float)startRowY + 4, 120.0f, 28.0f };
        int editTrangThaiIdx = (stDG.editTrangThai == THE_HOAT_DONG ? 0 : 1);
        Color curTTCol = (stDG.editTrangThai == THE_HOAT_DONG ? C_SUCCESS : C_DANGER);
        bool prevTTOpen = stDG.trangThaiDropdownOpen;
        GuiDropdown(activeTrangThaiDropRect, trangThaiOptions, 2, editTrangThaiIdx, stDG.trangThaiDropdownOpen, curTTCol);
        stDG.editTrangThai = (editTrangThaiIdx == 0 ? THE_HOAT_DONG : THE_KHOA);
        if (stDG.trangThaiDropdownOpen && !prevTTOpen) {
            stDG.phaiDropdownOpen = false;
            stDG.sortDropdownOpen = false;
        }

        if (GuiButton({ panelRect.x + 735, (float)startRowY + 4, 64, 28 }, "Lưu", C_SUCCESS, C_TEXT, 13, true, 0.35f)) {
            luuThemDocGia(rootDocGia, stDG);
        }
        if ((stDG.activeInputId == 101 || stDG.activeInputId == 102) && IsEnterPressed()) {
            luuThemDocGia(rootDocGia, stDG);
        }
        if (GuiButton({ panelRect.x + 810, (float)startRowY + 4, 60, 28 }, "Hủy", C_PANEL_BORDER, C_TEXT, 13, false, 0.35f)) {
            stDG.isAdding = false;
            stDG.phaiDropdownOpen = false;
            stDG.trangThaiDropdownOpen = false;
        }

        startRowY += 40;
    }

    int totalPages = (soDocGiaThoaLoc == 0) ? 1 : ((soDocGiaThoaLoc + stDG.pageSize - 1) / stDG.pageSize);
    if (stDG.currentPage >= totalPages) stDG.currentPage = totalPages - 1;
    if (stDG.currentPage < 0) stDG.currentPage = 0;

    int startIdx = stDG.currentPage * stDG.pageSize;
    int maxRowsOnPage = stDG.isAdding ? (stDG.pageSize - 1) : stDG.pageSize;
    int endIdx = timMin(startIdx + maxRowsOnPage, soDocGiaThoaLoc);

    // ========================================================================
    // DIEU HUONG BAN PHIM VA PHIM TAT CHO TAB DOC GIA
    // ========================================================================
    if (!IsUIInputBlocked() && !stDG.isAdding) {
        bool ctrl = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);

        if (stDG.editingMaThe != -1) {
            // Dang o che do sua dong truc tiep
            if (IsEnterPressed()) {
                luuSuaDocGia(rootDocGia, stDG);
            } else if (IsKeyPressed(KEY_ESCAPE)) {
                stDG.editingMaThe = -1;
                stDG.activeInputId = -1;
                stDG.phaiDropdownOpen = false;
                stDG.trangThaiDropdownOpen = false;
            }
        } else if (stDG.activeInputId == -1) {
            // Khi khong co o input nao dang focus:
            // 1. Phim mui ten Len / Xuong: Chon dong trong bang
            if (soDocGiaThoaLoc > 0) {
                int curIdx = -1;
                for (int i = 0; i < soDocGiaThoaLoc; ++i) {
                    if (dsDocGiaThoaLoc[i]->maThe == stDG.selectedMaThe) {
                        curIdx = i;
                        break;
                    }
                }

                if (IsKeyPressed(KEY_DOWN) || IsKeyPressedRepeat(KEY_DOWN)) {
                    if (curIdx == -1) curIdx = startIdx;
                    else if (curIdx < soDocGiaThoaLoc - 1) curIdx++;
                    stDG.selectedMaThe = dsDocGiaThoaLoc[curIdx]->maThe;
                    stDG.currentPage = curIdx / stDG.pageSize;
                }
                if (IsKeyPressed(KEY_UP) || IsKeyPressedRepeat(KEY_UP)) {
                    if (curIdx == -1) curIdx = endIdx - 1;
                    else if (curIdx > 0) curIdx--;
                    stDG.selectedMaThe = dsDocGiaThoaLoc[curIdx]->maThe;
                    stDG.currentPage = curIdx / stDG.pageSize;
                }
                if (IsKeyPressed(KEY_HOME)) {
                    curIdx = startIdx;
                    if (curIdx < soDocGiaThoaLoc) stDG.selectedMaThe = dsDocGiaThoaLoc[curIdx]->maThe;
                }
                if (IsKeyPressed(KEY_END)) {
                    curIdx = endIdx - 1;
                    if (curIdx >= 0 && curIdx < soDocGiaThoaLoc) stDG.selectedMaThe = dsDocGiaThoaLoc[curIdx]->maThe;
                }
                // Left / Right hoac PageUp / PageDown chuyen trang
                if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_PAGE_UP)) {
                    if (stDG.currentPage > 0) {
                        stDG.currentPage--;
                        int newIdx = stDG.currentPage * stDG.pageSize;
                        if (newIdx < soDocGiaThoaLoc) stDG.selectedMaThe = dsDocGiaThoaLoc[newIdx]->maThe;
                    }
                }
                if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_PAGE_DOWN)) {
                    if (stDG.currentPage < totalPages - 1) {
                        stDG.currentPage++;
                        int newIdx = stDG.currentPage * stDG.pageSize;
                        if (newIdx < soDocGiaThoaLoc) stDG.selectedMaThe = dsDocGiaThoaLoc[newIdx]->maThe;
                    }
                }
            }

            // 2. Enter hoac F2 hoac Ctrl + E: Bat dau sua doc gia dang chon
            if (IsEnterPressed() || IsKeyPressed(KEY_F2) || (ctrl && IsKeyPressed(KEY_E))) {
                if (stDG.selectedMaThe > 0) batDauSuaDocGia(rootDocGia, stDG, stDG.selectedMaThe);
                else showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng chọn 1 hàng độc giả trong bảng rồi bấm Enter hoặc F2 để sửa!");
            }

            // 3. Delete hoac Ctrl + D: Xoa doc gia dang chon
            if (IsKeyPressed(KEY_DELETE) || (ctrl && IsKeyPressed(KEY_D))) {
                if (stDG.selectedMaThe > 0) thucHienXoaDocGia(rootDocGia, stDG, stDG.selectedMaThe);
                else showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng chọn 1 hàng độc giả trong bảng rồi bấm Delete để xóa!");
            }

            // 4. Ctrl + N hoac Insert: Mo form them moi doc gia
            if ((ctrl && IsKeyPressed(KEY_N)) || IsKeyPressed(KEY_INSERT)) {
                if (!conMaTheKhaDung()) {
                    showPopup(POPUP_ERROR, "Lỗi", "Hệ thống đã hết mã thẻ khả dụng (con trỏ cấp mã thẻ đã đạt giới hạn tối đa 10.000)!\nKhông thể thêm mới độc giả.");
                } else {
                    stDG.isAdding = true;
                    stDG.editingMaThe = -1;
                    stDG.editHo[0] = '\0';
                    stDG.editTen[0] = '\0';
                    stDG.editPhai = 0;
                    stDG.editTrangThai = 1;
                    stDG.activeInputId = 101;
                }
            }

            // 5. Ctrl + F: Focus nhanh vao bo loc
            if (ctrl && IsKeyPressed(KEY_F)) {
                stDG.activeInputId = 151; // Loc ma the
            }

            // 6. F5 hoac Ctrl + R: Reset bo loc
            if (IsKeyPressed(KEY_F5) || (ctrl && IsKeyPressed(KEY_R))) {
                xoaBoLocDocGia(stDG);
            }
        }
    }

    for (int i = startIdx; i < endIdx; ++i) {
        int toaDoYHang = startRowY + (i - startIdx) * 34;
        Rectangle rRect = { panelRect.x + 20, (float)toaDoYHang, panelRect.width - 40, 32.0f };

        TheDocGia* docGiaHienTai = dsDocGiaThoaLoc[i];
        bool isEditingThisRow = (docGiaHienTai->maThe == stDG.editingMaThe);
        bool isSelected = (docGiaHienTai->maThe == stDG.selectedMaThe);

        Color bg = isEditingThisRow ? C_SELECTED_BG : (isSelected ? C_SELECTED_BG : (((i - startIdx) % 2) ? C_PANEL_ALT : C_PANEL));

        bool dropdownOpen = stDG.phaiDropdownOpen || stDG.trangThaiDropdownOpen || stDG.sortDropdownOpen ||
                            stDG.filterPhaiOpen || stDG.filterTrangThaiOpen || stDG.filterMuonOpen;
        Vector2 mouse = GetMousePosition();
        int cellField = -1;
        if (mouse.x >= panelRect.x + 70 && mouse.x < panelRect.x + 160) cellField = 0;
        else if (mouse.x >= panelRect.x + 180 && mouse.x < panelRect.x + 360) cellField = 1;
        else if (mouse.x >= panelRect.x + 380 && mouse.x < panelRect.x + 490) cellField = 2;
        else if (mouse.x >= panelRect.x + 505 && mouse.x < panelRect.x + 590) cellField = 3;
        else if (mouse.x >= panelRect.x + 600 && mouse.x < panelRect.x + 730) cellField = 4;
        else if (mouse.x >= panelRect.x + 735 && mouse.x < panelRect.x + 820) cellField = 5;

        bool rowHovered = CheckCollisionPointRec(mouse, rRect);
        if (!IsUIInputBlocked() && rowHovered && cellField >= 0 && IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
            g_contextMenu.open = true;
            g_contextMenu.position = mouse;
            g_modalInputLock = true;
            stDG.contextTargetMaThe = docGiaHienTai->maThe;
            stDG.contextTargetField = cellField;
            stDG.selectedMaThe = docGiaHienTai->maThe;
        }
        if (!IsUIInputBlocked() && rowHovered && cellField >= 0 && !dropdownOpen && !isEditingThisRow &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            bool doubleClick = IsDoubleClickTarget(1000000 + docGiaHienTai->maThe * 8 + cellField);
            stDG.selectedMaThe = docGiaHienTai->maThe;
            stDG.activeInputId = -1;
            if (doubleClick && cellField >= 1 && cellField <= 4) {
                batDauSuaDocGia(rootDocGia, stDG, docGiaHienTai->maThe);
                stDG.editingField = cellField;
                if (cellField == 1) stDG.activeInputId = 201;
                else if (cellField == 2) stDG.activeInputId = 202;
                else if (cellField == 3) stDG.phaiDropdownOpen = true;
                else stDG.trangThaiDropdownOpen = true;
            }
        }

        DrawRectangleRounded(rRect, 0.25f, 6, bg);
        if (isSelected && !isEditingThisRow) {
            DrawRectangleRoundedLinesEx(rRect, 0.25f, 6, 1.0f, C_SELECTED_BORDER);
        }

        char buf[32];
        snprintf(buf, sizeof(buf), "%d", i + 1);
        DrawTextEx(g_fontBold, buf, { panelRect.x + 30, (float)toaDoYHang + 7 }, 13.5f, 1.0f, C_TEXT);

        snprintf(buf, sizeof(buf), "%d", docGiaHienTai->maThe);
        DrawTextEx(g_fontBold, buf, { panelRect.x + 85, (float)toaDoYHang + 7 }, 14, 1.0f, C_PRIMARY);

        // Che do chinh sua
        if (isEditingThisRow) {
            bool editHo = (stDG.editingField == -1 || stDG.editingField == 1);
            bool editTen = (stDG.editingField == -1 || stDG.editingField == 2);
            bool editPhai = (stDG.editingField == -1 || stDG.editingField == 3);
            bool editTrangThai = (stDG.editingField == -1 || stDG.editingField == 4);

            if (editHo) GuiTextInput({ panelRect.x + 180, (float)toaDoYHang + 3, 180, 26 }, stDG.editHo, MAX_HO, 201, stDG.activeInputId, "Họ đệm...");
            else DrawTextEx(g_fontBold, docGiaHienTai->ho, { panelRect.x + 180, (float)toaDoYHang + 7 }, 13.5f, 1.0f, C_TEXT);
            if (editTen) GuiTextInput({ panelRect.x + 380, (float)toaDoYHang + 3, 110, 26 }, stDG.editTen, MAX_TEN, 202, stDG.activeInputId, "Tên...");
            else DrawTextEx(g_fontBold, docGiaHienTai->ten, { panelRect.x + 380, (float)toaDoYHang + 7 }, 13.5f, 1.0f, C_TEXT);

            if (editPhai) {
                activePhaiDropRect = { panelRect.x + 505.0f, (float)toaDoYHang + 3, 85.0f, 26.0f };
                bool prevPhaiOpen = stDG.phaiDropdownOpen;
                GuiDropdown(activePhaiDropRect, phaiOptions, 2, stDG.editPhai, stDG.phaiDropdownOpen);
                if (stDG.phaiDropdownOpen && !prevPhaiOpen) {
                    stDG.trangThaiDropdownOpen = false;
                    stDG.sortDropdownOpen = false;
                }
            } else DrawTextEx(g_fontBold, strcmp(docGiaHienTai->phai, "Nu") == 0 ? "Nữ" : "Nam", { panelRect.x + 510, (float)toaDoYHang + 7 }, 13.5f, 1.0f, C_TEXT);

            if (editTrangThai) {
                activeTrangThaiDropRect = { panelRect.x + 600.0f, (float)toaDoYHang + 3, 120.0f, 26.0f };
                int editTrangThaiIdx = (stDG.editTrangThai == THE_HOAT_DONG ? 0 : 1);
                Color curTTCol = (stDG.editTrangThai == THE_HOAT_DONG ? C_SUCCESS : C_DANGER);
                bool prevTTOpen = stDG.trangThaiDropdownOpen;
                GuiDropdown(activeTrangThaiDropRect, trangThaiOptions, 2, editTrangThaiIdx, stDG.trangThaiDropdownOpen, curTTCol);
                stDG.editTrangThai = (editTrangThaiIdx == 0 ? THE_HOAT_DONG : THE_KHOA);
                if (stDG.trangThaiDropdownOpen && !prevTTOpen) {
                    stDG.phaiDropdownOpen = false;
                    stDG.sortDropdownOpen = false;
                }
            } else DrawTextEx(g_fontBold, docGiaHienTai->trangThai == THE_HOAT_DONG ? "Hoạt động" : "Bị khóa",
                              { panelRect.x + 610, (float)toaDoYHang + 7 }, 13.5f, 1.0f,
                              docGiaHienTai->trangThai == THE_HOAT_DONG ? C_SUCCESS : C_DANGER);

            if (GuiButton({ panelRect.x + 735, (float)toaDoYHang + 3, 64, 26 }, "Lưu", C_SUCCESS, C_TEXT, 12, true, 0.35f)) {
                luuSuaDocGia(rootDocGia, stDG);
            }
            if ((stDG.activeInputId == 201 || stDG.activeInputId == 202) && IsEnterPressed()) {
                luuSuaDocGia(rootDocGia, stDG);
            }
            if (GuiButton({ panelRect.x + 810, (float)toaDoYHang + 3, 60, 26 }, "Hủy", C_PANEL_BORDER, C_TEXT, 12, false, 0.35f)) {
                stDG.editingMaThe = -1;
                stDG.activeInputId = -1;
                stDG.phaiDropdownOpen = false;
                stDG.trangThaiDropdownOpen = false;
            }
        } else {
            // Hien thi du lieu dong
            DrawTextEx(g_fontBold, docGiaHienTai->ho, { panelRect.x + 180, (float)toaDoYHang + 7 }, 13.5f, 1.0f, C_TEXT);
            DrawTextEx(g_fontBold, docGiaHienTai->ten, { panelRect.x + 380, (float)toaDoYHang + 7 }, 13.5f, 1.0f, C_TEXT);
            DrawTextEx(g_fontBold, strcmp(docGiaHienTai->phai, "Nu") == 0 ? "Nữ" : "Nam", { panelRect.x + 510, (float)toaDoYHang + 7 }, 13.5f, 1.0f, C_TEXT);

            if (docGiaHienTai->trangThai == THE_HOAT_DONG) {
                DrawTextEx(g_fontBold, "Hoạt động", { panelRect.x + 610, (float)toaDoYHang + 7 }, 13.5f, 1.0f, C_SUCCESS);
            } else {
                DrawTextEx(g_fontBold, "Bị khóa", { panelRect.x + 610, (float)toaDoYHang + 7 }, 13.5f, 1.0f, C_DANGER);
            }

            int cnt = demSachDangMuonDocGia(*docGiaHienTai);
            snprintf(buf, sizeof(buf), "%d / 3 cuốn", cnt);
            Color cntCol = (cnt >= 3) ? C_DANGER : ((cnt > 0) ? C_PRIMARY : C_MUTED);
            DrawTextEx(g_fontBold, buf, { panelRect.x + 735, (float)toaDoYHang + 7 }, 13.5f, 1.0f, cntCol);
        }
    }

    if (g_contextMenu.open && stDG.contextTargetMaThe > 0) {
        const char* menuItems[3] = { "Sao chép", "Sửa", "Xóa độc giả" };
        bool canEdit = (stDG.contextTargetField >= 1 && stDG.contextTargetField <= 4);
        int itemCount = canEdit ? 3 : 2;
        if (!canEdit) menuItems[1] = "Xóa độc giả";
        int chosen = RenderContextMenu(menuItems, itemCount);
        if (chosen >= 0 || chosen == -2) {
            g_contextMenu.open = false;
            g_modalInputLock = true;
        }
        if (chosen == 0) {
            NodeDocGia* p = timKiemDocGia(rootDocGia, stDG.contextTargetMaThe);
            if (p != nullptr) {
                char value[128] = "";
                switch (stDG.contextTargetField) {
                    case 0: snprintf(value, sizeof(value), "%d", p->data.maThe); break;
                    case 1: saoChepChuoi(value, p->data.ho, sizeof(value)); break;
                    case 2: saoChepChuoi(value, p->data.ten, sizeof(value)); break;
                    case 3: saoChepChuoi(value, strcmp(p->data.phai, "Nu") == 0 ? "Nữ" : "Nam", sizeof(value)); break;
                    case 4: saoChepChuoi(value, p->data.trangThai == THE_HOAT_DONG ? "Hoạt động" : "Bị khóa", sizeof(value)); break;
                    case 5: snprintf(value, sizeof(value), "%d / 3 cuốn", demSachDangMuonDocGia(p->data)); break;
                }
                SetClipboardText(value);
            }
        } else if (chosen == 1 && !canEdit) {
            thucHienXoaDocGia(rootDocGia, stDG, stDG.contextTargetMaThe);
        } else if (chosen == 1 && canEdit) {
            stDG.selectedMaThe = stDG.contextTargetMaThe;
            batDauSuaDocGia(rootDocGia, stDG, stDG.contextTargetMaThe);
            stDG.editingField = stDG.contextTargetField;
            if (stDG.contextTargetField == 1) stDG.activeInputId = 201;
            else if (stDG.contextTargetField == 2) stDG.activeInputId = 202;
            else if (stDG.contextTargetField == 3) stDG.phaiDropdownOpen = true;
            else if (stDG.contextTargetField == 4) stDG.trangThaiDropdownOpen = true;
        } else if (chosen == 2) {
            thucHienXoaDocGia(rootDocGia, stDG, stDG.contextTargetMaThe);
        }
    }

    if (soDocGiaThoaLoc == 0 && !stDG.isAdding) {
        DrawTextEx(g_fontBold, "Không tìm thấy độc giả nào phù hợp với bộ lọc!",
                   { panelRect.x + 280, (float)startRowY + 30 }, 14.0f, 1.0f, C_MUTED);
    }

    // Pagination
    char pageStr[64];
    if (coLocDocGia) {
        snprintf(pageStr, sizeof(pageStr), "Trang %d / %d (Khớp: %d / Tổng: %d độc giả)",
                 stDG.currentPage + 1, totalPages, soDocGiaThoaLoc, dsTam.n);
    } else {
        snprintf(pageStr, sizeof(pageStr), "Trang %d / %d (Tổng: %d độc giả)",
                 stDG.currentPage + 1, totalPages, dsTam.n);
    }
    Vector2 pSz = MeasureTextEx(g_fontBold, pageStr, 14.0f, 1.0f);
    DrawTextEx(g_fontBold, pageStr, { panelRect.x + (panelRect.width - pSz.x) / 2.0f, panelRect.y + panelRect.height - 35 }, 14.0f, 1.0f, C_TEXT);

    bool prevDisabled = (stDG.currentPage <= 0);
    bool nextDisabled = (stDG.currentPage >= totalPages - 1);

    if (GuiButton({ panelRect.x + 210, panelRect.y + panelRect.height - 42, 100, 30 }, "< Trước", C_PANEL_ALT, C_TEXT, 13, false, 0.35f, prevDisabled)) {
        if (stDG.currentPage > 0) {
            stDG.currentPage--;
            stDG.phaiDropdownOpen = false;
            stDG.trangThaiDropdownOpen = false;
        }
    }
    if (GuiButton({ panelRect.x + panelRect.width - 310, panelRect.y + panelRect.height - 42, 100, 30 }, "Sau >", C_PANEL_ALT, C_TEXT, 13, false, 0.35f, nextDisabled)) {
        if (stDG.currentPage < totalPages - 1) {
            stDG.currentPage++;
            stDG.phaiDropdownOpen = false;
            stDG.trangThaiDropdownOpen = false;
        }
    }

    // Dropdown Overlay
    GuiDropdownOverlay(sortDropRect, sortOptions, 2, stDG.sortMode, stDG.sortDropdownOpen);
    GuiDropdownOverlay(filterPhaiRect, filterPhaiOpts, 3, stDG.filterPhai, stDG.filterPhaiOpen);
    GuiDropdownOverlay(filterTTRect, filterTTOpts, 3, stDG.filterTrangThai, stDG.filterTrangThaiOpen);
    GuiDropdownOverlay(filterMuonRect, filterMuonOpts, 3, stDG.filterMuon, stDG.filterMuonOpen);

    if (activePhaiDropRect.width > 0) {
        GuiDropdownOverlay(activePhaiDropRect, phaiOptions, 2, stDG.editPhai, stDG.phaiDropdownOpen);
    }
    if (activeTrangThaiDropRect.width > 0) {
        int editTrangThaiIdx = (stDG.editTrangThai == THE_HOAT_DONG ? 0 : 1);
        int prevIdx = editTrangThaiIdx;
        GuiDropdownOverlay(activeTrangThaiDropRect, trangThaiOptions, 2, editTrangThaiIdx, stDG.trangThaiDropdownOpen, trangThaiColors);
        if (editTrangThaiIdx != prevIdx) {
            stDG.editTrangThai = (editTrangThaiIdx == 0 ? THE_HOAT_DONG : THE_KHOA);
        }
    }
}

#endif // UI_TAB_DOCGIA_H
