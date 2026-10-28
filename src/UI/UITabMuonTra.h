#pragma once
#ifndef UI_TAB_MUONTRA_H
#define UI_TAB_MUONTRA_H

#include "raylib.h"
#include "UIConfig.h"
#include "UIWidgets.h"
#include "UIDatePicker.h"
#include "UIState.h"
#include "../DocGia/DocGia.h"
#include "../DauSach/DauSach.h"
#include "../MuonTra/MuonTra.h"

#include <cstdio>
#include <cstring>
#include <cstdlib>

// ============================================================================
// File: UITabMuonTra.h - Giao dien muon, tra va bao mat sach
// ============================================================================

// Overlay goi y ma the doc gia
inline void veOverlayGoiYDocGia(Rectangle dropRect, float itemH, const SuggestDocGia* list, int count, int selIdx) {
    Vector2 mousePos = GetMousePosition();

    // Do bong overlay
    for (int s = 0; s < 3; ++s) {
        float spread = (float)(3 - s) * 2.5f;
        float offsetY = (float)(s + 1) * 2.0f;
        unsigned char shadowAlpha = (unsigned char)(g_lightTheme ? (8 + s * 6) : (12 + s * 8));
        DrawRectangleRounded(
            { dropRect.x - spread, dropRect.y - spread + offsetY, dropRect.width + spread * 2.0f, dropRect.height + spread * 2.0f },
            0.10f, 6, Color{ 0, 0, 0, shadowAlpha }
        );
    }

    Color bg = g_lightTheme ? Color{ 255, 255, 255, 255 } : Color{ 30, 32, 48, 255 };
    DrawRectangleRounded(dropRect, 0.10f, 6, bg);
    DrawRectangleRoundedLinesEx(dropRect, 0.10f, 6, 1.2f, C_PANEL_BORDER);

    Font fBold = (g_fontBold.texture.id > 0) ? g_fontBold : g_fontReg;
    Font fReg  = (g_fontReg.texture.id > 0)  ? g_fontReg  : g_fontBold;

    if (count == 0) {
        DrawTextEx(fReg, "Không tìm thấy độc giả phù hợp.", { dropRect.x + 14.0f, dropRect.y + 11.0f }, 13.0f, 1.0f, C_MUTED);
        return;
    }

    for (int i = 0; i < count; ++i) {
        Rectangle itemRect = { dropRect.x + 4.0f, dropRect.y + 4.0f + i * itemH, dropRect.width - 8.0f, itemH - 2.0f };
        bool itemHovered = CheckCollisionPointRec(mousePos, itemRect);
        bool isSel = (i == selIdx);

        if (isSel) {
            DrawRectangleRounded(itemRect, 0.16f, 4, C_SELECTED_BG);
            DrawRectangleRoundedLinesEx(itemRect, 0.16f, 4, 1.0f, C_SELECTED_BORDER);
        } else if (itemHovered) {
            Color hoverBg = g_lightTheme ? Color{ 241, 245, 249, 255 } : Color{ 38, 40, 58, 255 };
            DrawRectangleRounded(itemRect, 0.16f, 4, hoverBg);
        }

        float textY = itemRect.y + (itemRect.height - 14.0f) / 2.0f;

        // Ma the dang tag #1234
        char sMa[16];
        snprintf(sMa, sizeof(sMa), "#%d", list[i].maThe);
        DrawTextEx(fBold, sMa, { itemRect.x + 10.0f, textY }, 13.5f, 1.0f, C_PRIMARY);

        // Ho ten doc gia
        float nameMaxW = dropRect.width - 200.0f;
        char shortTen[64];
        catNganChuoiUTF8(list[i].hoTen, shortTen, sizeof(shortTen), fBold, 13.0f, nameMaxW);
        DrawTextEx(fBold, shortTen, { itemRect.x + 65.0f, textY }, 13.0f, 1.0f, C_TEXT);

        // Huy hieu trang thai the & so sach muon
        bool hoatDong = (list[i].trangThai == THE_HOAT_DONG);
        char sTT[64];
        snprintf(sTT, sizeof(sTT), "%s (%d/3)", hoatDong ? "Hoạt động" : "Bị khóa", list[i].soSachMuon);

        float pillW = 100.0f;
        float pillH = 20.0f;
        float pillX = itemRect.x + itemRect.width - pillW - 6.0f;
        float pillY = itemRect.y + (itemRect.height - pillH) / 2.0f;
        Rectangle pillRect = { pillX, pillY, pillW, pillH };

        Color badgeColor = hoatDong ? C_SUCCESS : C_DANGER;
        Color badgeBg = badgeColor;
        badgeBg.a = g_lightTheme ? 28 : 36;

        DrawRectangleRounded(pillRect, 0.35f, 4, badgeBg);
        Vector2 ttSz = MeasureTextEx(fBold, sTT, 11.5f, 1.0f);
        DrawTextEx(fBold, sTT, { pillX + (pillW - ttSz.x) / 2.0f, pillY + (pillH - 12.0f) / 2.0f }, 11.5f, 1.0f, badgeColor);
    }
}

