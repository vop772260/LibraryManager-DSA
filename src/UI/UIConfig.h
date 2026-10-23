#pragma once
#ifndef UI_CONFIG_H
#define UI_CONFIG_H

#include "raylib.h"
#include <functional>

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
inline bool g_contextMenuControlsEnabled = false;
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
inline Color C_PRIMARY_HOV     = { 96, 165, 250, 255 };
inline Color C_SELECTED_BG     = { 38, 48, 72, 255 };
inline Color C_SELECTED_BORDER = { 96, 165, 250, 220 };
inline Color C_SUCCESS         = { 34, 197, 94, 255 };
inline Color C_DANGER          = { 239, 68, 68, 255 };
inline Color C_WARNING         = { 245, 158, 11, 255 };
inline Color C_INPUT_BG        = { 17, 17, 27, 255 };

inline void SetUITheme(bool light) {
    g_lightTheme = light;
    if (light) {
        C_BG = { 245, 247, 251, 255 };
        C_SIDEBAR = { 255, 255, 255, 255 };
        C_PANEL = { 255, 255, 255, 255 };
        C_PANEL_ALT = { 243, 246, 250, 255 };
        C_PANEL_BORDER = { 220, 226, 235, 255 };
        C_TEXT = { 30, 41, 59, 255 };
        C_MUTED = { 100, 116, 139, 255 };
        C_PRIMARY = { 37, 99, 235, 255 };
        C_PRIMARY_HOV = { 29, 78, 216, 255 };
        C_SELECTED_BG = { 219, 234, 254, 255 };
        C_SELECTED_BORDER = { 37, 99, 235, 220 };
        C_INPUT_BG = { 255, 255, 255, 255 };
    } else {
        C_BG = { 24, 24, 37, 255 };
        C_SIDEBAR = { 17, 17, 27, 255 };
        C_PANEL = { 30, 30, 46, 255 };
        C_PANEL_ALT = { 36, 36, 54, 255 };
        C_PANEL_BORDER = { 49, 50, 68, 255 };
        C_TEXT = { 226, 234, 254, 255 };
        C_MUTED = { 176, 186, 214, 255 };
        C_PRIMARY = { 59, 130, 246, 255 };
        C_PRIMARY_HOV = { 96, 165, 250, 255 };
        C_SELECTED_BG = { 38, 48, 72, 255 };
        C_SELECTED_BORDER = { 96, 165, 250, 220 };
        C_INPUT_BG = { 17, 17, 27, 255 };
    }
}

// Phong chu he thong
extern Font g_fontReg;
extern Font g_fontBold;

// Hop thoai thong bao & xac nhan
enum PopupType {
    POPUP_NONE = 0,
    POPUP_SUCCESS,
    POPUP_ERROR,
    POPUP_WARNING,
    POPUP_INFO,
    POPUP_CONFIRM_DANGER
};

struct ModalPopup {
    bool active = false;
    PopupType type = POPUP_NONE;
    char title[128] = "";
    char message[1024] = "";
    char confirmBtnText[64] = "Đóng";
    char cancelBtnText[64] = "";
    bool isConfirm = false;
    std::function<void()> onConfirm = nullptr;
    std::function<void()> onCancel = nullptr;
};
extern ModalPopup g_popup;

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

inline bool IsUIInputBlocked() {
    if (g_contextMenu.open) return !g_contextMenuControlsEnabled;
    return !g_modalControlsEnabled && (g_modalInputLock || g_popup.active || g_datePicker.active);
}

struct ModalInputScope {
    bool previous = g_modalControlsEnabled;
    ModalInputScope() { g_modalControlsEnabled = true; }
    ~ModalInputScope() { g_modalControlsEnabled = previous; }
};

struct ContextMenuInputScope {
    bool previous = g_contextMenuControlsEnabled;
    ContextMenuInputScope() { g_contextMenuControlsEnabled = true; }
    ~ContextMenuInputScope() { g_contextMenuControlsEnabled = previous; }
};

#endif // UI_CONFIG_H
