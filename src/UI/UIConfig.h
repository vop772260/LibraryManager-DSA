#pragma once
#ifndef UI_CONFIG_H
#define UI_CONFIG_H

#include "raylib.h"

// ============================================================================
// File: UIConfig.h - Cau hinh kich thuoc, mau sac giao dien va kieu du lieu UI
// ============================================================================

enum AppTab {
    TAB_TONG_QUAN = 0,  // Tong quan & Bao cao
    TAB_DOC_GIA,        // Quan ly Doc Gia
    TAB_DAU_SACH,       // Quan ly Dau Sach
    TAB_MUON_TRA,       // Muon & Tra Sach
    TOTAL_TABS
};

inline const char* const TAB_NAMES[TOTAL_TABS] = {
    "Tổng Quan & Báo Cáo",
    "Quản Lý Độc Giả",
    "Quản Lý Đầu Sách",
    "Mượn & Trả Sách"
};

const int SCREEN_W  = 1280;
const int SCREEN_H  = 720;
const int SIDEBAR_W = 230;

// Bang mau giao dien
inline bool g_lightTheme = false;
inline bool g_modalInputLock = false;
inline bool g_modalControlsEnabled = false;
inline bool g_nativeDialogShownThisFrame = false;
inline bool g_contextMenuControlsEnabled = false;
inline bool g_nativeDialogControlsEnabled = false;
struct ContextMenuState {
    bool open = false;
    Vector2 position = { 0, 0 };
};
inline ContextMenuState g_contextMenu;

inline Color C_BG              = { 24, 24, 37, 255 };
inline Color C_SIDEBAR         = { 17, 17, 27, 255 };
inline Color C_PANEL           = { 30, 30, 46, 255 };
inline Color C_PANEL_ALT       = { 36, 36, 54, 255 };
inline Color C_PANEL_BORDER    = { 49, 50, 68, 255 };
inline Color C_TEXT            = { 226, 234, 254, 255 };
inline Color C_MUTED           = { 176, 186, 214, 255 };
inline Color C_PRIMARY         = { 59, 130, 246, 255 };
inline Color C_PRIMARY_HOVER   = { 96, 165, 250, 255 };
inline Color C_SELECTED_BG     = { 38, 48, 72, 255 };
inline Color C_SELECTED_BORDER = { 96, 165, 250, 220 };
inline Color C_SUCCESS         = { 34, 197, 94, 255 };
inline Color C_DANGER          = { 239, 68, 68, 255 };
inline Color C_WARNING         = { 245, 158, 11, 255 };
inline Color C_INPUT_BG        = { 17, 17, 27, 255 };

inline void SetUITheme(bool light) {
    g_lightTheme = light;
    if (light) {
        C_BG              = { 243, 245, 249, 255 };
        C_SIDEBAR         = { 241, 245, 249, 255 };
        C_PANEL           = { 255, 255, 255, 255 };
        C_PANEL_ALT       = { 248, 250, 252, 255 };
        C_PANEL_BORDER    = { 226, 232, 240, 255 };
        C_TEXT            = { 15, 23, 42, 255 };
        C_MUTED           = { 71, 85, 105, 255 };
        C_PRIMARY         = { 37, 99, 235, 255 };
        C_PRIMARY_HOVER   = { 29, 78, 216, 255 };
        C_SELECTED_BG     = { 224, 238, 255, 255 };
        C_SELECTED_BORDER = { 59, 130, 246, 220 };
        C_SUCCESS         = { 22, 163, 74, 255 };
        C_DANGER          = { 220, 38, 38, 255 };
        C_WARNING         = { 245, 158, 11, 255 };
        C_INPUT_BG        = { 255, 255, 255, 255 };
    } else {
        C_BG              = { 24, 24, 37, 255 };
        C_SIDEBAR         = { 17, 17, 27, 255 };
        C_PANEL           = { 30, 30, 46, 255 };
        C_PANEL_ALT       = { 36, 36, 54, 255 };
        C_PANEL_BORDER    = { 49, 50, 68, 255 };
        C_TEXT            = { 226, 234, 254, 255 };
        C_MUTED           = { 176, 186, 214, 255 };
        C_PRIMARY         = { 59, 130, 246, 255 };
        C_PRIMARY_HOVER   = { 96, 165, 250, 255 };
        C_SELECTED_BG     = { 38, 48, 72, 255 };
        C_SELECTED_BORDER = { 96, 165, 250, 220 };
        C_SUCCESS         = { 34, 197, 94, 255 };
        C_DANGER          = { 239, 68, 68, 255 };
        C_WARNING         = { 245, 158, 11, 255 };
        C_INPUT_BG        = { 17, 17, 27, 255 };
    }
}

// Phong chu he thong
extern Font g_fontReg;
extern Font g_fontBold;

// Hop thoai thong bao & xac nhan
enum PopupType {
    POPUP_SUCCESS = 0,
    POPUP_ERROR,
    POPUP_WARNING,
    POPUP_INFO
};

struct DatePickerState {
    bool active = false;
    bool openedThisFrame = false;
    char* targetBuffer = nullptr;
    int viewMonth = 1;
    int viewYear = 2026;
    Vector2 anchorPos = { 0, 0 };
    Rectangle anchorBtnRect = { 0, 0, 0, 0 };
};
extern DatePickerState g_datePicker;
extern bool g_nativeDialogActive;
extern bool g_hotkeyModalOpenedThisFrame;
extern bool g_hotkeyWaitingMouseRelease;
extern float g_hotkeyModalCooldown;
inline bool g_nativeDialogClosedThisFrame = false;
inline bool g_mouseClickConsumedThisFrame = false;

inline bool IsMouseClickAvailable(int button = MOUSE_BUTTON_LEFT) {
    if (button == MOUSE_BUTTON_LEFT && g_mouseClickConsumedThisFrame) return false;
    return IsMouseButtonPressed(button);
}

inline void ConsumeMouseClick(int button = MOUSE_BUTTON_LEFT) {
    if (button == MOUSE_BUTTON_LEFT) {
        g_mouseClickConsumedThisFrame = true;
    }
}

inline bool IsUIInputBlocked() {
    if (g_nativeDialogControlsEnabled) return false;
    if (g_nativeDialogActive || g_nativeDialogShownThisFrame || g_nativeDialogClosedThisFrame) return true;
    if (g_contextMenu.open) return !g_contextMenuControlsEnabled;
    return !g_modalControlsEnabled && (g_modalInputLock || g_datePicker.active);
}

struct ModalInputScope {
    bool previous = g_modalControlsEnabled;
    ModalInputScope(bool enabled = true) { g_modalControlsEnabled = enabled; }
    ~ModalInputScope() { g_modalControlsEnabled = previous; }
};

struct ContextMenuInputScope {
    bool previous = g_contextMenuControlsEnabled;
    ContextMenuInputScope() { g_contextMenuControlsEnabled = true; }
    ~ContextMenuInputScope() { g_contextMenuControlsEnabled = previous; }
};

struct NativeDialogInputScope {
    bool previous = g_nativeDialogControlsEnabled;
    NativeDialogInputScope() { g_nativeDialogControlsEnabled = true; }
    ~NativeDialogInputScope() { g_nativeDialogControlsEnabled = previous; }
};

#endif // UI_CONFIG_H