// Overlay goi y ma sach
inline void veOverlayGoiYSach(Rectangle dropRect, float itemH, const SuggestSach* list, int count, int selIdx) {
    Vector2 mousePos = GetMousePosition();

    // Do bong overlay
    for (int s = 0; s < 3; ++s) {
        float spread = (float)(3 - s) * 2.5f;
        float offsetY = (float)(s + 1) * 2.0f;
        unsigned char shadowAlpha = (unsigned char)(g_lightTheme ? (8 + s * 6) : (12 + s * 8));
        DrawRectangleRounded(
            { dropRect.x - spread, dropRect.y - spread + offsetY, dropRect.width + spread * 2.0f, dropRect.height + spread * 2.0f },
            0.10f, 6, Color{ 0, 0, 0, shadowAlpha }
        );
    }

    Color bg = g_lightTheme ? Color{ 255, 255, 255, 255 } : Color{ 30, 32, 48, 255 };
    DrawRectangleRounded(dropRect, 0.10f, 6, bg);
    DrawRectangleRoundedLinesEx(dropRect, 0.10f, 6, 1.2f, C_PANEL_BORDER);

    Font fBold = (g_fontBold.texture.id > 0) ? g_fontBold : g_fontReg;
    Font fReg  = (g_fontReg.texture.id > 0)  ? g_fontReg  : g_fontBold;

    if (count == 0) {
        DrawTextEx(fReg, "Không có cuốn sách nào phù hợp sẵn sàng cho mượn.", { dropRect.x + 14.0f, dropRect.y + 11.0f }, 13.0f, 1.0f, C_MUTED);
        return;
    }

    for (int i = 0; i < count; ++i) {
        Rectangle itemRect = { dropRect.x + 4.0f, dropRect.y + 4.0f + i * itemH, dropRect.width - 8.0f, itemH - 2.0f };
        bool itemHovered = CheckCollisionPointRec(mousePos, itemRect);
        bool isSel = (i == selIdx);

        if (isSel) {
            DrawRectangleRounded(itemRect, 0.16f, 4, C_SELECTED_BG);
            DrawRectangleRoundedLinesEx(itemRect, 0.16f, 4, 1.0f, C_SELECTED_BORDER);
        } else if (itemHovered) {
            Color hoverBg = g_lightTheme ? Color{ 241, 245, 249, 255 } : Color{ 38, 40, 58, 255 };
            DrawRectangleRounded(itemRect, 0.16f, 4, hoverBg);
        }

        float textY = itemRect.y + (itemRect.height - 14.0f) / 2.0f;

        // Ma sach (ban sao)
        DrawTextEx(fBold, list[i].maSach, { itemRect.x + 10.0f, textY }, 13.0f, 1.0f, C_PRIMARY);

        // Ten dau sach
        float maxTenW = dropRect.width - 165.0f - 130.0f;
        char shortTen[MAX_TENSACH];
        catNganChuoiUTF8(list[i].tenSach, shortTen, sizeof(shortTen), fBold, 13.0f, maxTenW);
        DrawTextEx(fBold, shortTen, { itemRect.x + 160.0f, textY }, 13.0f, 1.0f, C_TEXT);

        // Vi tri dat sach tren gia
        char sViTri[64];
        snprintf(sViTri, sizeof(sViTri), "Vị trí: %s", list[i].viTri);
        Vector2 vtSz = MeasureTextEx(fReg, sViTri, 12.0f, 1.0f);
        DrawTextEx(fReg, sViTri, { itemRect.x + itemRect.width - vtSz.x - 8.0f, textY + 1.0f }, 12.0f, 1.0f, C_MUTED);
    }
}

struct ContextBoiThuongSach {
    TreeDocGia* pRoot;
    StateMuonTra* pState;
    int maThe;
    char maSach[MAX_MASACH];
};

static void thucHienXacNhanBoiThuong(ContextBoiThuongSach* ctx) {
    char thongBaoLoi[MAX_THONGBAOLOI] = "";
    ctx->pState->selectedMaSachTra[0] = '\0';
    if (thucHienBoiThuongMatSach(*ctx->pRoot, ctx->maThe, ctx->maSach, thongBaoLoi, sizeof(thongBaoLoi))) {
        showPopup(POPUP_SUCCESS, "Thành Công", "Đã ghi nhận bồi thường sách mất thành công!\nQuyền mượn sách của độc giả đã được khôi phục.");
    } else {
        showPopup(POPUP_ERROR, "Lỗi", thongBaoLoi[0] != '\0' ? thongBaoLoi : "Không thể ghi nhận bồi thường sách!");
    }
}

struct ContextBaoMatSach {
    TreeDocGia* pRoot;
    DanhSachDauSach* pDs;
    StateMuonTra* pState;
    int maThe;
    char maSach[MAX_MASACH];
    Date ngayMat;
};

static void thucHienXacNhanBaoMat(ContextBaoMatSach* ctx) {
    char thongBaoLoi[MAX_THONGBAOLOI] = "";
    ctx->pState->selectedMaSachTra[0] = '\0';
    if (thucHienBaoMatSach(*ctx->pRoot, *ctx->pDs, ctx->maThe, ctx->maSach, ctx->ngayMat, thongBaoLoi, sizeof(thongBaoLoi))) {
        showPopup(POPUP_SUCCESS, "Thành Công",
                  "Đã ghi nhận làm mất sách thành công!\nTrạng thái cuốn sách đã chuyển vĩnh viễn sang ĐÃ THANH LÝ.");
    } else {
        showPopup(POPUP_ERROR, "Lỗi", thongBaoLoi[0] != '\0' ? thongBaoLoi : "Không thể ghi nhận báo mất sách!");
    }
}

