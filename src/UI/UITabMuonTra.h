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
#include <algorithm>

// ============================================================================
// File: UITabMuonTra.h - Giao dien muon, tra va bao mat sach
// ============================================================================

// --- CẤU TRÚC PHỤ TRỢ GỢI Ý TỰ ĐỘNG (AUTOCOMPLETE) ---
struct SuggestDocGia {
    int maThe;
    char hoTen[MAX_HO + MAX_TEN + 2];
    int trangThai;
    int soSachMuon;
};

inline void timGoiYDocGia(TreeDocGia root, const char* query, SuggestDocGia* outList, int maxOut, int& count) {
    if (root == nullptr || count >= maxOut) return;

    timGoiYDocGia(root->pLeft, query, outList, maxOut, count);
    if (count >= maxOut) return;

    bool match = false;
    char strMa[16];
    snprintf(strMa, sizeof(strMa), "%d", root->data.maThe);

    char hoTen[MAX_HO + MAX_TEN + 2];
    snprintf(hoTen, sizeof(hoTen), "%s %s", root->data.ho, root->data.ten);

    if (query == nullptr || query[0] == '\0') {
        match = true;
    } else {
        if (strstr(strMa, query) != nullptr || chuaChuoiConKhongPhanBietHoaThuong(hoTen, query)) {
            match = true;
        }
    }

    if (match) {
        outList[count].maThe = root->data.maThe;
        saoChepChuoi(outList[count].hoTen, hoTen, sizeof(outList[count].hoTen));
        outList[count].trangThai = root->data.trangThai;
        outList[count].soSachMuon = demSachDangMuon(root->data.dsMuonTra);
        count++;
    }

    if (count < maxOut) {
        timGoiYDocGia(root->pRight, query, outList, maxOut, count);
    }
}

struct SuggestSach {
    char maSach[MAX_MASACH];
    char tenSach[MAX_TENSACH];
    char viTri[MAX_VITRI];
};

inline void timGoiYSach(const DanhSachDauSach& dsDauSach, const char* query, SuggestSach* outList, int maxOut, int& count) {
    count = 0;
    if (maxOut <= 0) return;

    for (int i = 0; i < dsDauSach.n && count < maxOut; ++i) {
        DauSach* pDS = dsDauSach.nodes[i];
        if (pDS == nullptr) continue;

        for (NodeDanhMucSach* pDMS = pDS->dms; pDMS != nullptr && count < maxOut; pDMS = pDMS->pNext) {
            // Chi goi y nhung cuon sach dang san sang cho muon
            if (pDMS->data.trangThai != SACH_CHO_MUON) continue;

            bool match = false;
            if (query == nullptr || query[0] == '\0') {
                match = true;
            } else {
                if (chuaChuoiConKhongPhanBietHoaThuong(pDMS->data.maSach, query) ||
                    chuaChuoiConKhongPhanBietHoaThuong(pDS->tenSach, query)) {
                    match = true;
                }
            }

            if (match) {
                saoChepChuoi(outList[count].maSach, pDMS->data.maSach, MAX_MASACH);
                saoChepChuoi(outList[count].tenSach, pDS->tenSach, MAX_TENSACH);
                saoChepChuoi(outList[count].viTri, pDMS->data.viTri, MAX_VITRI);
                count++;
            }
        }
    }
}

