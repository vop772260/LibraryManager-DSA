#include "UI.h"
#include "UIConfig.h"
#include "UIWidgets.h"
#include "UIDatePicker.h"
#include "UIIcon.h"
#include "UITabs.h"
#include "../DauSach/DauSach.h"
#include "../DocGia/DocGia.h"
#ifdef __linux__
#include <csignal>
#endif

#include "EmbeddedFonts.h"

// Dinh nghia cac bien toan cuc phong chu va hop thoai
Font fontMacDinh = {};
Font fontInDam = {};
DatePickerState khungChonNgay;

#ifdef __linux__
static volatile sig_atomic_t yeuCauDungChuongTrinh = 0;

static void handleSigint(int) {
    yeuCauDungChuongTrinh = 1;
}
#endif

bool modalPhimTatVuaMo = false;
bool phimTatDangChoNhaChuot = false;
float thoiGianChoPhimTatModal = 0.0f;

void thucHienHanhDongXacNhan() {
    ConfirmActionType action = hopThoaiXacNhan.confirmAction;
    hopThoaiXacNhan.confirmAction = CONFIRM_ACTION_NONE;

    switch (action) {
        case CONFIRM_ACTION_XOA_DOC_GIA: {
            ConfirmContextXoaDocGia ctx = hopThoaiXacNhan.ctxXoaDocGia;
            hopThoaiXacNhan.ctxXoaDocGia = {};
            thucHienXacNhanXoaDocGia(&ctx);
            break;
        }
        case CONFIRM_ACTION_XOA_DAU_SACH: {
            ConfirmContextXoaDauSach ctx = hopThoaiXacNhan.ctxXoaDauSach;
            hopThoaiXacNhan.ctxXoaDauSach = {};
            thucHienXacNhanXoaDauSach(&ctx);
            break;
        }
        case CONFIRM_ACTION_THANH_LY_SACH: {
            ConfirmContextThanhLySach ctx = hopThoaiXacNhan.ctxThanhLySach;
            hopThoaiXacNhan.ctxThanhLySach = {};
            thucHienXacNhanThanhLy(&ctx);
            break;
        }
        case CONFIRM_ACTION_BOI_THUONG_SACH: {
            ConfirmContextBoiThuongSach ctx = hopThoaiXacNhan.ctxBoiThuongSach;
            hopThoaiXacNhan.ctxBoiThuongSach = {};
            thucHienXacNhanBoiThuong(&ctx);
            break;
        }
        case CONFIRM_ACTION_BAO_MAT_SACH: {
            ConfirmContextBaoMatSach ctx = hopThoaiXacNhan.ctxBaoMatSach;
            hopThoaiXacNhan.ctxBaoMatSach = {};
            thucHienXacNhanBaoMat(&ctx);
            break;
        }
        default:
            resetConfirmState();
            break;
    }
}