inline void renderTabMuonTra(TreeDocGia& rootDocGia, DanhSachDauSach& dsDauSach, StateMuonTra& stMT, Rectangle panelRect) {
    GuiPanel(panelRect, "QUẢN LÝ MƯỢN TRẢ SÁCH (TỐI ĐA 3 CUỐN, HẠN 7 NGÀY)");

    if (stMT.ngayMuon[0] == '\0') {
        Date curToday = layNgayHienTai();
        dinhDangNgay(curToday, stMT.ngayMuon, sizeof(stMT.ngayMuon));
    }
    if (stMT.ngayTra[0] == '\0') {
        Date curToday = layNgayHienTai();
        dinhDangNgay(curToday, stMT.ngayTra, sizeof(stMT.ngayTra));
    }

    // ------------------------------------------------------------------------
    // 1. O NHAP MA THE DOC GIA & XU LY GOI Y
    // ------------------------------------------------------------------------
    DrawTextEx(g_fontBold, "Nhập Mã thẻ độc giả:", { panelRect.x + 24, panelRect.y + 55 }, 15, 1.0f, C_TEXT);
    Rectangle rectMaThe = { panelRect.x + 24, panelRect.y + 79, 200, 36 };

    const int MAX_SUGGEST_DG = 6;
    SuggestDocGia listDG[MAX_SUGGEST_DG];
    int countDG = 0;
    if (stMT.activeInputId == 40 && !g_nativeDialogShownThisFrame) {
        timGoiYDocGia(rootDocGia, stMT.maThe, listDG, MAX_SUGGEST_DG, countDG);
    }

    float chieuRongMenuGoiYDG = 380.0f;
    float chieuCaoHangGoiYDG = 34.0f;
    float chieuCaoMenuGoiYDG = (countDG > 0 ? (float)countDG * chieuCaoHangGoiYDG + 8.0f : 38.0f);
    Rectangle vungMenuGoiYDG = { rectMaThe.x, rectMaThe.y + rectMaThe.height + 4.0f, chieuRongMenuGoiYDG, chieuCaoMenuGoiYDG };

    Vector2 mousePos = GetMousePosition();

    // Bat su kien click chon goi y doc gia truoc khi GuiTextInput unfocus
    if (stMT.activeInputId == 40) {
        if (CheckCollisionPointRec(mousePos, vungMenuGoiYDG)) {
            float toaDoYTuongDoi = mousePos.y - (vungMenuGoiYDG.y + 4.0f);
            if (toaDoYTuongDoi >= 0) {
                int chiMucHover = (int)(toaDoYTuongDoi / chieuCaoHangGoiYDG);
                if (chiMucHover >= 0 && chiMucHover < countDG) {
                    stMT.suggestHoverIdx = chiMucHover;
                    if (!IsUIInputBlocked() && IsMouseClickAvailable(MOUSE_BUTTON_LEFT)) {
                        ConsumeMouseClick(MOUSE_BUTTON_LEFT);
                        snprintf(stMT.maThe, sizeof(stMT.maThe), "%d", listDG[chiMucHover].maThe);
                        stMT.checkedMaThe = listDG[chiMucHover].maThe;
                        stMT.selectedMaSachTra[0] = '\0';
                        stMT.activeInputId = -1;
                        stMT.suggestHoverIdx = -1;
                    }
                }
            }
        } else if (!IsUIInputBlocked() && !CheckCollisionPointRec(mousePos, rectMaThe) && IsMouseClickAvailable(MOUSE_BUTTON_LEFT)) {
            // Click ra ngoai o nhap lieu -> an goi y
            ConsumeMouseClick(MOUSE_BUTTON_LEFT);
            stMT.activeInputId = -1;
            stMT.suggestHoverIdx = -1;
        }

        if (stMT.activeInputId == 40) {
            if (IsKeyPressed(KEY_ESCAPE)) {
                stMT.activeInputId = -1;
                stMT.suggestHoverIdx = -1;
            }
            if (IsKeyPressed(KEY_DOWN)) {
                stMT.suggestHoverIdx++;
                if (countDG > 0 && stMT.suggestHoverIdx >= countDG) stMT.suggestHoverIdx = 0;
            }
            if (IsKeyPressed(KEY_UP)) {
                stMT.suggestHoverIdx--;
                if (countDG > 0 && stMT.suggestHoverIdx < 0) stMT.suggestHoverIdx = countDG - 1;
            }
            if (IsEnterPressed() && stMT.suggestHoverIdx >= 0 && stMT.suggestHoverIdx < countDG) {
                snprintf(stMT.maThe, sizeof(stMT.maThe), "%d", listDG[stMT.suggestHoverIdx].maThe);
                stMT.checkedMaThe = listDG[stMT.suggestHoverIdx].maThe;
                stMT.selectedMaSachTra[0] = '\0';
                stMT.activeInputId = -1;
                stMT.suggestHoverIdx = -1;
            }
        }
    }

    GuiTextInput(rectMaThe, stMT.maThe, MAX_MADOCGIA, 40, stMT.activeInputId, "Nhập mã thẻ...", true);

    bool doLookup = GuiButton({ panelRect.x + 235, panelRect.y + 79, 130, 36 }, "Tra Cứu Thẻ", C_PRIMARY, C_TEXT, 14, true, 0.35f);
    if (stMT.activeInputId == 40 && IsEnterPressed()) doLookup = true;

    if (doLookup) {
        stMT.selectedMaSachTra[0] = '\0';
        bool allSpace = true;
        for (int i = 0; stMT.maThe[i]; ++i) if (stMT.maThe[i] != ' ') { allSpace = false; break; }

        if (allSpace) {
            showPopup(POPUP_ERROR, "Lỗi", "Mã thẻ độc giả không được để trống!");
            stMT.checkedMaThe = -1;
        } else if (strchr(stMT.maThe, ' ') != nullptr) {
            showPopup(POPUP_ERROR, "Lỗi", "Mã thẻ không được chứa khoảng trắng!");
            stMT.checkedMaThe = -1;
        } else if (strspn(stMT.maThe, "0123456789") != strlen(stMT.maThe)) {
            showPopup(POPUP_ERROR, "Lỗi", "Mã thẻ chỉ được chứa ký tự số!");
            stMT.checkedMaThe = -1;
        } else {
            int maThe = std::atoi(stMT.maThe);
            if (timKiemDocGia(rootDocGia, maThe) == nullptr) {
                showPopup(POPUP_ERROR, "Lỗi", "Mã thẻ độc giả không tồn tại trên hệ thống!");
                stMT.checkedMaThe = -1;
            } else {
                stMT.checkedMaThe = maThe;
            }
        }
    }

    Rectangle vungMenuGoiYSach = { 0, 0, 0, 0 };
    const int MAX_SUGGEST_SACH = 6;
    SuggestSach listSach[MAX_SUGGEST_SACH];
    int countSach = 0;
    float chieuCaoHangGoiYSach = 30.0f;

    NodeDocGia* pDG = (stMT.checkedMaThe > 0) ? timKiemDocGia(rootDocGia, stMT.checkedMaThe) : nullptr;

    // Thu thap cac ma sach dang muon hoac dang bao mat neu da co doc gia
    char dsMaDangMuon[10][MAX_MASACH];
    int soLuongSachDangMuon = 0;
    if (pDG != nullptr) {
        soLuongSachDangMuon = layDanhSachMaSachDangMuon(pDG->data, dsMaDangMuon, 10);
    }

    // ========================================================================
    // DIEU HUONG BAN PHIM VA PHIM TAT CHO TAB MUON TRA
    // ========================================================================
    bool kichHoatTraSachQuaPhimTat = false;
    bool kichHoatBaoMatQuaPhimTat = false;

    if (!g_nativeDialogShownThisFrame && stMT.activeInputId == -1) {
        bool ctrl = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);

        // 1. Ctrl + F: Focus nhanh vao o nhap Ma the
        if (ctrl && IsKeyPressed(KEY_F)) {
            stMT.activeInputId = 40;
        }

        // 2. Ctrl + N hoac Insert: Focus nhanh vao o nhap Ma sach muon
        if ((ctrl && IsKeyPressed(KEY_N)) || IsKeyPressed(KEY_INSERT)) {
            if (pDG != nullptr) stMT.activeInputId = 41;
            else stMT.activeInputId = 40;
        }

        // 3. Phim Up / Down chon sach trong danh sach dang muon
        if (pDG != nullptr && soLuongSachDangMuon > 0) {
            int chiMucSachDangChon = -1;
            for (int k = 0; k < soLuongSachDangMuon; ++k) {
                if (strcmp(dsMaDangMuon[k], stMT.selectedMaSachTra) == 0) {
                    chiMucSachDangChon = k;
                    break;
                }
            }

            if (IsKeyPressed(KEY_DOWN) || IsKeyPressedRepeat(KEY_DOWN)) {
                if (chiMucSachDangChon == -1) chiMucSachDangChon = 0;
                else if (chiMucSachDangChon < soLuongSachDangMuon - 1) chiMucSachDangChon++;
                saoChepChuoi(stMT.selectedMaSachTra, dsMaDangMuon[chiMucSachDangChon], MAX_MASACH);
            }
            if (IsKeyPressed(KEY_UP) || IsKeyPressedRepeat(KEY_UP)) {
                if (chiMucSachDangChon == -1) chiMucSachDangChon = soLuongSachDangMuon - 1;
                else if (chiMucSachDangChon > 0) chiMucSachDangChon--;
                saoChepChuoi(stMT.selectedMaSachTra, dsMaDangMuon[chiMucSachDangChon], MAX_MASACH);
            }

            // 4. Enter: Tra cuon sach dang chon
            if (IsEnterPressed() && stMT.selectedMaSachTra[0] != '\0') {
                kichHoatTraSachQuaPhimTat = true;
            }

            // 5. Delete: Bao mat cuon sach dang chon
            if (IsKeyPressed(KEY_DELETE) && stMT.selectedMaSachTra[0] != '\0') {
                kichHoatBaoMatQuaPhimTat = true;
            }
        }
    }

    if (pDG != nullptr) {
        TheDocGia& dg = pDG->data;
        Rectangle cardRect = { panelRect.x + 24, panelRect.y + 128.0f, panelRect.width - 48, 88.0f };
        DrawRectangleRounded(cardRect, 0.1f, 6, C_PANEL_ALT);
        DrawRectangleRoundedLinesEx(cardRect, 0.1f, 6, 1.0f, C_PANEL_BORDER);

        char card[256];
        snprintf(card, sizeof(card), "Độc giả: %s %s   |   Mã thẻ: %d   |   Phái: %s   |   Trạng thái: %s",
                 dg.ho, dg.ten, dg.maThe, (strcmp(dg.phai, "Nu") == 0 ? "Nữ" : "Nam"),
                 (dg.trangThai == THE_HOAT_DONG ? "HOẠT ĐỘNG" : "BỊ KHÓA"));
        DrawTextEx(g_fontBold, card, { cardRect.x + 18, cardRect.y + 14 }, 15, 1.0f, dg.trangThai == THE_HOAT_DONG ? C_SUCCESS : C_DANGER);

        int soSach = demSachDangMuonDocGia(dg);
        snprintf(card, sizeof(card), "• Số sách đang mượn: %d / 3 cuốn", soSach);
        DrawTextEx(g_fontBold, card, { cardRect.x + 18, cardRect.y + 38 }, 14, 1.0f, C_TEXT);

        Date curDate = layNgayHienTai();
        char lyDo[150];
        bool duDieuKien = kiemTraDieuKienMuon(dg, curDate, lyDo, sizeof(lyDo));
        if (!duDieuKien) {
            DrawTextEx(g_fontBold, lyDo, { cardRect.x + 18, cardRect.y + 60 }, 14, 1.0f, C_DANGER);
        } else {
            DrawTextEx(g_fontBold, "• Độc giả đủ điều kiện mượn sách tiếp theo.", { cardRect.x + 18, cardRect.y + 60 }, 14, 1.0f, C_SUCCESS);
        }

        // Bang liet ke sach dang muon
        DrawTextEx(g_fontBold, "DANH SÁCH SÁCH ĐỘC GIẢ ĐANG MƯỢN (CHỌN 1 CUỐN ĐỂ TRẢ HOẶC BÁO MẤT):", { panelRect.x + 24, panelRect.y + 228 }, 14, 1.0f, C_WARNING);

        int tableY = (int)panelRect.y + 252;
        DrawRectangleRounded({ panelRect.x + 24.0f, (float)tableY, panelRect.width - 48.0f, 28.0f }, 0.25f, 6, C_SIDEBAR);
        DrawTextEx(g_fontBold, "STT", { panelRect.x + 35, (float)tableY + 6 }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(g_fontBold, "Mã Sách", { panelRect.x + 90, (float)tableY + 6 }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(g_fontBold, "Tên Sách", { panelRect.x + 240, (float)tableY + 6 }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(g_fontBold, "Ngày Mượn", { panelRect.x + panelRect.width - 440, (float)tableY + 6 }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(g_fontBold, "Số Ngày Đã Giữ", { panelRect.x + panelRect.width - 310, (float)tableY + 6 }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(g_fontBold, "Tình Trạng", { panelRect.x + panelRect.width - 170, (float)tableY + 6 }, 13.5f, 1.0f, C_TEXT);

        MuonTra dsMuonHienTai[10];
        int soLuongHienThi = layDanhSachMuonHienTai(dg, dsMuonHienTai, 10);
        for (int rowIdx = 0; rowIdx < soLuongHienThi; ++rowIdx) {
            const MuonTra& p = dsMuonHienTai[rowIdx];
            int toaDoYHang = tableY + 32 + rowIdx * 30;
            Rectangle vungHang = { panelRect.x + 24, (float)toaDoYHang, panelRect.width - 48, 28.0f };
            bool isSel = (strcmp(stMT.selectedMaSachTra, p.maSach) == 0);
            Color bg = isSel ? C_SELECTED_BG : (rowIdx % 2 ? C_PANEL_ALT : C_PANEL);

            bool overlayHovered = (stMT.activeInputId == 40 && CheckCollisionPointRec(mousePos, vungMenuGoiYDG)) ||
                                  (stMT.activeInputId == 41 && CheckCollisionPointRec(mousePos, vungMenuGoiYSach));
            if (CheckCollisionPointRec(mousePos, vungHang) && !g_nativeDialogShownThisFrame && !overlayHovered) {
                if (!IsUIInputBlocked() && IsMouseClickAvailable(MOUSE_BUTTON_LEFT)) {
                    ConsumeMouseClick(MOUSE_BUTTON_LEFT);
                    saoChepChuoi(stMT.selectedMaSachTra, p.maSach, MAX_MASACH);
                }
            }

            DrawRectangleRounded(vungHang, 0.25f, 6, bg);
            if (isSel) {
                DrawRectangleRoundedLinesEx(vungHang, 0.25f, 6, 1.0f, C_SELECTED_BORDER);
            }

            char num[16];
            snprintf(num, sizeof(num), "%d", rowIdx + 1);
            DrawTextEx(g_fontBold, num, { panelRect.x + 35, (float)toaDoYHang + 5 }, 13.5f, 1.0f, C_TEXT);
            DrawTextEx(g_fontBold, p.maSach, { panelRect.x + 90, (float)toaDoYHang + 5 }, 13.5f, 1.0f, (p.trangThai == MUON_LAM_MAT) ? C_DANGER : C_TEXT);

            char tSach[MAX_TENSACH] = "";
            layTenSachTheoMa(dsDauSach, p.maSach, tSach, sizeof(tSach));
            float doRongToiDaTenSach = (panelRect.width - 440.0f) - 240.0f - 10.0f;
            char shortTSach[MAX_TENSACH];
            catNganChuoiUTF8(tSach, shortTSach, sizeof(shortTSach), g_fontBold, 13.5f, doRongToiDaTenSach);
            DrawTextEx(g_fontBold, shortTSach, { panelRect.x + 240, (float)toaDoYHang + 5 }, 13.5f, 1.0f, C_TEXT);

            char strNg[20];
            dinhDangNgay(p.ngayMuon, strNg, sizeof(strNg));
            DrawTextEx(g_fontBold, strNg, { panelRect.x + panelRect.width - 440, (float)toaDoYHang + 5 }, 13.5f, 1.0f, C_TEXT);

            if (p.trangThai == MUON_LAM_MAT) {
                DrawTextEx(g_fontBold, "Đã báo mất", { panelRect.x + panelRect.width - 310, (float)toaDoYHang + 5 }, 13.5f, 1.0f, C_DANGER);
                DrawTextEx(g_fontBold, "MẤT (CẦN ĐỀN)", { panelRect.x + panelRect.width - 170, (float)toaDoYHang + 5 }, 13.5f, 1.0f, C_DANGER);
            } else {
                int daGiu = khoangCachNgay(p.ngayMuon, curDate);
                int quaHan = tinhSoNgayQuaHan(p.ngayMuon, curDate);
                    snprintf(num, sizeof(num), "%d ngày", daGiu);
                    DrawTextEx(g_fontBold, num, { panelRect.x + panelRect.width - 310, (float)toaDoYHang + 5 }, 13.5f, 1.0f, C_TEXT);

                    if (quaHan > 0) {
                        char qhStr[32];
                        snprintf(qhStr, sizeof(qhStr), "Quá hạn %d ngày", quaHan);
                        DrawTextEx(g_fontBold, qhStr, { panelRect.x + panelRect.width - 170, (float)toaDoYHang + 5 }, 13.5f, 1.0f, C_DANGER);
                    } else {
                        DrawTextEx(g_fontBold, "Trong hạn", { panelRect.x + panelRect.width - 170, (float)toaDoYHang + 5 }, 13.5f, 1.0f, C_SUCCESS);
                    }
                }
            }

        if (soLuongHienThi == 0) {
            DrawTextEx(g_fontBold, "Độc giả hiện không mượn cuốn sách nào.", { panelRect.x + 35, (float)tableY + 38 }, 14, 1.0f, C_TEXT);
        }

        // 2 Khung thao tac ben duoi
        float toaDoYVungThaoTac = timMax(panelRect.y + 380.0f, panelRect.y + panelRect.height - 150.0f);
        DrawLine((int)panelRect.x + 24, (int)toaDoYVungThaoTac - 8, (int)panelRect.x + (int)panelRect.width - 24, (int)toaDoYVungThaoTac - 8, C_PANEL_BORDER);

        float nuaChieuRongKhungThaoTac = (panelRect.width - 48.0f - 24.0f) / 2.0f;
        float toaDoXKhungMuon = panelRect.x + 24.0f;
        float toaDoXKhungTraBaoMat = toaDoXKhungMuon + nuaChieuRongKhungThaoTac + 24.0f;

        // Khung Muon Sach (Trai)
        DrawTextEx(g_fontBold, "THAO TÁC MƯỢN SÁCH MỚI:", { toaDoXKhungMuon, toaDoYVungThaoTac + 8 }, 14, 1.0f, C_PRIMARY);
        DrawTextEx(g_fontBold, "Mã sách (ISBN-XX):", { toaDoXKhungMuon, toaDoYVungThaoTac + 32 }, 13.5f, 1.0f, C_TEXT);
        float maSachInputW = timMax(160.0f, nuaChieuRongKhungThaoTac * 0.55f);
        Rectangle rectMaSach = { toaDoXKhungMuon, toaDoYVungThaoTac + 52, maSachInputW, 34 };

        if (stMT.activeInputId == 41 && !g_nativeDialogShownThisFrame) {
            timGoiYSach(dsDauSach, stMT.maSachMuon, listSach, MAX_SUGGEST_SACH, countSach);
        }

        float chieuRongMenuGoiYSach = timMax(maSachInputW, 480.0f);
        float chieuCaoHangGoiYSach = 34.0f;
        float chieuCaoMenuGoiYSach = (countSach > 0 ? (float)countSach * chieuCaoHangGoiYSach + 8.0f : 38.0f);
        float toaDoYMenuGoiYSach = rectMaSach.y - chieuCaoMenuGoiYSach - 4.0f;
        vungMenuGoiYSach = { rectMaSach.x, toaDoYMenuGoiYSach, chieuRongMenuGoiYSach, chieuCaoMenuGoiYSach };

        if (stMT.activeInputId == 41) {
            if (CheckCollisionPointRec(mousePos, vungMenuGoiYSach)) {
                float toaDoYTuongDoi = mousePos.y - (vungMenuGoiYSach.y + 4.0f);
                if (toaDoYTuongDoi >= 0) {
                    int chiMucHover = (int)(toaDoYTuongDoi / chieuCaoHangGoiYSach);
                    if (chiMucHover >= 0 && chiMucHover < countSach) {
                        stMT.suggestHoverIdx = chiMucHover;
                        if (!IsUIInputBlocked() && IsMouseClickAvailable(MOUSE_BUTTON_LEFT)) {
                            ConsumeMouseClick(MOUSE_BUTTON_LEFT);
                            saoChepChuoi(stMT.maSachMuon, listSach[chiMucHover].maSach, MAX_MASACH);
                            stMT.activeInputId = -1;
                            stMT.suggestHoverIdx = -1;
                        }
                    }
                }
            } else if (!IsUIInputBlocked() && !CheckCollisionPointRec(mousePos, rectMaSach) && IsMouseClickAvailable(MOUSE_BUTTON_LEFT)) {
                ConsumeMouseClick(MOUSE_BUTTON_LEFT);
                stMT.activeInputId = -1;
                stMT.suggestHoverIdx = -1;
            }

            if (stMT.activeInputId == 41) {
                if (IsKeyPressed(KEY_ESCAPE)) {
                    stMT.activeInputId = -1;
                    stMT.suggestHoverIdx = -1;
                }
                if (IsKeyPressed(KEY_DOWN)) {
                    stMT.suggestHoverIdx++;
                    if (countSach > 0 && stMT.suggestHoverIdx >= countSach) stMT.suggestHoverIdx = 0;
                }
                if (IsKeyPressed(KEY_UP)) {
                    stMT.suggestHoverIdx--;
                    if (countSach > 0 && stMT.suggestHoverIdx < 0) stMT.suggestHoverIdx = countSach - 1;
                }
                if (IsEnterPressed() && stMT.suggestHoverIdx >= 0 && stMT.suggestHoverIdx < countSach) {
                    saoChepChuoi(stMT.maSachMuon, listSach[stMT.suggestHoverIdx].maSach, MAX_MASACH);
                    stMT.activeInputId = -1;
                    stMT.suggestHoverIdx = -1;
                }
            }
        }

        GuiTextInput(rectMaSach, stMT.maSachMuon, MAX_MASACH, 41, stMT.activeInputId, "VD: 978-604-01-01");

        DrawTextEx(g_fontBold, "Ngày mượn (DD/MM/YYYY):", { toaDoXKhungMuon + maSachInputW + 12, toaDoYVungThaoTac + 32 }, 13.5f, 1.0f, C_TEXT);
        float ngayMuonInputW = timMax(120.0f, nuaChieuRongKhungThaoTac - maSachInputW - 12);
        float calBtnW = 46.0f;
        float muonDateFieldW = ngayMuonInputW - calBtnW - 6.0f;
        GuiTextInput({ toaDoXKhungMuon + maSachInputW + 12, toaDoYVungThaoTac + 52, muonDateFieldW, 34 }, stMT.ngayMuon, (int)sizeof(stMT.ngayMuon), 42, stMT.activeInputId, "DD/MM/YYYY");
        Rectangle calMuonRect = { toaDoXKhungMuon + maSachInputW + 12 + muonDateFieldW + 6.0f, toaDoYVungThaoTac + 52, calBtnW, 34.0f };
        if (GuiButton(calMuonRect, "Lịch", C_PANEL_ALT, C_PRIMARY, 13.5f, true, 0.35f)) {
            OpenDatePicker(stMT.ngayMuon, calMuonRect);
        }

        bool doBorrow = GuiButton({ toaDoXKhungMuon, toaDoYVungThaoTac + 96, timMin(220.0f, nuaChieuRongKhungThaoTac), 36 }, "Xác Nhận Mượn Sách", C_PRIMARY, C_TEXT, 14, true, 0.35f);
        if ((stMT.activeInputId == 41 || stMT.activeInputId == 42) && IsEnterPressed()) doBorrow = true;
        if (doBorrow) {
            Date dMuon;
            if (!docNgayTuChuoi(stMT.ngayMuon, dMuon)) {
                showPopup(POPUP_ERROR, "Lỗi", "Định dạng ngày mượn không hợp lệ (DD/MM/YYYY)!");
            } else {
                char thongBaoLoi[MAX_THONGBAOLOI] = "";
                if (thucHienMuonSach(rootDocGia, dsDauSach, stMT.checkedMaThe, stMT.maSachMuon, dMuon, thongBaoLoi, sizeof(thongBaoLoi))) {
                    showPopup(POPUP_SUCCESS, "Thành Công",
                              "Đã ghi nhận mượn sách thành công!\nQuy định: Thời gian mượn tối đa là 7 ngày.");
                    stMT.maSachMuon[0] = '\0';
                } else {
                    showPopup(POPUP_ERROR, "Lỗi", thongBaoLoi[0] != '\0' ? thongBaoLoi : "Không thể ghi nhận mượn sách!");
                }
            }
        }

        // Khung Tra / Bao Mat Sach (Phai)
        bool isLostBook = (stMT.selectedMaSachTra[0] != '\0' && laSachBaoMat(dg, stMT.selectedMaSachTra));

        if (isLostBook) {
            DrawTextEx(g_fontBold, "XỬ LÝ SÁCH BÁO MẤT (BỒI THƯỜNG / ĐỀN SÁCH):", { toaDoXKhungTraBaoMat, toaDoYVungThaoTac + 8 }, 14, 1.0f, C_DANGER);
            char selStr[128];
            snprintf(selStr, sizeof(selStr), "Sách đã chọn: %s (ĐÃ BÁO MẤT)", stMT.selectedMaSachTra);
            DrawTextEx(g_fontBold, selStr, { toaDoXKhungTraBaoMat, toaDoYVungThaoTac + 32 }, 13, 1.0f, C_DANGER);
            DrawTextEx(g_fontBold, "Vui lòng thu tiền bồi hoàn từ độc giả và nhấn xác nhận để mở khóa thẻ.", { toaDoXKhungTraBaoMat, toaDoYVungThaoTac + 58 }, 13.0f, 1.0f, C_TEXT);

            bool doCompensate = GuiButton({ toaDoXKhungTraBaoMat, toaDoYVungThaoTac + 96, timMin(240.0f, nuaChieuRongKhungThaoTac), 36 }, "Xác Nhận Đã Bồi Thường", C_SUCCESS, C_TEXT, 14, true, 0.35f);
            if (kichHoatTraSachQuaPhimTat) doCompensate = true;
            if (doCompensate) {
                char maSachCopy[MAX_MASACH];
                saoChepChuoi(maSachCopy, stMT.selectedMaSachTra, sizeof(maSachCopy));
                int maTheDG = stMT.checkedMaThe;
                char tSach[MAX_TENSACH] = "";
                layTenSachTheoMa(dsDauSach, maSachCopy, tSach, sizeof(tSach));
                char msg[512];
                snprintf(msg, sizeof(msg),
                         "Xác nhận độc giả đã BỒI THƯỜNG / ĐỀN BÙ đầy đủ cuốn sách sau?\n"
                         "• Mã sách: %s\n"
                         "• Tên sách: %s\n"
                         "• Độc giả: %s %s (Mã thẻ: %d)\n\n"
                         "Sau khi xác nhận, tình trạng phạt nợ sách mất sẽ được xóa và quyền mượn sách của độc giả sẽ được khôi phục.",
                         maSachCopy, tSach, pDG->data.ho, pDG->data.ten, maTheDG);

                ContextBoiThuongSach ctx;
                ctx.pRoot = &rootDocGia;
                ctx.pState = &stMT;
                ctx.maThe = maTheDG;
                saoChepChuoi(ctx.maSach, maSachCopy, sizeof(ctx.maSach));

                showConfirmDanger("Xác Nhận Bồi Thường", msg, thucHienXacNhanBoiThuong, ctx, "Xác Nhận", "Hủy Bỏ");
            }
        } else {
            DrawTextEx(g_fontBold, "THAO TÁC TRẢ / BÁO MẤT SÁCH ĐÃ CHỌN:", { toaDoXKhungTraBaoMat, toaDoYVungThaoTac + 8 }, 14, 1.0f, C_WARNING);
            char selStr[128];
            snprintf(selStr, sizeof(selStr), "Sách đã chọn: %s", stMT.selectedMaSachTra[0] != '\0' ? stMT.selectedMaSachTra : "(Chưa chọn cuốn nào)");
            DrawTextEx(g_fontBold, selStr, { toaDoXKhungTraBaoMat, toaDoYVungThaoTac + 32 }, 13, 1.0f, stMT.selectedMaSachTra[0] != '\0' ? C_TEXT : C_MUTED);

            DrawTextEx(g_fontBold, "Ngày trả / báo mất:", { toaDoXKhungTraBaoMat, toaDoYVungThaoTac + 58 }, 13.5f, 1.0f, C_TEXT);
            float rightDateFieldW = 115.0f;
            GuiTextInput({ toaDoXKhungTraBaoMat + 135.0f, toaDoYVungThaoTac + 52, rightDateFieldW, 32 }, stMT.ngayTra, (int)sizeof(stMT.ngayTra), 43, stMT.activeInputId, "DD/MM/YYYY");
            Rectangle calTraRect = { toaDoXKhungTraBaoMat + 135.0f + rightDateFieldW + 6.0f, toaDoYVungThaoTac + 52, calBtnW, 32.0f };
            if (GuiButton(calTraRect, "Lịch", C_PANEL_ALT, C_PRIMARY, 13.5f, true, 0.35f)) {
                OpenDatePicker(stMT.ngayTra, calTraRect);
            }

            float doRongNutTraSach = timMin(140.0f, (nuaChieuRongKhungThaoTac - 12.0f) * 0.48f);
            float doRongNutBaoMat = timMin(160.0f, (nuaChieuRongKhungThaoTac - 12.0f) * 0.52f);
            bool doReturn = GuiButton({ toaDoXKhungTraBaoMat, toaDoYVungThaoTac + 96, doRongNutTraSach, 36 }, "Trả Sách", C_SUCCESS, C_TEXT, 14, true, 0.35f);
            if (stMT.activeInputId == 43 && IsEnterPressed()) doReturn = true;
            if (kichHoatTraSachQuaPhimTat) doReturn = true;
            if (doReturn) {
                Date dTra;
                if (stMT.selectedMaSachTra[0] == '\0') {
                    showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng click chọn 1 cuốn sách trong bảng trên để trả!");
                } else if (!docNgayTuChuoi(stMT.ngayTra, dTra)) {
                    showPopup(POPUP_ERROR, "Lỗi", "Định dạng ngày trả không hợp lệ (DD/MM/YYYY)!");
                } else {
                    int qh = 0;
                    char thongBaoLoi[MAX_THONGBAOLOI] = "";
                    if (thucHienTraSach(rootDocGia, dsDauSach, stMT.checkedMaThe, stMT.selectedMaSachTra, dTra, qh, thongBaoLoi, sizeof(thongBaoLoi))) {
                        if (qh > 0) {
                            char msg[MAX_THONGBAOLOI];
                            snprintf(msg, sizeof(msg), "Trả sách thành công nhưng bị QUÁ HẠN %d ngày!\nVui lòng nhắc nhở độc giả.", qh);
                            showPopup(POPUP_WARNING, "Cảnh Báo", msg);
                        } else {
                            showPopup(POPUP_SUCCESS, "Thành Công", "Độc giả đã trả sách đúng hạn thành công!");
                        }
                        stMT.selectedMaSachTra[0] = '\0';
                    } else {
                        showPopup(POPUP_ERROR, "Lỗi", thongBaoLoi[0] != '\0' ? thongBaoLoi : "Không thể thực hiện trả sách!");
                    }
                }
            }

            bool doReportLost = GuiButton({ toaDoXKhungTraBaoMat + doRongNutTraSach + 12.0f, toaDoYVungThaoTac + 96, doRongNutBaoMat, 36 }, "Báo Mất Sách", C_DANGER, C_TEXT, 14, true, 0.35f);
            if (kichHoatBaoMatQuaPhimTat) doReportLost = true;
            if (doReportLost) {
                Date dMat;
                if (stMT.selectedMaSachTra[0] == '\0') {
                    showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng click chọn 1 cuốn sách trong bảng trên để báo mất!");
                } else if (!docNgayTuChuoi(stMT.ngayTra, dMat)) {
                    showPopup(POPUP_ERROR, "Lỗi", "Định dạng ngày báo mất không hợp lệ (DD/MM/YYYY)!");
                } else {
                    char tSach[MAX_TENSACH] = "";
                    layTenSachTheoMa(dsDauSach, stMT.selectedMaSachTra, tSach, sizeof(tSach));
                    char maSachCopy[MAX_MASACH];
                    saoChepChuoi(maSachCopy, stMT.selectedMaSachTra, sizeof(maSachCopy));
                    int maTheDG = stMT.checkedMaThe;

                    char msg[512];
                    snprintf(msg, sizeof(msg),
                             "Bạn có chắc chắn muốn ghi nhận BÁO MẤT cuốn sách sau?\n"
                             "• Mã sách: %s\n"
                             "• Tên sách: %s\n"
                             "• Độc giả mượn: %s %s (Mã thẻ: %d)\n"
                             "• Ngày báo mất: %02d/%02d/%04d",
                             maSachCopy, tSach, pDG->data.ho, pDG->data.ten, maTheDG,
                             dMat.ngay, dMat.thang, dMat.nam);

                    ContextBaoMatSach ctx;
                    ctx.pRoot = &rootDocGia;
                    ctx.pDs = &dsDauSach;
                    ctx.pState = &stMT;
                    ctx.maThe = maTheDG;
                    saoChepChuoi(ctx.maSach, maSachCopy, sizeof(ctx.maSach));
                    ctx.ngayMat = dMat;

                    showConfirmDanger("Cảnh Báo", msg, thucHienXacNhanBaoMat, ctx, "Xác Nhận", "Hủy Bỏ");
                }
            }
        }
    } else if (stMT.checkedMaThe > 0) {
        showPopup(POPUP_ERROR, "Lỗi", "Mã thẻ độc giả không tồn tại trên hệ thống!");
        stMT.checkedMaThe = -1;
    }

    // ========================================================================
    // VE OVERLAY GOI Y (Duoc ve cuoi cung de hien thi noi tren cung)
    // ========================================================================
    if (stMT.activeInputId == 40 && !g_nativeDialogShownThisFrame) {
        veOverlayGoiYDocGia(vungMenuGoiYDG, chieuCaoHangGoiYDG, listDG, countDG, stMT.suggestHoverIdx);
    }
    if (stMT.activeInputId == 41 && !g_nativeDialogShownThisFrame) {
        veOverlayGoiYSach(vungMenuGoiYSach, chieuCaoHangGoiYSach, listSach, countSach, stMT.suggestHoverIdx);
    }
}

#endif // UI_TAB_MUONTRA_H