// --- VẼ OVERLAY GỢI Ý MÃ THẺ ĐỘC GIẢ (ĐỒNG BỘ VỚI GUIDROPDOWNOVERLAY) ---
inline void veOverlayGoiYDocGia(Rectangle dropRect, float itemH, const SuggestDocGia* list, int count, int selIdx) {
    Vector2 mousePos = GetMousePosition();

    // Bóng đổ sâu & Khung đồng bộ chuẩn GuiDropdownOverlay
    DrawRectangleRounded({ dropRect.x - 3.0f, dropRect.y - 1.0f, dropRect.width + 6.0f, dropRect.height + 6.0f }, 0.08f, 6, { 0, 0, 0, 160 });
    DrawRectangleRounded(dropRect, 0.08f, 6, C_SIDEBAR);
    DrawRectangleRoundedLinesEx(dropRect, 0.08f, 6, 1.5f, C_PRIMARY);

    Font fBold = (g_fontBold.texture.id > 0) ? g_fontBold : g_fontReg;

    if (count == 0) {
        DrawTextEx(fBold, "Không tìm thấy độc giả phù hợp.", { dropRect.x + 12.0f, dropRect.y + 8.0f }, 13.0f, 1.0f, C_MUTED);
        return;
    }

    for (int i = 0; i < count; ++i) {
        Rectangle itemRect = { dropRect.x + 2.0f, dropRect.y + 2.0f + i * itemH, dropRect.width - 4.0f, itemH - 3.0f };
        bool itemHovered = CheckCollisionPointRec(mousePos, itemRect);
        bool isSel = (i == selIdx);

        if (itemHovered || isSel) {
            DrawRectangleRounded(itemRect, 0.08f, 6, isSel ? C_PRIMARY : C_PANEL_ALT);
        }

        float textY = itemRect.y + (itemRect.height - 14.0f) / 2.0f;

        char sMa[16];
        snprintf(sMa, sizeof(sMa), "[%d]", list[i].maThe);
        DrawTextEx(fBold, sMa, { itemRect.x + 10.0f, textY }, 13.5f, 1.0f, isSel ? WHITE : C_PRIMARY);

        char shortTen[64];
        catNganChuoiUTF8(list[i].hoTen, shortTen, sizeof(shortTen), fBold, 13.0f, 150.0f);
        DrawTextEx(fBold, shortTen, { itemRect.x + 72.0f, textY }, 13.0f, 1.0f, isSel ? WHITE : C_TEXT);

        char sTT[64];
        bool hoatDong = (list[i].trangThai == THE_HOAT_DONG);
        snprintf(sTT, sizeof(sTT), "%s (%d/3)", hoatDong ? "Hoạt động" : "Bị khóa", list[i].soSachMuon);
        Color ttCol = isSel ? (hoatDong ? (g_lightTheme ? Color{ 220, 255, 230, 255 } : Color{ 20, 83, 45, 255 })
                                         : (g_lightTheme ? Color{ 255, 210, 210, 255 } : Color{ 127, 29, 29, 255 }))
                            : (hoatDong ? C_SUCCESS : C_DANGER);
        DrawTextEx(fBold, sTT, { itemRect.x + dropRect.width - 110.0f, textY }, 12.0f, 1.0f, ttCol);
    }
}

