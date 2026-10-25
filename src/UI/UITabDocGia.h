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
#include <algorithm>

// ============================================================================
// File: UITabDocGia.h - Giao dien quan ly the doc gia
// ============================================================================

inline void renderTabDocGia(TreeDocGia& rootDocGia, StateDocGia& stDG, Rectangle panelRect) {
    GuiPanel(panelRect, "QUẢN LÝ THẺ ĐỘC GIẢ");

    const char* const phaiOptions[] = { "Nam", "Nữ" };
    const char* const trangThaiOptions[] = { "Hoạt động", "Bị khóa" };
    const Color trangThaiColors[] = { C_SUCCESS, C_DANGER };

    Rectangle activePhaiDropRect = { 0, 0, 0, 0 };
    Rectangle activeTrangThaiDropRect = { 0, 0, 0, 0 };

    // Thu thap du lieu doc gia (static de tranh tran stack 1MB tren Windows/Wine)
    static DanhSachDocGiaTam dsTam;
    dsTam.n = 0;
    chuyenCaySangDanhSachTam(rootDocGia, &dsTam);
    if (stDG.sortMode == 1) {
        sapXepDanhSachTamTheoTenHo(&dsTam);
    }

    bool coLocDocGia = (stDG.filterMaThe[0] != '\0' || stDG.filterHo[0] != '\0' ||
                        stDG.filterTen[0] != '\0' || stDG.filterPhai != 0 ||
                        stDG.filterTrangThai != 0 || stDG.filterMuon != 0);

    auto xoaBoLocDocGia = [&]() {
        stDG.filterMaThe[0] = '\0';
        stDG.filterHo[0] = '\0';
        stDG.filterTen[0] = '\0';
        stDG.filterPhai = 0;
        stDG.filterTrangThai = 0;
        stDG.filterMuon = 0;
        stDG.currentPage = 0;
    };

    // Ham chuc nang Sua, Xoa, Luu
    auto batDauSuaDocGia = [&](int maThe) {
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
    };

    auto thucHienXoaDocGia = [&](int maThe) {
        if (maThe <= 0) {
            showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng click chọn 1 hàng độc giả trong bảng để xóa (hoặc bấm phím Delete)!");
            return;
        }
        NodeDocGia* p = timKiemDocGia(rootDocGia, maThe);
        if (p == nullptr) {
            showPopup(POPUP_ERROR, "Lỗi", "Mã thẻ độc giả không tồn tại trong hệ thống!");
            return;
        }
        if (demSachDangMuon(p->data.dsMuonTra) > 0) {
            showPopup(POPUP_ERROR, "Lỗi",
                      "Độc giả này hiện đang mượn sách!\nVui lòng thu hồi tất cả sách đang mượn trước khi xóa thẻ.");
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

        showConfirmDanger(
            "Cảnh Báo",
            msg,
            [&rootDocGia, &stDG, maThe]() {
                if (xoaDocGiaTheoMa(&rootDocGia, maThe)) {
                    showPopup(POPUP_SUCCESS, "Thành Công", "Đã xóa vĩnh viễn thẻ độc giả khỏi hệ thống!");
                    stDG.selectedMaThe = -1;
                    if (stDG.editingMaThe == maThe) stDG.editingMaThe = -1;
                } else {
                    showPopup(POPUP_ERROR, "Lỗi",
                              "Không thể xóa thẻ độc giả này!\nNguyên nhân: Độc giả đang mượn sách hoặc mã thẻ không tồn tại.");
                }
            },
            "Xác Nhận",
            "Hủy Bỏ"
        );
    };

    auto luuSuaDocGia = [&]() {
        char hoChuan[MAX_HO], tenChuan[MAX_TEN];
        TachTenError err = tachHoVaTen(stDG.editHo, stDG.editTen, hoChuan, MAX_HO, tenChuan, MAX_TEN);
        if (err == TACH_TEN_EMPTY) {
            showPopup(POPUP_ERROR, "Lỗi", "Họ và tên độc giả không được để trống!");
            return;
        }
        if (err == TACH_TEN_INVALID_CHAR) {
            showPopup(POPUP_ERROR, "Lỗi", "Họ và tên chỉ được chứa chữ cái, không được chứa số hay ký tự đặc biệt!");
            return;
        }
        if (err == TACH_TEN_TOO_FEW_WORDS) {
            showPopup(POPUP_ERROR, "Lỗi", "Vui lòng nhập đầy đủ họ và tên (tên chỉ có 1 từ, phía trước là họ và tên đệm)!");
            return;
        }

        const char* phaiStr = (stDG.editPhai == 0) ? "Nam" : "Nu";
        if (hieuChinhDocGia(rootDocGia, stDG.editingMaThe, hoChuan, tenChuan, phaiStr, stDG.editTrangThai)) {
            showPopup(POPUP_SUCCESS, "Thành Công", "Đã lưu thay đổi thông tin độc giả!");
            stDG.editingMaThe = -1;
            stDG.editingField = -1;
            stDG.activeInputId = -1;
            stDG.phaiDropdownOpen = false;
            stDG.trangThaiDropdownOpen = false;
        } else {
            showPopup(POPUP_ERROR, "Lỗi", "Không thể lưu thông tin! Kiểm tra lại họ tên.");
        }
    };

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
            xoaBoLocDocGia();
        }
    }

    // Cac nut thao tac
    float rW_Add = 135.0f;
    float rW_Edit = 90.0f;
    float rW_Del = 90.0f;
    float rGap = 8.0f;
    float totalRightW = rW_Add + rGap + rW_Edit + rGap + rW_Del;
    float rightX = panelRect.x + panelRect.width - 20.0f - totalRightW;

    if (GuiButton({ rightX, barY, rW_Add, 32.0f }, "+ Thêm Độc Giả", C_PRIMARY, C_TEXT, 13.5f, true, 0.35f)) {
        if (conTroMaThe >= MAX_DOCGIA) {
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

    if (GuiButton({ rightX + rW_Add + rGap, barY, rW_Edit, 32.0f }, "Sửa (F2)", C_WARNING, C_TEXT, 13.5f, true, 0.35f)) {
        if (stDG.selectedMaThe <= 0) {
            showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng click chọn 1 hàng độc giả trong bảng để sửa (hoặc bấm F2)!");
        } else {
            batDauSuaDocGia(stDG.selectedMaThe);
        }
    }

    if (GuiButton({ rightX + rW_Add + rGap + rW_Edit + rGap, barY, rW_Del, 32.0f }, "Xóa (Del)", C_DANGER, C_TEXT, 13.5f, true, 0.35f)) {
        thucHienXoaDocGia(stDG.selectedMaThe);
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
    // THANH TÌM KIẾM & LỌC ĐA TRƯỜNG (NGAY DƯỚI THANH TIÊU ĐỀ BẢNG)
    // ------------------------------------------------------------------------
    float filterBarY = (float)tableY + 34.0f;
    DrawRectangleRounded({ panelRect.x + 20.0f, filterBarY, panelRect.width - 40.0f, 32.0f }, 0.25f, 6, C_PANEL_ALT);
    DrawRectangleRoundedLinesEx({ panelRect.x + 20.0f, filterBarY, panelRect.width - 40.0f, 32.0f }, 0.25f, 6, 1.0f, C_PANEL_BORDER);

    if (coLocDocGia) {
        if (GuiButton({ panelRect.x + 24.0f, filterBarY + 3, 40.0f, 26.0f }, "X", C_DANGER, C_TEXT, 13.0f, true, 0.35f)) {
            xoaBoLocDocGia();
        }
    } else {
        DrawTextEx(g_fontBold, "Lọc:", { panelRect.x + 30, filterBarY + 8 }, 13.0f, 1.0f, C_PRIMARY);
    }

    // 1. Loc Ma The
    GuiTextInput({ panelRect.x + 85, filterBarY + 3, 80, 26 }, stDG.filterMaThe, MAX_MADOCGIA, 151, stDG.activeInputId, "");

    // 2. Loc Ho dem
    GuiTextInput({ panelRect.x + 180, filterBarY + 3, 180, 26 }, stDG.filterHo, MAX_HO, 152, stDG.activeInputId, "");

    // 3. Loc Ten
    GuiTextInput({ panelRect.x + 380, filterBarY + 3, 110, 26 }, stDG.filterTen, MAX_TEN, 153, stDG.activeInputId, "");

    // 4. Loc Phai
    const char* const filterPhaiOpts[] = { "Tất cả", "Nam", "Nữ" };
    Rectangle filterPhaiRect = { panelRect.x + 505.0f, filterBarY + 3, 85.0f, 26.0f };
    bool prevFPhai = stDG.filterPhaiOpen;
    GuiDropdown(filterPhaiRect, filterPhaiOpts, 3, stDG.filterPhai, stDG.filterPhaiOpen);
    if (stDG.filterPhaiOpen && !prevFPhai) {
        stDG.filterTrangThaiOpen = false;
        stDG.filterMuonOpen = false;
        stDG.sortDropdownOpen = false;
        stDG.phaiDropdownOpen = false;
        stDG.trangThaiDropdownOpen = false;
    }

    // 5. Loc Trang thai the
    const char* const filterTTOpts[] = { "Tất cả", "Hoạt động", "Bị khóa" };
    Rectangle filterTTRect = { panelRect.x + 595.0f, filterBarY + 3, 115.0f, 26.0f };
    bool prevFTT = stDG.filterTrangThaiOpen;
    GuiDropdown(filterTTRect, filterTTOpts, 3, stDG.filterTrangThai, stDG.filterTrangThaiOpen);
    if (stDG.filterTrangThaiOpen && !prevFTT) {
        stDG.filterPhaiOpen = false;
        stDG.filterMuonOpen = false;
        stDG.sortDropdownOpen = false;
        stDG.phaiDropdownOpen = false;
        stDG.trangThaiDropdownOpen = false;
    }

    // 6. Loc Dang muon
    const char* const filterMuonOpts[] = { "Tất cả", "Đang mượn", "Chưa mượn" };
    Rectangle filterMuonRect = { panelRect.x + 715.0f, filterBarY + 3, 125.0f, 26.0f };
    bool prevFMuon = stDG.filterMuonOpen;
    GuiDropdown(filterMuonRect, filterMuonOpts, 3, stDG.filterMuon, stDG.filterMuonOpen);
    if (stDG.filterMuonOpen && !prevFMuon) {
        stDG.filterPhaiOpen = false;
        stDG.filterTrangThaiOpen = false;
        stDG.sortDropdownOpen = false;
        stDG.phaiDropdownOpen = false;
        stDG.trangThaiDropdownOpen = false;
    }


    // Ap dung bo loc da truong
    static TheDocGia* dsFiltered[MAX_DOCGIA];
    int nFiltered = 0;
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
            int cntMuon = demSachDangMuon(dg->dsMuonTra);
            if (stDG.filterMuon == 1 && cntMuon == 0) continue;
            if (stDG.filterMuon == 2 && cntMuon > 0) continue;
        }
        dsFiltered[nFiltered++] = dg;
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

        auto luuThemDocGia = [&]() {
            char hoChuan[MAX_HO], tenChuan[MAX_TEN];
            TachTenError err = tachHoVaTen(stDG.editHo, stDG.editTen, hoChuan, MAX_HO, tenChuan, MAX_TEN);
            if (err == TACH_TEN_EMPTY) {
                showPopup(POPUP_ERROR, "Lỗi", "Họ và tên độc giả không được để trống!");
                return;
            }
            if (err == TACH_TEN_INVALID_CHAR) {
                showPopup(POPUP_ERROR, "Lỗi", "Họ và tên chỉ được chứa chữ cái, không được chứa số hay ký tự đặc biệt!");
                return;
            }
            if (err == TACH_TEN_TOO_FEW_WORDS) {
                showPopup(POPUP_ERROR, "Lỗi", "Vui lòng nhập đầy đủ họ và tên (tên chỉ có 1 từ, phía trước là họ và tên đệm)!");
                return;
            }

            char thongBaoLoi[256] = "";
            int maTheMoi = -1;
            const char* phaiStr = (stDG.editPhai == 0) ? "Nam" : "Nu";
            if (nhapVaoDocGia(&rootDocGia, hoChuan, tenChuan, phaiStr, &maTheMoi, thongBaoLoi, sizeof(thongBaoLoi))) {
                if (stDG.editTrangThai != THE_HOAT_DONG) {
                    hieuChinhDocGia(rootDocGia, maTheMoi, "", "", "", stDG.editTrangThai);
                }
                char msg[256];
                snprintf(msg, sizeof(msg), "Thêm độc giả thành công!\nMã thẻ mới được tự động cấp: %d", maTheMoi);
                showPopup(POPUP_SUCCESS, "Thành Công", msg);
                stDG.isAdding = false;
                stDG.selectedMaThe = maTheMoi;
                stDG.activeInputId = -1;
                stDG.phaiDropdownOpen = false;
                stDG.trangThaiDropdownOpen = false;
            } else {
                if (thongBaoLoi[0] != '\0') {
                    showPopup(POPUP_ERROR, "Lỗi", thongBaoLoi);
                } else {
                    showPopup(POPUP_ERROR, "Lỗi", "Không thể thêm độc giả! Vui lòng kiểm tra lại dữ liệu.");
                }
            }
        };

        if (GuiButton({ panelRect.x + 735, (float)startRowY + 4, 64, 28 }, "Lưu", C_SUCCESS, C_TEXT, 13, true, 0.35f)) {
            luuThemDocGia();
        }
        if ((stDG.activeInputId == 101 || stDG.activeInputId == 102) && IsEnterPressed()) {
            luuThemDocGia();
        }
        if (GuiButton({ panelRect.x + 810, (float)startRowY + 4, 60, 28 }, "Hủy", C_PANEL_BORDER, C_TEXT, 13, false, 0.35f)) {
            stDG.isAdding = false;
            stDG.phaiDropdownOpen = false;
            stDG.trangThaiDropdownOpen = false;
        }

        startRowY += 40;
    }

    int totalPages = (nFiltered == 0) ? 1 : ((nFiltered + stDG.pageSize - 1) / stDG.pageSize);
    if (stDG.currentPage >= totalPages) stDG.currentPage = totalPages - 1;
    if (stDG.currentPage < 0) stDG.currentPage = 0;

    int startIdx = stDG.currentPage * stDG.pageSize;
    int maxRowsOnPage = stDG.isAdding ? (stDG.pageSize - 1) : stDG.pageSize;
    int endIdx = std::min(startIdx + maxRowsOnPage, nFiltered);

    // ========================================================================
    // DIEU HUONG BAN PHIM VA PHIM TAT CHO TAB DOC GIA
    // ========================================================================
    if (!IsUIInputBlocked() && !stDG.isAdding) {
        bool ctrl = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);

        if (stDG.editingMaThe != -1) {
            // Dang o che do sua dong truc tiep
            if (IsEnterPressed()) {
                luuSuaDocGia();
            } else if (IsKeyPressed(KEY_ESCAPE)) {
                stDG.editingMaThe = -1;
                stDG.activeInputId = -1;
                stDG.phaiDropdownOpen = false;
                stDG.trangThaiDropdownOpen = false;
            }
        } else if (stDG.activeInputId == -1) {
            // Khi khong co o input nao dang focus:
            // 1. Phim mui ten Len / Xuong: Chon dong trong bang
            if (nFiltered > 0) {
                int curIdx = -1;
                for (int i = 0; i < nFiltered; ++i) {
                    if (dsFiltered[i]->maThe == stDG.selectedMaThe) {
                        curIdx = i;
                        break;
                    }
                }

                if (IsKeyPressed(KEY_DOWN) || IsKeyPressedRepeat(KEY_DOWN)) {
                    if (curIdx == -1) curIdx = startIdx;
                    else if (curIdx < nFiltered - 1) curIdx++;
                    stDG.selectedMaThe = dsFiltered[curIdx]->maThe;
                    stDG.currentPage = curIdx / stDG.pageSize;
                }
                if (IsKeyPressed(KEY_UP) || IsKeyPressedRepeat(KEY_UP)) {
                    if (curIdx == -1) curIdx = endIdx - 1;
                    else if (curIdx > 0) curIdx--;
                    stDG.selectedMaThe = dsFiltered[curIdx]->maThe;
                    stDG.currentPage = curIdx / stDG.pageSize;
                }
                if (IsKeyPressed(KEY_HOME)) {
                    curIdx = startIdx;
                    if (curIdx < nFiltered) stDG.selectedMaThe = dsFiltered[curIdx]->maThe;
                }
                if (IsKeyPressed(KEY_END)) {
                    curIdx = endIdx - 1;
                    if (curIdx >= 0 && curIdx < nFiltered) stDG.selectedMaThe = dsFiltered[curIdx]->maThe;
                }
                // Left / Right hoac PageUp / PageDown chuyen trang
                if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_PAGE_UP)) {
                    if (stDG.currentPage > 0) {
                        stDG.currentPage--;
                        int newIdx = stDG.currentPage * stDG.pageSize;
                        if (newIdx < nFiltered) stDG.selectedMaThe = dsFiltered[newIdx]->maThe;
                    }
                }
                if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_PAGE_DOWN)) {
                    if (stDG.currentPage < totalPages - 1) {
                        stDG.currentPage++;
                        int newIdx = stDG.currentPage * stDG.pageSize;
                        if (newIdx < nFiltered) stDG.selectedMaThe = dsFiltered[newIdx]->maThe;
                    }
                }
            }

            // 2. Enter hoac F2 hoac Ctrl + E: Bat dau sua doc gia dang chon
            if (IsEnterPressed() || IsKeyPressed(KEY_F2) || (ctrl && IsKeyPressed(KEY_E))) {
                if (stDG.selectedMaThe > 0) batDauSuaDocGia(stDG.selectedMaThe);
                else showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng chọn 1 hàng độc giả trong bảng rồi bấm Enter hoặc F2 để sửa!");
            }

            // 3. Delete hoac Ctrl + D: Xoa doc gia dang chon
            if (IsKeyPressed(KEY_DELETE) || (ctrl && IsKeyPressed(KEY_D))) {
                if (stDG.selectedMaThe > 0) thucHienXoaDocGia(stDG.selectedMaThe);
                else showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng chọn 1 hàng độc giả trong bảng rồi bấm Delete để xóa!");
            }

            // 4. Ctrl + N hoac Insert: Mo form them moi doc gia
            if ((ctrl && IsKeyPressed(KEY_N)) || IsKeyPressed(KEY_INSERT)) {
                if (conTroMaThe >= MAX_DOCGIA) {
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
                xoaBoLocDocGia();
            }
        }
    }

    for (int i = startIdx; i < endIdx; ++i) {
        int rY = startRowY + (i - startIdx) * 34;
        Rectangle rRect = { panelRect.x + 20, (float)rY, panelRect.width - 40, 32.0f };

        TheDocGia* curDG = dsFiltered[i];
        bool isEditingThisRow = (curDG->maThe == stDG.editingMaThe);
        bool isSelected = (curDG->maThe == stDG.selectedMaThe);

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
            stDG.contextTargetMaThe = curDG->maThe;
            stDG.contextTargetField = cellField;
            stDG.selectedMaThe = curDG->maThe;
        }
        if (!IsUIInputBlocked() && rowHovered && cellField >= 0 && !dropdownOpen && !isEditingThisRow &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            bool doubleClick = IsDoubleClickTarget(1000000 + curDG->maThe * 8 + cellField);
            stDG.selectedMaThe = curDG->maThe;
            stDG.activeInputId = -1;
            if (doubleClick && cellField >= 1 && cellField <= 4) {
                batDauSuaDocGia(curDG->maThe);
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
        DrawTextEx(g_fontBold, buf, { panelRect.x + 30, (float)rY + 7 }, 13.5f, 1.0f, C_TEXT);

        snprintf(buf, sizeof(buf), "%d", curDG->maThe);
        DrawTextEx(g_fontBold, buf, { panelRect.x + 85, (float)rY + 7 }, 14, 1.0f, C_PRIMARY);

        // Che do chinh sua
        if (isEditingThisRow) {
            bool editHo = (stDG.editingField == -1 || stDG.editingField == 1);
            bool editTen = (stDG.editingField == -1 || stDG.editingField == 2);
            bool editPhai = (stDG.editingField == -1 || stDG.editingField == 3);
            bool editTrangThai = (stDG.editingField == -1 || stDG.editingField == 4);

            if (editHo) GuiTextInput({ panelRect.x + 180, (float)rY + 3, 180, 26 }, stDG.editHo, MAX_HO, 201, stDG.activeInputId, "Họ đệm...");
            else DrawTextEx(g_fontBold, curDG->ho, { panelRect.x + 180, (float)rY + 7 }, 13.5f, 1.0f, C_TEXT);
            if (editTen) GuiTextInput({ panelRect.x + 380, (float)rY + 3, 110, 26 }, stDG.editTen, MAX_TEN, 202, stDG.activeInputId, "Tên...");
            else DrawTextEx(g_fontBold, curDG->ten, { panelRect.x + 380, (float)rY + 7 }, 13.5f, 1.0f, C_TEXT);

            if (editPhai) {
                activePhaiDropRect = { panelRect.x + 505.0f, (float)rY + 3, 85.0f, 26.0f };
                bool prevPhaiOpen = stDG.phaiDropdownOpen;
                GuiDropdown(activePhaiDropRect, phaiOptions, 2, stDG.editPhai, stDG.phaiDropdownOpen);
                if (stDG.phaiDropdownOpen && !prevPhaiOpen) {
                    stDG.trangThaiDropdownOpen = false;
                    stDG.sortDropdownOpen = false;
                }
            } else DrawTextEx(g_fontBold, strcmp(curDG->phai, "Nu") == 0 ? "Nữ" : "Nam", { panelRect.x + 510, (float)rY + 7 }, 13.5f, 1.0f, C_TEXT);

            if (editTrangThai) {
                activeTrangThaiDropRect = { panelRect.x + 600.0f, (float)rY + 3, 120.0f, 26.0f };
                int editTrangThaiIdx = (stDG.editTrangThai == THE_HOAT_DONG ? 0 : 1);
                Color curTTCol = (stDG.editTrangThai == THE_HOAT_DONG ? C_SUCCESS : C_DANGER);
                bool prevTTOpen = stDG.trangThaiDropdownOpen;
                GuiDropdown(activeTrangThaiDropRect, trangThaiOptions, 2, editTrangThaiIdx, stDG.trangThaiDropdownOpen, curTTCol);
                stDG.editTrangThai = (editTrangThaiIdx == 0 ? THE_HOAT_DONG : THE_KHOA);
                if (stDG.trangThaiDropdownOpen && !prevTTOpen) {
                    stDG.phaiDropdownOpen = false;
                    stDG.sortDropdownOpen = false;
                }
            } else DrawTextEx(g_fontBold, curDG->trangThai == THE_HOAT_DONG ? "Hoạt động" : "Bị khóa",
                              { panelRect.x + 610, (float)rY + 7 }, 13.5f, 1.0f,
                              curDG->trangThai == THE_HOAT_DONG ? C_SUCCESS : C_DANGER);

            if (GuiButton({ panelRect.x + 735, (float)rY + 3, 64, 26 }, "Lưu", C_SUCCESS, C_TEXT, 12, true, 0.35f)) {
                luuSuaDocGia();
            }
            if ((stDG.activeInputId == 201 || stDG.activeInputId == 202) && IsEnterPressed()) {
                luuSuaDocGia();
            }
            if (GuiButton({ panelRect.x + 810, (float)rY + 3, 60, 26 }, "Hủy", C_PANEL_BORDER, C_TEXT, 12, false, 0.35f)) {
                stDG.editingMaThe = -1;
                stDG.activeInputId = -1;
                stDG.phaiDropdownOpen = false;
                stDG.trangThaiDropdownOpen = false;
            }
        } else {
            // Hien thi du lieu dong
            DrawTextEx(g_fontBold, curDG->ho, { panelRect.x + 180, (float)rY + 7 }, 13.5f, 1.0f, C_TEXT);
            DrawTextEx(g_fontBold, curDG->ten, { panelRect.x + 380, (float)rY + 7 }, 13.5f, 1.0f, C_TEXT);
            DrawTextEx(g_fontBold, strcmp(curDG->phai, "Nu") == 0 ? "Nữ" : "Nam", { panelRect.x + 510, (float)rY + 7 }, 13.5f, 1.0f, C_TEXT);

            if (curDG->trangThai == THE_HOAT_DONG) {
                DrawTextEx(g_fontBold, "Hoạt động", { panelRect.x + 610, (float)rY + 7 }, 13.5f, 1.0f, C_SUCCESS);
            } else {
                DrawTextEx(g_fontBold, "Bị khóa", { panelRect.x + 610, (float)rY + 7 }, 13.5f, 1.0f, C_DANGER);
            }

            int cnt = demSachDangMuon(curDG->dsMuonTra);
            snprintf(buf, sizeof(buf), "%d / 3 cuốn", cnt);
            DrawTextEx(g_fontBold, buf, { panelRect.x + 735, (float)rY + 7 }, 13.5f, 1.0f, C_MUTED);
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
                    case 5: snprintf(value, sizeof(value), "%d / 3 cuốn", demSachDangMuon(p->data.dsMuonTra)); break;
                }
                SetClipboardText(value);
            }
        } else if (chosen == 1 && !canEdit) {
            thucHienXoaDocGia(stDG.contextTargetMaThe);
        } else if (chosen == 1 && canEdit) {
            stDG.selectedMaThe = stDG.contextTargetMaThe;
            batDauSuaDocGia(stDG.contextTargetMaThe);
            stDG.editingField = stDG.contextTargetField;
            if (stDG.contextTargetField == 1) stDG.activeInputId = 201;
            else if (stDG.contextTargetField == 2) stDG.activeInputId = 202;
            else if (stDG.contextTargetField == 3) stDG.phaiDropdownOpen = true;
            else if (stDG.contextTargetField == 4) stDG.trangThaiDropdownOpen = true;
        } else if (chosen == 2) {
            thucHienXoaDocGia(stDG.contextTargetMaThe);
        }
    }

    if (nFiltered == 0 && !stDG.isAdding) {
        DrawTextEx(g_fontBold, "Không tìm thấy độc giả nào phù hợp với bộ lọc!",
                   { panelRect.x + 280, (float)startRowY + 30 }, 14.0f, 1.0f, C_MUTED);
    }

    // Pagination
    char pageStr[64];
    if (coLocDocGia) {
        snprintf(pageStr, sizeof(pageStr), "Trang %d / %d (Khớp: %d / Tổng: %d độc giả)",
                 stDG.currentPage + 1, totalPages, nFiltered, dsTam.n);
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
