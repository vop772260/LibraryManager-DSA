#include "UI.h"
#include "UIConfig.h"
#include "UIWidgets.h"
#include "UIDatePicker.h"
#include "UITabs.h"
#include "../DauSach/DauSach.h"
#include "../DocGia/DocGia.h"
#ifdef __linux__
#include <csignal>
#endif

extern "C" {
    extern const unsigned char _binary_Roboto_Regular_ttf_start[];
    extern const unsigned char _binary_Roboto_Regular_ttf_end[];
    extern const unsigned char _binary_Roboto_Bold_ttf_start[];
    extern const unsigned char _binary_Roboto_Bold_ttf_end[];
}

// Dinh nghia cac bien toan cuc phong chu va hop thoai
Font g_fontReg = {};
Font g_fontBold = {};
ModalPopup g_popup;
DatePickerState g_datePicker;

#ifdef __linux__
static volatile sig_atomic_t g_sigintRequested = 0;

static void handleSigint(int) {
    g_sigintRequested = 1;
}
#endif

void chayChuongTrinh(TreeDocGia& rootDocGia, DanhSachDauSach& dsDauSach) {
#ifdef __linux__
    struct sigaction sigintAction = {};
    struct sigaction previousSigintAction = {};
    sigintAction.sa_handler = handleSigint;
    sigemptyset(&sigintAction.sa_mask);
    sigaction(SIGINT, &sigintAction, &previousSigintAction);
    g_sigintRequested = 0;
#endif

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

    int regSize  = (int)(_binary_Roboto_Regular_ttf_end - _binary_Roboto_Regular_ttf_start);
    int boldSize = (int)(_binary_Roboto_Bold_ttf_end   - _binary_Roboto_Bold_ttf_start);
    g_fontReg  = LoadFontFromMemory(".ttf", _binary_Roboto_Regular_ttf_start, regSize,  28, codepoints, numCodepoints);
    g_fontBold = LoadFontFromMemory(".ttf", _binary_Roboto_Bold_ttf_start,    boldSize, 32, codepoints, numCodepoints);

    if (g_fontReg.texture.id > 0) SetTextureFilter(g_fontReg.texture, TEXTURE_FILTER_BILINEAR);
    if (g_fontBold.texture.id > 0) SetTextureFilter(g_fontBold.texture, TEXTURE_FILTER_BILINEAR);

    AppTab currentTab = TAB_TONG_QUAN;

    StateOverview stOV;
    StateDocGia   stDG;
    StateDauSach  stDS;
    StateMuonTra  stMT;
    bool          showHotkeyHelp = false;

    Date now = layNgayHienTai();
    char strToday[20];
    dinhDangNgay(now, strToday, sizeof(strToday));
    saoChepChuoi(stMT.ngayMuon, strToday, sizeof(stMT.ngayMuon));
    saoChepChuoi(stMT.ngayTra, strToday, sizeof(stMT.ngayTra));

    while (!WindowShouldClose()
#ifdef __linux__
           && !g_sigintRequested
#endif
    ) {
        g_modalInputLock = showHotkeyHelp || stOV.showFullOverdueModal || stDS.showDMSModal || g_contextMenu.open;
        BeginGuiInputFrame();
        int screenW = GetScreenWidth();
        int screenH = GetScreenHeight();
        Rectangle themeButtonRect = { (float)screenW - 132.0f, 12.0f, 108.0f, 34.0f };
        if (!IsUIInputBlocked() && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), themeButtonRect)) {
            SetUITheme(!g_lightTheme);
        }

        // Phim tat F1 hoac ? (Shift + /) de mo / dong Huong dan phim tat
        bool noInputActive = (stDG.activeInputId == -1 && stDS.activeInputId == -1 && stMT.activeInputId == -1);
        if (!g_popup.active && !g_datePicker.active && !stOV.showFullOverdueModal && !stDS.showDMSModal &&
            (IsKeyPressed(KEY_F1) || (noInputActive && IsKeyDown(KEY_LEFT_SHIFT) && IsKeyPressed(KEY_SLASH)))) {
            showHotkeyHelp = !showHotkeyHelp;
            g_modalInputLock = showHotkeyHelp;
        }

        if (IsKeyPressed(KEY_ESCAPE)) {
            if (g_popup.active) {
                if (g_popup.isConfirm) {
                    auto cb = g_popup.onCancel;
                    g_popup.active = false;
                    if (cb) cb();
                } else {
                    auto cb = g_popup.onConfirm;
                    g_popup.active = false;
                    if (cb) cb();
                }
            } else if (showHotkeyHelp) {
                showHotkeyHelp = false;
            } else if (g_contextMenu.open) {
                g_contextMenu.open = false;
            } else if (stOV.showFullOverdueModal) {
                stOV.showFullOverdueModal = false;
            } else if (stDS.showDMSModal) {
                stDS.showDMSModal = false;
            } else if (stDG.activeInputId != -1 || stDS.activeInputId != -1 || stMT.activeInputId != -1) {
                stDG.activeInputId = -1;
                stDS.activeInputId = -1;
                stMT.activeInputId = -1;
            } else if (stDG.phaiDropdownOpen || stDG.trangThaiDropdownOpen || stDG.sortDropdownOpen ||
                       stDG.filterPhaiOpen || stDG.filterTrangThaiOpen || stDG.filterMuonOpen) {
                stDG.phaiDropdownOpen = false;
                stDG.trangThaiDropdownOpen = false;
                stDG.sortDropdownOpen = false;
                stDG.filterPhaiOpen = false;
                stDG.filterTrangThaiOpen = false;
                stDG.filterMuonOpen = false;
            } else if (stDS.viewDropdownOpen || stDS.filterTinhTrangOpen) {
                stDS.viewDropdownOpen = false;
                stDS.filterTinhTrangOpen = false;
            } else if (stDG.isAdding) {
                stDG.isAdding = false;
                stDG.phaiDropdownOpen = false;
                stDG.trangThaiDropdownOpen = false;
            } else if (stDG.editingMaThe != -1) {
                stDG.editingMaThe = -1;
                stDG.phaiDropdownOpen = false;
                stDG.trangThaiDropdownOpen = false;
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
        DrawTextEx(g_fontBold, "Hệ Thống Quản Lý", { 24.0f, 52.0f }, 14.0f, 1.0f, C_TEXT);
        DrawLine(18, 76, SIDEBAR_W - 18, 76, C_PANEL_BORDER);

        for (int i = 0; i < TOTAL_TABS; ++i) {
            Rectangle tabRect = { 14.0f, (float)(95 + i * 54), (float)(SIDEBAR_W - 28), 44.0f };
            bool isCurrent = (currentTab == (AppTab)i);
            Color bg = isCurrent ? C_PRIMARY : C_PANEL;
            Color fg = isCurrent ? C_TEXT : C_MUTED;
            if (GuiButton(tabRect, TAB_NAMES[i], bg, fg, 15, isCurrent, 0.35f)) {
                if (!stOV.showFullOverdueModal && !stDS.showDMSModal) {
                    currentTab = (AppTab)i;
                    if (currentTab == TAB_MUON_TRA) {
                        stMT.activeInputId = 40;
                    }
                }
            }
        }

        // Phim tat chuyen tab nhanh Ctrl+1..4 va Ctrl+S de luu du lieu
        bool ctrl = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
        if (!g_popup.active && !g_datePicker.active && !showHotkeyHelp && !stOV.showFullOverdueModal && !stDS.showDMSModal) {
            if (ctrl && IsKeyPressed(KEY_ONE))   currentTab = TAB_TONG_QUAN;
            if (ctrl && IsKeyPressed(KEY_TWO))   currentTab = TAB_DOC_GIA;
            if (ctrl && IsKeyPressed(KEY_THREE)) currentTab = TAB_DAU_SACH;
            if (ctrl && IsKeyPressed(KEY_FOUR)) {
                currentTab = TAB_MUON_TRA;
                stMT.activeInputId = 40;
            }
            if (ctrl && IsKeyPressed(KEY_S)) {
                bool okDS = ghiFileDauSach(dsDauSach, FILE_DATA_DAUSACH);
                bool okDMS = ghiFileDanhMucSach(dsDauSach, FILE_DATA_DANHMUCSACH);
                bool okDG = ghiFileDocGia(rootDocGia, FILE_DATA_DOCGIA);
                bool okMT = ghiFileMuonTra(rootDocGia, FILE_DATA_MUONTRA);
                if (okDS && okDMS && okDG && okMT) {
                    showPopup(POPUP_SUCCESS, "Thành Công", "Đã lưu dữ liệu thành công!");
                } else {
                    showPopup(POPUP_ERROR, "Lỗi",
                              "Không thể lưu dữ liệu ra file! Vui lòng kiểm tra quyền ghi tập tin.");
                }
            }
        }

        DrawLine(18, screenH - 96, SIDEBAR_W - 18, screenH - 96, C_PANEL_BORDER);
        Rectangle btnHelpRect = { 14.0f, (float)(screenH - 88), (float)(SIDEBAR_W - 28), 30.0f };
        if (GuiButton(btnHelpRect, "F1: Trợ Giúp Phím Tắt", C_PANEL_ALT, C_PRIMARY_HOV, 12.5f, true, 0.35f)) {
            showHotkeyHelp = !showHotkeyHelp;
            g_modalInputLock = showHotkeyHelp;
        }
        DrawTextEx(g_fontBold, "Ctrl + S: Lưu file", { 24.0f, (float)(screenH - 46) }, 13.5f, 1.0f, C_SUCCESS);
        DrawTextEx(g_fontBold, "Phím ESC: Hủy / Đóng", { 24.0f, (float)(screenH - 24) }, 13.5f, 1.0f, C_TEXT);

        // ====================================================================
        // 2. MAIN HEADER
        // ====================================================================
        DrawRectangle(SIDEBAR_W, 0, screenW - SIDEBAR_W, 58, C_SIDEBAR);
        DrawLine(SIDEBAR_W, 58, screenW, 58, C_PANEL_BORDER);
        DrawTextEx(g_fontBold, TAB_NAMES[currentTab], { (float)(SIDEBAR_W + 24), 16.0f }, 21.0f, 1.0f, C_TEXT);

        bool themeHovered = CheckCollisionPointRec(GetMousePosition(), themeButtonRect);
        DrawRectangleRounded(themeButtonRect, 0.35f, 8, themeHovered ? C_PANEL_ALT : C_PANEL);
        DrawRectangleRoundedLinesEx(themeButtonRect, 0.35f, 8, 1.0f, C_PANEL_BORDER);
        const char* themeButtonText = g_lightTheme ? "Tối" : "Sáng";
        Vector2 themeTextSize = MeasureTextEx(g_fontBold, themeButtonText, 13.0f, 1.0f);
        DrawTextEx(g_fontBold, themeButtonText,
                   { themeButtonRect.x + (themeButtonRect.width - themeTextSize.x) / 2.0f,
                     themeButtonRect.y + (themeButtonRect.height - themeTextSize.y) / 2.0f },
                   13.0f, 1.0f, C_TEXT);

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
        // 4. RENDER DATE PICKER OVERLAY & MODAL POPUP DIALOG & HOTKEY HELP
        // ====================================================================
        GuiDatePickerOverlay();
        RenderModalPopup();
        RenderHotkeyHelpModal(showHotkeyHelp, screenW, screenH);

        EndDrawing();
    }

    if (g_fontReg.texture.id > 0) UnloadFont(g_fontReg);
    if (g_fontBold.texture.id > 0) UnloadFont(g_fontBold);

    CloseWindow();
#ifdef __linux__
    sigaction(SIGINT, &previousSigintAction, nullptr);
#endif
}
