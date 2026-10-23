#include "UI.h"
#include "UIConfig.h"
#include "UIWidgets.h"
#include "UIDatePicker.h"
#include "UITabs.h"
#include "../DauSach/DauSach.h"
#include "../DocGia/DocGia.h"

// Dinh nghia cac bien toan cuc phong chu va hop thoai
Font g_fontReg = {};
Font g_fontBold = {};
ModalPopup g_popup;
DatePickerState g_datePicker;

void chayChuongTrinh(TreeDocGia& rootDocGia, DanhSachDauSach& dsDauSach) {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(SCREEN_W, SCREEN_H, "Hệ Thống Quản Lý Thư Viện");
    SetWindowMinSize(1024, 600);
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);

    // Bang ma Unicode Tieng Viet va Ky hieu UI (mang tinh)
    int codepoints[1024];
    int numCodepoints = 0;
    for (int i = 32; i <= 126; ++i) codepoints[numCodepoints++] = i;
    for (int i = 160; i <= 255; ++i) codepoints[numCodepoints++] = i;
    for (int i = 256; i <= 383; ++i) codepoints[numCodepoints++] = i;
    for (int i = 384; i <= 591; ++i) codepoints[numCodepoints++] = i;
    for (int i = 0x1EA0; i <= 0x1EF9; ++i) codepoints[numCodepoints++] = i;
    for (int i = 0x2000; i <= 0x206F; ++i) codepoints[numCodepoints++] = i; // General Punctuation (Bullet •, dashes)

    g_fontReg  = LoadFontEx("assets/fonts/Roboto-Regular.ttf", 28, codepoints, numCodepoints);
    g_fontBold = LoadFontEx("assets/fonts/Roboto-Bold.ttf", 32, codepoints, numCodepoints);

    if (g_fontReg.texture.id > 0) SetTextureFilter(g_fontReg.texture, TEXTURE_FILTER_BILINEAR);
    if (g_fontBold.texture.id > 0) SetTextureFilter(g_fontBold.texture, TEXTURE_FILTER_BILINEAR);

    AppTab currentTab = TAB_TONG_QUAN;

    StateOverview stOV;
    StateDocGia   stDG;
    StateDauSach  stDS;
    StateMuonTra  stMT;

    Date now = layNgayHienTai();
    char strToday[20];
    dinhDangNgay(now, strToday, sizeof(strToday));
    saoChepChuoi(stMT.ngayMuon, strToday, sizeof(stMT.ngayMuon));
    saoChepChuoi(stMT.ngayTra, strToday, sizeof(stMT.ngayTra));

    while (!WindowShouldClose()) {
        int screenW = GetScreenWidth();
        int screenH = GetScreenHeight();

        if (IsKeyPressed(KEY_ESCAPE)) {
            if (stOV.showFullOverdueModal) {
                stOV.showFullOverdueModal = false;
            } else if (stDS.showDMSModal) {
                stDS.showDMSModal = false;
            } else if (stDG.isAdding) {
                stDG.isAdding = false;
            } else if (stDG.editingMaThe != -1) {
                stDG.editingMaThe = -1;
            } else if (stDS.isAdding) {
                stDS.isAdding = false;
            } else if (stDS.editingISBN[0] != '\0') {
                stDS.editingISBN[0] = '\0';
            }
        }

        BeginDrawing();
        ClearBackground(C_BG);

        // ====================================================================
        // 1. SIDEBAR
        // ====================================================================
        DrawRectangle(0, 0, SIDEBAR_W, screenH, C_SIDEBAR);
        DrawRectangleLinesEx({ 0, 0, (float)SIDEBAR_W, (float)screenH }, 1.0f, C_PANEL_BORDER);

        DrawTextEx(g_fontBold, "THƯ VIỆN", { 24.0f, 22.0f }, 24.0f, 1.0f, C_PRIMARY);
        DrawTextEx(g_fontReg, "Hệ Thống Quản Lý", { 24.0f, 52.0f }, 13.0f, 1.0f, C_MUTED);
        DrawLine(18, 76, SIDEBAR_W - 18, 76, C_PANEL_BORDER);

        for (int i = 0; i < TOTAL_TABS; ++i) {
            Rectangle tabRect = { 14.0f, (float)(95 + i * 54), (float)(SIDEBAR_W - 28), 44.0f };
            bool isCurrent = (currentTab == (AppTab)i);
            Color bg = isCurrent ? C_PRIMARY : C_PANEL;
            Color fg = isCurrent ? C_TEXT : C_MUTED;
            if (GuiButton(tabRect, TAB_NAMES[i], bg, fg, 15, isCurrent, 0.35f)) {
                if (!stOV.showFullOverdueModal && !stDS.showDMSModal) {
                    currentTab = (AppTab)i;
                }
            }
        }

        // Phim tat chuyen tab nhanh Ctrl+1..4 va Ctrl+S de luu du lieu
        bool ctrl = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
        if (!g_popup.active && !stOV.showFullOverdueModal && !stDS.showDMSModal) {
            if (ctrl && IsKeyPressed(KEY_ONE))   currentTab = TAB_TONG_QUAN;
            if (ctrl && IsKeyPressed(KEY_TWO))   currentTab = TAB_DOC_GIA;
            if (ctrl && IsKeyPressed(KEY_THREE)) currentTab = TAB_DAU_SACH;
            if (ctrl && IsKeyPressed(KEY_FOUR))  currentTab = TAB_MUON_TRA;
            if (ctrl && IsKeyPressed(KEY_S)) {
                bool okDS = ghiFileDauSach(dsDauSach, FILE_DATA_DAUSACH);
                bool okDG = ghiFileDocGia(rootDocGia, FILE_DATA_DOCGIA);
                if (okDS && okDG) {
                    showPopup(POPUP_SUCCESS, "Thành Công",
                              "Đã lưu toàn bộ dữ liệu Đầu Sách và Độc Giả vào tập tin an toàn!");
                } else {
                    showPopup(POPUP_ERROR, "Lỗi",
                              "Không thể lưu dữ liệu ra file! Vui lòng kiểm tra quyền ghi tập tin.");
                }
            }
        }

        DrawLine(18, screenH - 58, SIDEBAR_W - 18, screenH - 58, C_PANEL_BORDER);
        DrawTextEx(g_fontReg, "Ctrl + S: Lưu file", { 24.0f, (float)(screenH - 48) }, 13.0f, 1.0f, C_SUCCESS);
        DrawTextEx(g_fontReg, "Phím ESC: Hủy / Đóng", { 24.0f, (float)(screenH - 28) }, 13.0f, 1.0f, C_MUTED);

        // ====================================================================
        // 2. MAIN HEADER
        // ====================================================================
        DrawRectangle(SIDEBAR_W, 0, screenW - SIDEBAR_W, 58, C_SIDEBAR);
        DrawLine(SIDEBAR_W, 58, screenW, 58, C_PANEL_BORDER);
        DrawTextEx(g_fontBold, TAB_NAMES[currentTab], { (float)(SIDEBAR_W + 24), 16.0f }, 21.0f, 1.0f, C_TEXT);

        // Phim tat F11 tuy chon phong to/thu nho
        if (IsKeyPressed(KEY_F11)) {
            if (IsWindowMaximized()) RestoreWindow();
            else MaximizeWindow();
        }

        // ====================================================================
        // 3. MAIN CONTENT
        // ====================================================================
        float panelX = (float)(SIDEBAR_W + 20);
        float panelY = 75.0f;
        float panelW = (float)(screenW - SIDEBAR_W - 40);
        float panelH = (float)(screenH - panelY - 20);
        Rectangle panelRect = { panelX, panelY, panelW, panelH };

        switch (currentTab) {
            case TAB_TONG_QUAN:
                renderTabOverview(rootDocGia, dsDauSach, stOV, panelRect, screenW, screenH);
                break;
            case TAB_DOC_GIA:
                renderTabDocGia(rootDocGia, stDG, panelRect);
                break;
            case TAB_DAU_SACH:
                renderTabDauSach(dsDauSach, stDS, panelRect, screenW, screenH);
                break;
            case TAB_MUON_TRA:
                renderTabMuonTra(rootDocGia, dsDauSach, stMT, panelRect);
                break;
            default:
                break;
        }

        // ====================================================================
        // 4. RENDER DATE PICKER OVERLAY & MODAL POPUP DIALOG
        // ====================================================================
        GuiDatePickerOverlay();
        RenderModalPopup();

        EndDrawing();
    }

    if (g_fontReg.texture.id > 0) UnloadFont(g_fontReg);
    if (g_fontBold.texture.id > 0) UnloadFont(g_fontBold);

    CloseWindow();
}