// --- VẼ OVERLAY GỢI Ý MÃ SÁCH (ĐỒNG BỘ VỚI GUIDROPDOWNOVERLAY) ---
inline void veOverlayGoiYSach(Rectangle dropRect, float itemH, const SuggestSach* list, int count, int selIdx) {
    Vector2 mousePos = GetMousePosition();

    // Bóng đổ sâu & Khung đồng bộ chuẩn GuiDropdownOverlay
    DrawRectangleRounded({ dropRect.x - 3.0f, dropRect.y - 1.0f, dropRect.width + 6.0f, dropRect.height + 6.0f }, 0.08f, 6, { 0, 0, 0, 160 });
    DrawRectangleRounded(dropRect, 0.08f, 6, C_SIDEBAR);
    DrawRectangleRoundedLinesEx(dropRect, 0.08f, 6, 1.5f, C_PRIMARY);

    Font fBold = (g_fontBold.texture.id > 0) ? g_fontBold : g_fontReg;

    if (count == 0) {
        DrawTextEx(fBold, "Không có cuốn sách nào phù hợp sẵn sàng cho mượn.", { dropRect.x + 12.0f, dropRect.y + 8.0f }, 13.0f, 1.0f, C_MUTED);
        return;
    }

    for (int i = 0; i < count; ++i) {
        Rectangle itemRect = { dropRect.x + 2.0f, dropRect.y + 2.0f + i * itemH, dropRect.width - 4.0f, itemH - 3.0f };
        bool itemHovered = CheckCollisionPointRec(mousePos, itemRect);
        bool isSel = (i == selIdx);

        if (itemHovered || isSel) {
            DrawRectangleRounded(itemRect, 0.08f, 6, isSel ? C_PRIMARY : C_PANEL_ALT);
        }

        float textY = itemRect.y + (itemRect.height - 14.0f) / 2.0f;

        DrawTextEx(fBold, list[i].maSach, { itemRect.x + 10.0f, textY }, 13.0f, 1.0f, isSel ? WHITE : C_PRIMARY);

        float maxTenW = dropRect.width - 180.0f - 95.0f;
        char shortTen[MAX_TENSACH];
        catNganChuoiUTF8(list[i].tenSach, shortTen, sizeof(shortTen), fBold, 13.0f, maxTenW);
        DrawTextEx(fBold, shortTen, { itemRect.x + 180.0f, textY }, 13.0f, 1.0f, isSel ? WHITE : C_TEXT);

        Color viTriCol = isSel ? C_TEXT : C_MUTED;
        DrawTextEx(fBold, list[i].viTri, { itemRect.x + dropRect.width - 90.0f, textY }, 12.0f, 1.0f, viTriCol);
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
    // 1. Ô NHẬP MÃ THẺ ĐỘC GIẢ & XỬ LÝ GỢI Ý
    // ------------------------------------------------------------------------
    DrawTextEx(g_fontBold, "Nhập Mã thẻ độc giả:", { panelRect.x + 24, panelRect.y + 55 }, 15, 1.0f, C_TEXT);
    Rectangle rectMaThe = { panelRect.x + 24, panelRect.y + 79, 200, 36 };

    const int MAX_SUGGEST_DG = 6;
    SuggestDocGia listDG[MAX_SUGGEST_DG];
    int countDG = 0;
    if (stMT.activeInputId == 40 && !g_nativeDialogShownThisFrame) {
        timGoiYDocGia(rootDocGia, stMT.maThe, listDG, MAX_SUGGEST_DG, countDG);
    }

    float dropWDG = 360.0f;
    float itemHDG = 30.0f;
    float dropHDG = (countDG > 0 ? countDG * itemHDG : 30.0f) + 4.0f;
    Rectangle dropRectDG = { rectMaThe.x, rectMaThe.y + rectMaThe.height + 3.0f, dropWDG, dropHDG };

    Vector2 mousePos = GetMousePosition();

    // Bắt sự kiện click chọn gợi ý độc giả trước khi GuiTextInput unfocus
    if (stMT.activeInputId == 40) {
        if (CheckCollisionPointRec(mousePos, dropRectDG)) {
            float relY = mousePos.y - (dropRectDG.y + 2.0f);
            if (relY >= 0) {
                int hIdx = (int)(relY / itemHDG);
                if (hIdx >= 0 && hIdx < countDG) {
                    stMT.suggestHoverIdx = hIdx;
                    if (!IsUIInputBlocked() && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                        snprintf(stMT.maThe, sizeof(stMT.maThe), "%d", listDG[hIdx].maThe);
                        stMT.checkedMaThe = listDG[hIdx].maThe;
                        stMT.selectedMaSachTra[0] = '\0';
                        stMT.activeInputId = -1;
                        stMT.suggestHoverIdx = -1;
                    }
                }
            }
        } else if (!IsUIInputBlocked() && !CheckCollisionPointRec(mousePos, rectMaThe) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            // Click ra ngoai o nhap lieu -> an goi y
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

    GuiTextInput(rectMaThe, stMT.maThe, MAX_MADOCGIA, 40, stMT.activeInputId, "Nhập mã thẻ...");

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

    Rectangle dropRectSach = { 0, 0, 0, 0 };
    const int MAX_SUGGEST_SACH = 6;
    SuggestSach listSach[MAX_SUGGEST_SACH];
    int countSach = 0;
    float itemHSach = 30.0f;

    NodeDocGia* pDG = (stMT.checkedMaThe > 0) ? timKiemDocGia(rootDocGia, stMT.checkedMaThe) : nullptr;

    // Thu thap cac ma sach dang muon neu da co doc gia
    char dsMaDangMuon[3][MAX_MASACH];
    int numDangMuon = 0;
    if (pDG != nullptr) {
        for (NodeMuonTra* p = pDG->data.dsMuonTra; p != nullptr && numDangMuon < 3; p = p->pNext) {
            if (p->data.trangThai == MUON_DANG_MUON) {
                saoChepChuoi(dsMaDangMuon[numDangMuon++], p->data.maSach, MAX_MASACH);
            }
        }
    }

    // ========================================================================
    // DIEU HUONG BAN PHIM VA PHIM TAT CHO TAB MUON TRA
    // ========================================================================
    bool hotkeyDoReturn = false;
    bool hotkeyDoReportLost = false;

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
        if (pDG != nullptr && numDangMuon > 0) {
            int curSelIdx = -1;
            for (int k = 0; k < numDangMuon; ++k) {
                if (strcmp(dsMaDangMuon[k], stMT.selectedMaSachTra) == 0) {
                    curSelIdx = k;
                    break;
                }
            }

            if (IsKeyPressed(KEY_DOWN) || IsKeyPressedRepeat(KEY_DOWN)) {
                if (curSelIdx == -1) curSelIdx = 0;
                else if (curSelIdx < numDangMuon - 1) curSelIdx++;
                saoChepChuoi(stMT.selectedMaSachTra, dsMaDangMuon[curSelIdx], MAX_MASACH);
            }
            if (IsKeyPressed(KEY_UP) || IsKeyPressedRepeat(KEY_UP)) {
                if (curSelIdx == -1) curSelIdx = numDangMuon - 1;
                else if (curSelIdx > 0) curSelIdx--;
                saoChepChuoi(stMT.selectedMaSachTra, dsMaDangMuon[curSelIdx], MAX_MASACH);
            }

            // 4. Enter: Tra cuon sach dang chon
            if (IsEnterPressed() && stMT.selectedMaSachTra[0] != '\0') {
                hotkeyDoReturn = true;
            }

            // 5. Delete: Bao mat cuon sach dang chon
            if (IsKeyPressed(KEY_DELETE) && stMT.selectedMaSachTra[0] != '\0') {
                hotkeyDoReportLost = true;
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

        int soSach = demSachDangMuon(dg.dsMuonTra);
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

        int rowIdx = 0;
        for (NodeMuonTra* p = dg.dsMuonTra; p != nullptr; p = p->pNext) {
            if (p->data.trangThai == MUON_DANG_MUON) {
                int rY = tableY + 32 + rowIdx * 30;
                Rectangle rRect = { panelRect.x + 24, (float)rY, panelRect.width - 48, 28.0f };
                bool isSel = (strcmp(stMT.selectedMaSachTra, p->data.maSach) == 0);
                Color bg = isSel ? C_SELECTED_BG : (rowIdx % 2 ? C_PANEL_ALT : C_PANEL);

                bool overlayHovered = (stMT.activeInputId == 40 && CheckCollisionPointRec(mousePos, dropRectDG)) ||
                                      (stMT.activeInputId == 41 && CheckCollisionPointRec(mousePos, dropRectSach));
                if (CheckCollisionPointRec(mousePos, rRect) && !g_nativeDialogShownThisFrame && !overlayHovered) {
                    if (!IsUIInputBlocked() && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                        saoChepChuoi(stMT.selectedMaSachTra, p->data.maSach, MAX_MASACH);
                    }
                }

                DrawRectangleRounded(rRect, 0.25f, 6, bg);
                if (isSel) {
                    DrawRectangleRoundedLinesEx(rRect, 0.25f, 6, 1.0f, C_SELECTED_BORDER);
                }

                char num[16];
                snprintf(num, sizeof(num), "%d", rowIdx + 1);
                DrawTextEx(g_fontBold, num, { panelRect.x + 35, (float)rY + 5 }, 13.5f, 1.0f, C_TEXT);
                DrawTextEx(g_fontBold, p->data.maSach, { panelRect.x + 90, (float)rY + 5 }, 13.5f, 1.0f, C_TEXT);

                char tSach[MAX_TENSACH] = "";
                layTenSachTheoMa(dsDauSach, p->data.maSach, tSach, sizeof(tSach));
                float maxTSachW = (panelRect.width - 440.0f) - 240.0f - 10.0f;
                char shortTSach[MAX_TENSACH];
                catNganChuoiUTF8(tSach, shortTSach, sizeof(shortTSach), g_fontBold, 13.5f, maxTSachW);
                DrawTextEx(g_fontBold, shortTSach, { panelRect.x + 240, (float)rY + 5 }, 13.5f, 1.0f, C_TEXT);

                char strNg[20];
                dinhDangNgay(p->data.ngayMuon, strNg, sizeof(strNg));
                DrawTextEx(g_fontBold, strNg, { panelRect.x + panelRect.width - 440, (float)rY + 5 }, 13.5f, 1.0f, C_TEXT);

                int daGiu = khoangCachNgay(p->data.ngayMuon, curDate);
                int quaHan = tinhSoNgayQuaHan(p->data.ngayMuon, curDate);
                snprintf(num, sizeof(num), "%d ngày", daGiu);
                DrawTextEx(g_fontBold, num, { panelRect.x + panelRect.width - 310, (float)rY + 5 }, 13.5f, 1.0f, C_TEXT);

                if (quaHan > 0) {
                    char qhStr[32];
                    snprintf(qhStr, sizeof(qhStr), "Quá hạn %d ngày", quaHan);
                    DrawTextEx(g_fontBold, qhStr, { panelRect.x + panelRect.width - 170, (float)rY + 5 }, 13.5f, 1.0f, C_DANGER);
                } else {
                    DrawTextEx(g_fontBold, "Trong hạn", { panelRect.x + panelRect.width - 170, (float)rY + 5 }, 13.5f, 1.0f, C_SUCCESS);
                }
                rowIdx++;
            }
        }

        if (rowIdx == 0) {
            DrawTextEx(g_fontBold, "Độc giả hiện không mượn cuốn sách nào.", { panelRect.x + 35, (float)tableY + 38 }, 14, 1.0f, C_TEXT);
        }

        // 2 Khung thao tac ben duoi
        float actY = std::max(panelRect.y + 380.0f, panelRect.y + panelRect.height - 150.0f);
        DrawLine((int)panelRect.x + 24, (int)actY - 8, (int)panelRect.x + (int)panelRect.width - 24, (int)actY - 8, C_PANEL_BORDER);

        float halfW = (panelRect.width - 48.0f - 24.0f) / 2.0f;
        float leftOpX = panelRect.x + 24.0f;
        float rightOpX = leftOpX + halfW + 24.0f;

        // Khung Muon Sach (Trai)
        DrawTextEx(g_fontBold, "THAO TÁC MƯỢN SÁCH MỚI:", { leftOpX, actY + 8 }, 14, 1.0f, C_PRIMARY);
        DrawTextEx(g_fontBold, "Mã sách (ISBN-XX):", { leftOpX, actY + 32 }, 13.5f, 1.0f, C_TEXT);
        float maSachInputW = std::max(160.0f, halfW * 0.55f);
        Rectangle rectMaSach = { leftOpX, actY + 52, maSachInputW, 34 };

        if (stMT.activeInputId == 41 && !g_nativeDialogShownThisFrame) {
            timGoiYSach(dsDauSach, stMT.maSachMuon, listSach, MAX_SUGGEST_SACH, countSach);
        }

        float dropWSach = std::max(maSachInputW, 460.0f);
        float dropHSach = (countSach > 0 ? countSach * itemHSach : 30.0f) + 4.0f;
        float dropYSach = rectMaSach.y - dropHSach - 4.0f;
        dropRectSach = { rectMaSach.x, dropYSach, dropWSach, dropHSach };

        if (stMT.activeInputId == 41) {
            if (CheckCollisionPointRec(mousePos, dropRectSach)) {
                float relY = mousePos.y - (dropRectSach.y + 2.0f);
                if (relY >= 0) {
                    int hIdx = (int)(relY / itemHSach);
                    if (hIdx >= 0 && hIdx < countSach) {
                        stMT.suggestHoverIdx = hIdx;
                        if (!IsUIInputBlocked() && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                            saoChepChuoi(stMT.maSachMuon, listSach[hIdx].maSach, MAX_MASACH);
                            stMT.activeInputId = -1;
                            stMT.suggestHoverIdx = -1;
                        }
                    }
                }
            } else if (!IsUIInputBlocked() && !CheckCollisionPointRec(mousePos, rectMaSach) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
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

        DrawTextEx(g_fontBold, "Ngày mượn (DD/MM/YYYY):", { leftOpX + maSachInputW + 12, actY + 32 }, 13.5f, 1.0f, C_TEXT);
        float ngayMuonInputW = std::max(120.0f, halfW - maSachInputW - 12);
        float calBtnW = 46.0f;
        float muonDateFieldW = ngayMuonInputW - calBtnW - 6.0f;
        GuiTextInput({ leftOpX + maSachInputW + 12, actY + 52, muonDateFieldW, 34 }, stMT.ngayMuon, (int)sizeof(stMT.ngayMuon), 42, stMT.activeInputId, "DD/MM/YYYY");
        Rectangle calMuonRect = { leftOpX + maSachInputW + 12 + muonDateFieldW + 6.0f, actY + 52, calBtnW, 34.0f };
        if (GuiButton(calMuonRect, "Lịch", C_PANEL_ALT, C_PRIMARY, 13.5f, true, 0.35f)) {
            OpenDatePicker(stMT.ngayMuon, calMuonRect);
        }

        bool doBorrow = GuiButton({ leftOpX, actY + 96, std::min(220.0f, halfW), 36 }, "Xác Nhận Mượn Sách", C_PRIMARY, C_TEXT, 14, true, 0.35f);
        if ((stMT.activeInputId == 41 || stMT.activeInputId == 42) && IsEnterPressed()) doBorrow = true;
        if (doBorrow) {
            Date curToday = layNgayHienTai();
            Date dMuon;
            if (!docNgayTuChuoi(stMT.ngayMuon, dMuon)) {
                showPopup(POPUP_ERROR, "Lỗi", "Định dạng ngày mượn không hợp lệ (DD/MM/YYYY)!");
            } else if (soSanhNgay(dMuon, curToday) > 0) {
                dinhDangNgay(curToday, stMT.ngayMuon, sizeof(stMT.ngayMuon));
                char warnMsg[256];
                snprintf(warnMsg, sizeof(warnMsg),
                         "Ngày mượn không được lớn hơn ngày hiện tại (%02d/%02d/%04d)!\nHệ thống đã tự động điều chỉnh về hôm nay.",
                         curToday.ngay, curToday.thang, curToday.nam);
                showPopup(POPUP_WARNING, "Cảnh Báo", warnMsg);
            } else {
                char err[150];
                if (thucHienMuonSach(rootDocGia, dsDauSach, stMT.checkedMaThe, stMT.maSachMuon, dMuon, err, sizeof(err))) {
                    showPopup(POPUP_SUCCESS, "Thành Công",
                              "Đã ghi nhận mượn sách thành công!\nQuy định: Thời gian mượn tối đa là 7 ngày.");
                    stMT.maSachMuon[0] = '\0';
                } else {
                    showPopup(POPUP_ERROR, "Lỗi", err);
                }
            }
        }

        // Khung Tra / Bao Mat Sach (Phai)
        DrawTextEx(g_fontBold, "THAO TÁC TRẢ / BÁO MẤT SÁCH ĐÃ CHỌN:", { rightOpX, actY + 8 }, 14, 1.0f, C_WARNING);
        char selStr[128];
        snprintf(selStr, sizeof(selStr), "Sách đã chọn: %s", stMT.selectedMaSachTra[0] != '\0' ? stMT.selectedMaSachTra : "(Chưa chọn cuốn nào)");
        DrawTextEx(g_fontBold, selStr, { rightOpX, actY + 32 }, 13, 1.0f, stMT.selectedMaSachTra[0] != '\0' ? C_TEXT : C_MUTED);

        DrawTextEx(g_fontBold, "Ngày trả / báo mất:", { rightOpX, actY + 58 }, 13.5f, 1.0f, C_TEXT);
        float rightDateFieldW = 115.0f;
        GuiTextInput({ rightOpX + 135.0f, actY + 52, rightDateFieldW, 32 }, stMT.ngayTra, (int)sizeof(stMT.ngayTra), 43, stMT.activeInputId, "DD/MM/YYYY");
        Rectangle calTraRect = { rightOpX + 135.0f + rightDateFieldW + 6.0f, actY + 52, calBtnW, 32.0f };
        if (GuiButton(calTraRect, "Lịch", C_PANEL_ALT, C_PRIMARY, 13.5f, true, 0.35f)) {
            OpenDatePicker(stMT.ngayTra, calTraRect);
        }

        float btnTraW = std::min(140.0f, (halfW - 12.0f) * 0.48f);
        float btnMatW = std::min(160.0f, (halfW - 12.0f) * 0.52f);
        bool doReturn = GuiButton({ rightOpX, actY + 96, btnTraW, 36 }, "Trả Sách", C_SUCCESS, C_TEXT, 14, true, 0.35f);
        if (stMT.activeInputId == 43 && IsEnterPressed()) doReturn = true;
        if (hotkeyDoReturn) doReturn = true;
        if (doReturn) {
            Date curToday = layNgayHienTai();
            Date dTra;
            if (stMT.selectedMaSachTra[0] == '\0') {
                showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng click chọn 1 cuốn sách trong bảng trên để trả!");
            } else if (!docNgayTuChuoi(stMT.ngayTra, dTra)) {
                showPopup(POPUP_ERROR, "Lỗi", "Định dạng ngày trả không hợp lệ (DD/MM/YYYY)!");
            } else if (soSanhNgay(dTra, curToday) > 0) {
                dinhDangNgay(curToday, stMT.ngayTra, sizeof(stMT.ngayTra));
                char warnMsg[256];
                snprintf(warnMsg, sizeof(warnMsg),
                         "Ngày trả không được lớn hơn ngày hiện tại (%02d/%02d/%04d)!\nHệ thống đã tự động điều chỉnh về hôm nay.",
                         curToday.ngay, curToday.thang, curToday.nam);
                showPopup(POPUP_WARNING, "Cảnh Báo", warnMsg);
            } else {
                int qh = 0;
                char err[128];
                if (thucHienTraSach(rootDocGia, dsDauSach, stMT.checkedMaThe, stMT.selectedMaSachTra, dTra, qh, err, sizeof(err))) {
                    if (qh > 0) {
                        char msg[128];
                        snprintf(msg, sizeof(msg), "Trả sách thành công nhưng bị QUÁ HẠN %d ngày!\nVui lòng nhắc nhở độc giả.", qh);
                        showPopup(POPUP_WARNING, "Cảnh Báo", msg);
                    } else {
                        showPopup(POPUP_SUCCESS, "Thành Công", "Độc giả đã trả sách đúng hạn thành công!");
                    }
                    stMT.selectedMaSachTra[0] = '\0';
                } else {
                    showPopup(POPUP_ERROR, "Lỗi", err);
                }
            }
        }

        bool doReportLost = GuiButton({ rightOpX + btnTraW + 12.0f, actY + 96, btnMatW, 36 }, "Báo Mất Sách", C_DANGER, C_TEXT, 14, true, 0.35f);
        if (hotkeyDoReportLost) doReportLost = true;
        if (doReportLost) {
            Date curToday = layNgayHienTai();
            Date dMat;
            if (stMT.selectedMaSachTra[0] == '\0') {
                showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng click chọn 1 cuốn sách trong bảng trên để báo mất!");
            } else if (!docNgayTuChuoi(stMT.ngayTra, dMat)) {
                showPopup(POPUP_ERROR, "Lỗi", "Định dạng ngày báo mất không hợp lệ (DD/MM/YYYY)!");
            } else if (soSanhNgay(dMat, curToday) > 0) {
                dinhDangNgay(curToday, stMT.ngayTra, sizeof(stMT.ngayTra));
                char warnMsg[256];
                snprintf(warnMsg, sizeof(warnMsg),
                         "Ngày báo mất không được lớn hơn ngày hiện tại (%02d/%02d/%04d)!\nHệ thống đã tự động điều chỉnh về hôm nay.",
                         curToday.ngay, curToday.thang, curToday.nam);
                showPopup(POPUP_WARNING, "Cảnh Báo", warnMsg);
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

                showConfirmDanger(
                    "Cảnh Báo",
                    msg,
                    [&rootDocGia, &dsDauSach, &stMT, maTheDG, maSachCopy, dMat]() {
                        char err[128];
                        if (thucHienBaoMatSach(rootDocGia, dsDauSach, maTheDG, maSachCopy, dMat, err, sizeof(err))) {
                            showPopup(POPUP_SUCCESS, "Thành Công",
                                      "Đã ghi nhận làm mất sách thành công!\nTrạng thái cuốn sách đã chuyển vĩnh viễn sang ĐÃ THANH LÝ.");
                            stMT.selectedMaSachTra[0] = '\0';
                        } else {
                            showPopup(POPUP_ERROR, "Lỗi", err);
                        }
                    },
                    "Xác Nhận",
                    "Hủy Bỏ"
                );
            }
        }
    } else if (stMT.checkedMaThe > 0) {
        showPopup(POPUP_ERROR, "Lỗi", "Mã thẻ độc giả không tồn tại trên hệ thống!");
        stMT.checkedMaThe = -1;
    }

    // ========================================================================
    // VẼ OVERLAY GỢI Ý (Được vẽ cuối cùng để hiển thị nổi trên cùng)
    // ========================================================================
    if (stMT.activeInputId == 40 && !g_nativeDialogShownThisFrame) {
        veOverlayGoiYDocGia(dropRectDG, itemHDG, listDG, countDG, stMT.suggestHoverIdx);
    }
    if (stMT.activeInputId == 41 && !g_nativeDialogShownThisFrame) {
        veOverlayGoiYSach(dropRectSach, itemHSach, listSach, countSach, stMT.suggestHoverIdx);
    }
}

#endif // UI_TAB_MUONTRA_H