void chayChuongTrinh(TreeDocGia& rootDocGia, DanhSachDauSach& dsDauSach) {
#ifdef __linux__
    struct sigaction sigintAction = {};
    struct sigaction previousSigintAction = {};
    sigintAction.sa_handler = handleSigint;
    sigemptyset(&sigintAction.sa_mask);
    sigaction(SIGINT, &sigintAction, &previousSigintAction);
    yeuCauDungChuongTrinh = 0;
#endif

    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(SCREEN_W, SCREEN_H, "Hệ Thống Quản Lý Thư Viện");
    thietLapIconCuaSo();
    SetWindowMinSize(1024, 600);
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);

    // Bang ma Unicode tieng Viet va ky hieu giao dien can tai vao Font:
    int codepoints[1024];
    int numCodepoints = 0;
    for (int i = 32; i <= 126; ++i) codepoints[numCodepoints++] = i;        // ASCII co ban (chu cai Latin, chu so, dau cau)
    for (int i = 160; i <= 255; ++i) codepoints[numCodepoints++] = i;       // Latin-1 Supplement (0x00A0..0x00FF: dau ban quyen, ky hieu)
    for (int i = 256; i <= 383; ++i) codepoints[numCodepoints++] = i;       // Latin Extended-A (0x0100..0x017F: Ă, ă, Đ, đ, Ĩ, ĩ, Ũ, ũ...)
    for (int i = 384; i <= 591; ++i) codepoints[numCodepoints++] = i;       // Latin Extended-B (0x0180..0x024F: Ơ, ơ, Ư, ư...)
    for (int i = 0x1EA0; i <= 0x1EF9; ++i) codepoints[numCodepoints++] = i; // Latin Extended Additional (toan bo nguyen am tieng Viet co dau thanh: Ạ..ỹ)
    for (int i = 0x2000; i <= 0x206F; ++i) codepoints[numCodepoints++] = i; // General Punctuation (dau cham tron •, cac dau gach ngang...)

    fontMacDinh = LoadFontFromMemory(".ttf", g_fontRegularData, g_fontRegularSize, 28, codepoints, numCodepoints);
    fontInDam   = LoadFontFromMemory(".ttf", g_fontBoldData,    g_fontBoldSize,    32, codepoints, numCodepoints);

    if (fontMacDinh.texture.id > 0) SetTextureFilter(fontMacDinh.texture, TEXTURE_FILTER_BILINEAR);
    if (fontInDam.texture.id > 0)   SetTextureFilter(fontInDam.texture,   TEXTURE_FILTER_BILINEAR);

    AppTab currentTab = TAB_TONG_QUAN;
    AppTab previousTab = currentTab;

    StateTongQuan stateTongQuan;
    StateDocGia   stateDocGia;
    StateDauSach  stateDauSach;
    StateMuonTra  stateMuonTra;
    bool          showHotkeyHelp = false;

    Date now = layNgayHienTai();
    char strToday[20];
    dinhDangNgay(now, strToday, sizeof(strToday));
    saoChepChuoi(stateMuonTra.ngayMuon, strToday, sizeof(stateMuonTra.ngayMuon));
    saoChepChuoi(stateMuonTra.ngayTra, strToday, sizeof(stateMuonTra.ngayTra));

    while (!WindowShouldClose()
#ifdef __linux__
           && !yeuCauDungChuongTrinh
#endif
    ) {
        chuotDaXuLyTrongKhungNay = false;
        hopThoaiHienTrongKhungNay = false;
        hopThoaiDongTrongKhungNay = false;

        float frameDt = GetFrameTime();
        if (thoiGianChoPhimTatModal > 0.0f) thoiGianChoPhimTatModal -= frameDt;
        if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT)) phimTatDangChoNhaChuot = false;

        if (stateTongQuan.overdueModalCooldown > 0.0f) stateTongQuan.overdueModalCooldown -= frameDt;
        if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT)) stateTongQuan.overdueWaitingMouseRelease = false;

        if (stateDauSach.dmsModalCooldown > 0.0f) stateDauSach.dmsModalCooldown -= frameDt;
        if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT)) stateDauSach.dmsWaitingMouseRelease = false;

        khoaNhapLieuModal = showHotkeyHelp || stateTongQuan.showFullOverdueModal || stateDauSach.showDMSModal || menuNguCanh.open;
        BeginGuiInputFrame();
        int screenW = GetScreenWidth();
        int screenH = GetScreenHeight();
        Rectangle themeButtonRect = { (float)screenW - 144.0f, 12.0f, 120.0f, 34.0f };
        if (!IsUIInputBlocked() && IsMouseClickAvailable(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), themeButtonRect)) {
            ConsumeMouseClick(MOUSE_BUTTON_LEFT);
            SetUITheme(!cheDoGiaoDienSang);
            ShowToast(cheDoGiaoDienSang ? "Đã chuyển sang Giao diện Sáng" : "Đã chuyển sang Giao diện Tối", POPUP_INFO, 1.8f);
        }

        // Phim tat F1 hoac ? (Shift + /) de mo / dong Huong dan phim tat
        bool noInputActive = (stateDocGia.activeInputId == -1 && stateDauSach.activeInputId == -1 && stateMuonTra.activeInputId == -1);
        if (!hopThoaiHienTrongKhungNay && !khungChonNgay.active && !stateTongQuan.showFullOverdueModal && !stateDauSach.showDMSModal &&
            (IsKeyPressed(KEY_F1) || (noInputActive && IsKeyDown(KEY_LEFT_SHIFT) && IsKeyPressed(KEY_SLASH)))) {
            showHotkeyHelp = !showHotkeyHelp;
            modalPhimTatVuaMo = showHotkeyHelp;
            phimTatDangChoNhaChuot = false;
            thoiGianChoPhimTatModal = showHotkeyHelp ? 0.15f : 0.0f;
            khoaNhapLieuModal = showHotkeyHelp;
        }

        if (IsKeyPressed(KEY_ESCAPE)) {
            if (hopThoaiXacNhan.active) {
                hopThoaiXacNhan.active = false;
                hopThoaiDangMo = false;
                hopThoaiDongTrongKhungNay = true;
                resetConfirmState();
                ConsumeMouseClick(MOUSE_BUTTON_LEFT);
            } else if (khungChonNgay.active) {
                khungChonNgay.active = false;
                ConsumeMouseClick(MOUSE_BUTTON_LEFT);
            } else if (showHotkeyHelp) {
                showHotkeyHelp = false;
                thoiGianChoPhimTatModal = 0.0f;
                phimTatDangChoNhaChuot = false;
                ConsumeMouseClick(MOUSE_BUTTON_LEFT);
            } else if (menuNguCanh.open) {
                menuNguCanh.open = false;
                ConsumeMouseClick(MOUSE_BUTTON_LEFT);
            } else if (stateTongQuan.showFullOverdueModal) {
                stateTongQuan.showFullOverdueModal = false;
                stateTongQuan.overdueModalCooldown = 0.0f;
                stateTongQuan.overdueWaitingMouseRelease = false;
                ConsumeMouseClick(MOUSE_BUTTON_LEFT);
            } else if (stateDauSach.showDMSModal) {
                stateDauSach.showDMSModal = false;
                stateDauSach.dmsModalCooldown = 0.0f;
                stateDauSach.dmsWaitingMouseRelease = false;
                ConsumeMouseClick(MOUSE_BUTTON_LEFT);
            } else if (stateDocGia.phaiDropdownOpen || stateDocGia.trangThaiDropdownOpen || stateDocGia.sortDropdownOpen ||
                       stateDocGia.filterPhaiOpen || stateDocGia.filterTrangThaiOpen || stateDocGia.filterMuonOpen) {
                stateDocGia.phaiDropdownOpen = false;
                stateDocGia.trangThaiDropdownOpen = false;
                stateDocGia.sortDropdownOpen = false;
                stateDocGia.filterPhaiOpen = false;
                stateDocGia.filterTrangThaiOpen = false;
                stateDocGia.filterMuonOpen = false;
            } else if (stateDauSach.viewDropdownOpen || stateDauSach.filterTinhTrangOpen) {
                stateDauSach.viewDropdownOpen = false;
                stateDauSach.filterTinhTrangOpen = false;
            } else if (stateDocGia.activeInputId != -1 || stateDauSach.activeInputId != -1 || stateMuonTra.activeInputId != -1) {
                stateDocGia.activeInputId = -1;
                stateDauSach.activeInputId = -1;
                stateMuonTra.activeInputId = -1;
            } else if (stateDocGia.isAdding) {
                stateDocGia.isAdding = false;
                stateDocGia.phaiDropdownOpen = false;
                stateDocGia.trangThaiDropdownOpen = false;
            } else if (stateDocGia.editingMaThe != -1) {
                stateDocGia.editingMaThe = -1;
                stateDocGia.phaiDropdownOpen = false;
                stateDocGia.trangThaiDropdownOpen = false;
            } else if (stateDauSach.isAdding) {
                stateDauSach.isAdding = false;
            } else if (stateDauSach.editingISBN[0] != '\0') {
                stateDauSach.editingISBN[0] = '\0';
            }
        }

        BeginDrawing();
        ClearBackground(C_BG);

        // ====================================================================
        // SIDEBAR
        // ====================================================================
        DrawRectangle(0, 0, SIDEBAR_W, screenH, C_SIDEBAR);
        DrawRectangleLinesEx({ 0, 0, (float)SIDEBAR_W, (float)screenH }, 1.0f, C_PANEL_BORDER);

        // Logo va tieu de ung dung tren sidebar
        veIconUngDung({ 20.0f, 18.0f, 42.0f, 42.0f });
        DrawTextEx(fontInDam, "THƯ VIỆN", { 72.0f, 18.0f }, 22.0f, 1.0f, C_PRIMARY);
        DrawTextEx(fontMacDinh, "Hệ Thống Quản Lý", { 72.0f, 44.0f }, 13.0f, 1.0f, C_MUTED);
        DrawLine(18, 76, SIDEBAR_W - 18, 76, C_PANEL_BORDER);

        // Cap nhat vi tri thanh chi muc tab tren sidebar
        float targetIndicatorY = (float)(95 + (int)currentTab * 54) + 8.0f;
        float targetIndicatorH = 28.0f;

        if (cheDoGiamChuyenDong) {
            chuyenDongTab.indicatorY = targetIndicatorY;
            chuyenDongTab.indicatorH = targetIndicatorH;
        } else {
            float diffY = targetIndicatorY - chuyenDongTab.indicatorY;
            float speed = fabsf(diffY);
            float dynamicH = targetIndicatorH + timMin(8.0f, speed * 0.12f);
            float blend = 1.0f - expf(-22.0f * frameDt);
            chuyenDongTab.indicatorY += diffY * blend;
            chuyenDongTab.indicatorH += (dynamicH - chuyenDongTab.indicatorH) * blend;
            if (speed < 0.4f) {
                chuyenDongTab.indicatorY = targetIndicatorY;
                chuyenDongTab.indicatorH = targetIndicatorH;
            }
        }

        // Ve thanh chi muc tab tren sidebar
        DrawRectangleRounded({ 4.0f, chuyenDongTab.indicatorY, 3.5f, chuyenDongTab.indicatorH }, 0.5f, 4, C_PRIMARY);

        for (int i = 0; i < TOTAL_TABS; ++i) {
            Rectangle tabRect = { 14.0f, (float)(95 + i * 54), (float)(SIDEBAR_W - 28), 44.0f };
            bool isCurrent = (currentTab == (AppTab)i);
            Color bg = isCurrent ? C_PRIMARY : (cheDoGiaoDienSang ? Color{ 255, 255, 255, 255 } : C_PANEL);
            Color fg = isCurrent ? WHITE : (cheDoGiaoDienSang ? Color{ 51, 65, 85, 255 } : C_MUTED);

            if (GuiButton(tabRect, TAB_NAMES[i], bg, fg, 15, isCurrent, 0.35f)) {
                if (!stateTongQuan.showFullOverdueModal && !stateDauSach.showDMSModal) {
                    currentTab = (AppTab)i;
                    if (currentTab == TAB_MUON_TRA) {
                        stateMuonTra.activeInputId = 40;
                    }
                }
            }
        }

        // Phim tat chuyen tab nhanh Ctrl+1..4 va Ctrl+S de luu du lieu
        bool ctrl = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
        if (!hopThoaiHienTrongKhungNay && !khungChonNgay.active && !showHotkeyHelp && !stateTongQuan.showFullOverdueModal && !stateDauSach.showDMSModal) {
            if (ctrl && IsKeyPressed(KEY_ONE))   currentTab = TAB_TONG_QUAN;
            if (ctrl && IsKeyPressed(KEY_TWO))   currentTab = TAB_DOC_GIA;
            if (ctrl && IsKeyPressed(KEY_THREE)) currentTab = TAB_DAU_SACH;
            if (ctrl && IsKeyPressed(KEY_FOUR)) {
                currentTab = TAB_MUON_TRA;
                stateMuonTra.activeInputId = 40;
            }
            if (IsKeyPressed(KEY_F9)) {
                cheDoGiamChuyenDong = !cheDoGiamChuyenDong;
                ShowToast(cheDoGiamChuyenDong ? "Đã bật chế độ Giảm Chuyển Động (Reduced Motion)" : "Đã bật Hiệu Ứng Chuyển Động Đầy Đủ", POPUP_INFO, 2.0f);
            }
            if (ctrl && IsKeyPressed(KEY_S)) {
                bool okDS = ghiFileDauSach(dsDauSach, FILE_DATA_DAUSACH);
                bool okDG = ghiFileDocGia(rootDocGia, FILE_DATA_DOCGIA);
                if (okDS && okDG) {
                    ShowToast("Đã lưu an toàn toàn bộ dữ liệu ra tệp tin (.txt)!", POPUP_SUCCESS, 2.5f);
                } else {
                    showPopup(POPUP_ERROR, "Lỗi Ghi Tập Tin",
                              "Không thể lưu dữ liệu ra file! Vui lòng kiểm tra quyền ghi thư mục data/.");
                }
            }
        }

        DrawLine(18, screenH - 100, SIDEBAR_W - 18, screenH - 100, C_PANEL_BORDER);
        Rectangle btnHelpRect = { 14.0f, (float)(screenH - 92), (float)(SIDEBAR_W - 28), 30.0f };
        if (GuiButton(btnHelpRect, "F1: Trợ Giúp Phím Tắt", C_PANEL_ALT, C_PRIMARY_HOVER, 12.5f, true, 0.35f)) {
            showHotkeyHelp = !showHotkeyHelp;
            khoaNhapLieuModal = showHotkeyHelp;
        }

        // Huong dan phim tat o footer
        float footKeyW = 54.0f;
        float footKeyH = 19.0f;
        Color badgeBg = cheDoGiaoDienSang ? Color{ 226, 232, 240, 255 } : Color{ 30, 32, 48, 255 };
        Color badgeBorder = cheDoGiaoDienSang ? Color{ 203, 213, 225, 255 } : C_PANEL_BORDER;

        // Hang Ctrl + S
        float row1Y = (float)(screenH - 52);
        Rectangle b1 = { 16.0f, row1Y, footKeyW, footKeyH };
        DrawRectangleRounded(b1, 0.30f, 4, badgeBg);
        DrawRectangleRoundedLinesEx(b1, 0.30f, 4, 1.0f, badgeBorder);
        Vector2 k1Sz = MeasureTextEx(fontInDam, "Ctrl + S", 11.0f, 1.0f);
        DrawTextEx(fontInDam, "Ctrl + S", { b1.x + (footKeyW - k1Sz.x) / 2.0f, b1.y + 3.0f }, 11.0f, 1.0f, C_SUCCESS);
        DrawTextEx(fontMacDinh, "Lưu file", { b1.x + footKeyW + 8.0f, b1.y + 2.0f }, 12.5f, 1.0f, C_MUTED);

        // Hang ESC
        float row2Y = (float)(screenH - 28);
        Rectangle b2 = { 16.0f, row2Y, footKeyW, footKeyH };
        DrawRectangleRounded(b2, 0.30f, 4, badgeBg);
        DrawRectangleRoundedLinesEx(b2, 0.30f, 4, 1.0f, badgeBorder);
        Vector2 k2Sz = MeasureTextEx(fontInDam, "ESC", 11.0f, 1.0f);
        DrawTextEx(fontInDam, "ESC", { b2.x + (footKeyW - k2Sz.x) / 2.0f, b2.y + 3.0f }, 11.0f, 1.0f, C_PRIMARY);
        DrawTextEx(fontMacDinh, "Hủy / Đóng", { b2.x + footKeyW + 8.0f, b2.y + 2.0f }, 12.5f, 1.0f, C_MUTED);

        // ====================================================================
        // MAIN HEADER
        // ====================================================================
        DrawRectangle(SIDEBAR_W, 0, screenW - SIDEBAR_W, 58, C_SIDEBAR);
        DrawLine(SIDEBAR_W, 58, screenW, 58, C_PANEL_BORDER);
        DrawTextEx(fontInDam, TAB_NAMES[currentTab], { (float)(SIDEBAR_W + 24), 16.0f }, 21.0f, 1.0f, C_TEXT);

        bool themeHovered = !IsUIInputBlocked() && CheckCollisionPointRec(GetMousePosition(), themeButtonRect);
        DrawRectangleRounded(themeButtonRect, 0.35f, 8, themeHovered ? C_PANEL_ALT : C_PANEL);
        DrawRectangleRoundedLinesEx(themeButtonRect, 0.35f, 8, 1.0f, themeHovered ? C_PRIMARY_HOVER : C_PANEL_BORDER);

        const char* themeButtonText = cheDoGiaoDienSang ? "Chủ đề: Sáng" : "Chủ đề: Tối";
        Color dotCol = cheDoGiaoDienSang ? Color{ 234, 179, 8, 255 } : Color{ 129, 140, 248, 255 };
        float dotRadius = 3.5f;
        Vector2 themeTextSize = MeasureTextEx(fontInDam, themeButtonText, 12.5f, 1.0f);
        float contentW = dotRadius * 2.0f + 6.0f + themeTextSize.x;
        float startX = themeButtonRect.x + (themeButtonRect.width - contentW) / 2.0f;
        float midY = themeButtonRect.y + themeButtonRect.height / 2.0f;

        DrawCircleV({ startX + dotRadius, midY }, dotRadius, dotCol);
        DrawTextEx(fontInDam, themeButtonText,
                   { startX + dotRadius * 2.0f + 6.0f, themeButtonRect.y + (themeButtonRect.height - themeTextSize.y) / 2.0f },
                   12.5f, 1.0f, C_TEXT);

        // Phim tat F11 tuy chon phong to/thu nho
        if (IsKeyPressed(KEY_F11)) {
            if (IsWindowMaximized()) RestoreWindow();
            else MaximizeWindow();
        }

        // ====================================================================
        // MAIN CONTENT
        // ====================================================================
        float panelX = (float)(SIDEBAR_W + 20);
        float panelY = 75.0f;
        float panelW = (float)(screenW - SIDEBAR_W - 40);
        float panelH = (float)(screenH - panelY - 20);

        if (currentTab != previousTab) {
            stateTongQuan.dirty = true;
            stateDocGia.dirty = true;
            stateDauSach.dirty = true;
            previousTab = currentTab;
            if (!cheDoGiamChuyenDong) {
                chuyenDongTab.contentOffsetY = 6.0f;
            }
        }

        if (!cheDoGiamChuyenDong && chuyenDongTab.contentOffsetY > 0.05f) {
            chuyenDongTab.contentOffsetY += (0.0f - chuyenDongTab.contentOffsetY) * (1.0f - expf(-24.0f * frameDt));
            if (chuyenDongTab.contentOffsetY < 0.05f) chuyenDongTab.contentOffsetY = 0.0f;
        } else if (cheDoGiamChuyenDong) {
            chuyenDongTab.contentOffsetY = 0.0f;
        }

        Rectangle panelRect = { panelX, panelY + chuyenDongTab.contentOffsetY, panelW, panelH };

        switch (currentTab) {
            case TAB_TONG_QUAN:
                renderTabOverview(rootDocGia, dsDauSach, stateTongQuan, panelRect, screenW, screenH);
                break;
            case TAB_DOC_GIA:
                renderTabDocGia(rootDocGia, stateDocGia, panelRect);
                break;
            case TAB_DAU_SACH:
                renderTabDauSach(rootDocGia, dsDauSach, stateDauSach, panelRect, screenW, screenH);
                break;
            case TAB_MUON_TRA:
                renderTabMuonTra(rootDocGia, dsDauSach, stateMuonTra, panelRect);
                break;
            default:
                break;
        }

        // ====================================================================
        // RENDER DATE PICKER OVERLAY & HOTKEY HELP & NATIVE MODAL DIALOG
        // ====================================================================
        GuiDatePickerOverlay();
        veHuongDanPhimTat(showHotkeyHelp, screenW, screenH);
        GuiNativeDialogOverlay(screenW, screenH);

        EndDrawing();
    }

    if (fontMacDinh.texture.id > 0) UnloadFont(fontMacDinh);
    if (fontInDam.texture.id > 0) UnloadFont(fontInDam);

    giaiPhongIconUngDung();
    CloseWindow();
#ifdef __linux__
    sigaction(SIGINT, &previousSigintAction, nullptr);
#endif
}
