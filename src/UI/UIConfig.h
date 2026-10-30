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
inline bool cheDoGiaoDienSang = false;
inline bool khoaNhapLieuModal = false;
inline bool choPhepDieuKhienModal = false;
inline bool hopThoaiHienTrongKhungNay = false;
inline bool choPhepDieuKhienMenuNguCanh = false;
inline bool choPhepDieuKhienHopThoai = false;

struct ContextMenuState {
    bool open = false;
    Vector2 position = { 0, 0 };
};
inline ContextMenuState menuNguCanh;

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

// Mau sac huy hieu va trang thai (Dark mode)
inline Color C_SUCCESS_BG      = { 20, 83, 45, 140 };
inline Color C_SUCCESS_BORDER  = { 34, 197, 94, 90 };
inline Color C_DANGER_BG       = { 127, 29, 29, 140 };
inline Color C_DANGER_BORDER   = { 239, 68, 68, 90 };
inline Color C_WARNING_BG      = { 120, 53, 15, 140 };
inline Color C_WARNING_BORDER  = { 245, 158, 11, 90 };
inline Color C_PRIMARY_BG      = { 30, 58, 138, 140 };
inline Color C_PRIMARY_BORDER  = { 59, 130, 246, 90 };
inline Color C_MUTED_BG        = { 38, 40, 58, 140 };
inline Color C_MUTED_BORDER    = { 71, 85, 105, 90 };
inline Color C_CATEGORY        = { 192, 132, 252, 255 };
inline Color C_CATEGORY_BG     = { 88, 28, 135, 140 };
inline Color C_CATEGORY_BORDER = { 168, 85, 247, 90 };

inline void SetUITheme(bool light) {
    cheDoGiaoDienSang = light;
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
        C_WARNING         = { 180, 83, 9, 255 };
        C_INPUT_BG        = { 255, 255, 255, 255 };

        C_SUCCESS_BG      = { 220, 252, 231, 255 };
        C_SUCCESS_BORDER  = { 187, 247, 208, 255 };
        C_DANGER_BG       = { 254, 226, 226, 255 };
        C_DANGER_BORDER   = { 254, 202, 202, 255 };
        C_WARNING_BG      = { 254, 243, 199, 255 };
        C_WARNING_BORDER  = { 253, 230, 138, 255 };
        C_PRIMARY_BG      = { 239, 246, 255, 255 };
        C_PRIMARY_BORDER  = { 191, 219, 254, 255 };
        C_MUTED_BG        = { 241, 245, 249, 255 };
        C_MUTED_BORDER    = { 226, 232, 240, 255 };
        C_CATEGORY        = { 126, 34, 206, 255 };
        C_CATEGORY_BG     = { 243, 232, 255, 255 };
        C_CATEGORY_BORDER = { 233, 213, 255, 255 };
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

        C_SUCCESS_BG      = { 20, 83, 45, 140 };
        C_SUCCESS_BORDER  = { 34, 197, 94, 90 };
        C_DANGER_BG       = { 127, 29, 29, 140 };
        C_DANGER_BORDER   = { 239, 68, 68, 90 };
        C_WARNING_BG      = { 120, 53, 15, 140 };
        C_WARNING_BORDER  = { 245, 158, 11, 90 };
        C_PRIMARY_BG      = { 30, 58, 138, 140 };
        C_PRIMARY_BORDER  = { 59, 130, 246, 90 };
        C_MUTED_BG        = { 38, 40, 58, 140 };
        C_MUTED_BORDER    = { 71, 85, 105, 90 };
        C_CATEGORY        = { 192, 132, 252, 255 };
        C_CATEGORY_BG     = { 88, 28, 135, 140 };
        C_CATEGORY_BORDER = { 168, 85, 247, 90 };
    }
}

// Phong chu he thong
extern Font fontMacDinh;
extern Font fontInDam;

// Hop thoai thong bao & xac nhan
enum PopupType {
    POPUP_SUCCESS = 0,
    POPUP_ERROR,
    POPUP_WARNING,
    POPUP_INFO
};

// Che do tiet giam chuyen dong
inline bool cheDoGiamChuyenDong = false;

// Trang thai hieu ung chuyen tab va noi dung
struct TabMotionState {
    float indicatorY = 103.0f;
    float indicatorH = 28.0f;
    float contentOffsetY = 0.0f;
};
inline TabMotionState chuyenDongTab;

// Thong bao noi (Toast Notification)
struct ToastState {
    bool active = false;
    char message[192] = "";
    PopupType type = POPUP_SUCCESS;
    float timer = 0.0f;
    float maxDuration = 2.5f;
};
inline ToastState thongBaoToast;

inline void ShowToast(const char* message, PopupType type = POPUP_SUCCESS, float duration = 2.5f) {
    if (!message || message[0] == '\0') return;
    int i = 0;
    while (i < 191 && message[i] != '\0') {
        thongBaoToast.message[i] = message[i];
        i++;
    }
    thongBaoToast.message[i] = '\0';
    thongBaoToast.type = type;
    thongBaoToast.maxDuration = (duration > 0.5f) ? duration : 2.5f;
    thongBaoToast.timer = thongBaoToast.maxDuration;
    thongBaoToast.active = true;
}

struct DatePickerState {
    bool active = false;
    bool openedThisFrame = false;
    char* targetBuffer = nullptr;
    int viewMonth = 1;
    int viewYear = 2026;
    Vector2 anchorPos = { 0, 0 };
    Rectangle anchorBtnRect = { 0, 0, 0, 0 };
};
extern DatePickerState khungChonNgay;

extern bool hopThoaiDangMo;
extern bool modalPhimTatVuaMo;
extern bool phimTatDangChoNhaChuot;
extern float thoiGianChoPhimTatModal;
inline bool hopThoaiDongTrongKhungNay = false;
inline bool chuotDaXuLyTrongKhungNay = false;

inline bool IsMouseClickAvailable(int button = MOUSE_BUTTON_LEFT) {
    if (button == MOUSE_BUTTON_LEFT && chuotDaXuLyTrongKhungNay) return false;
    return IsMouseButtonPressed(button);
}

inline void ConsumeMouseClick(int button = MOUSE_BUTTON_LEFT) {
    if (button == MOUSE_BUTTON_LEFT) {
        chuotDaXuLyTrongKhungNay = true;
    }
}

inline bool IsUIInputBlocked() {
    if (choPhepDieuKhienHopThoai) return false;
    if (hopThoaiDangMo || hopThoaiHienTrongKhungNay || hopThoaiDongTrongKhungNay) return true;
    if (menuNguCanh.open) return !choPhepDieuKhienMenuNguCanh;
    return !choPhepDieuKhienModal && (khoaNhapLieuModal || khungChonNgay.active);
}

struct ModalInputScope {
    bool previous = choPhepDieuKhienModal;
    ModalInputScope(bool enabled = true) { choPhepDieuKhienModal = enabled; }
    ~ModalInputScope() { choPhepDieuKhienModal = previous; }
};

struct ContextMenuInputScope {
    bool previous = choPhepDieuKhienMenuNguCanh;
    ContextMenuInputScope() { choPhepDieuKhienMenuNguCanh = true; }
    ~ContextMenuInputScope() { choPhepDieuKhienMenuNguCanh = previous; }
};

struct NativeDialogInputScope {
    bool previous = choPhepDieuKhienHopThoai;
    NativeDialogInputScope() { choPhepDieuKhienHopThoai = true; }
    ~NativeDialogInputScope() { choPhepDieuKhienHopThoai = previous; }
};

#endif // UI_CONFIG_H
