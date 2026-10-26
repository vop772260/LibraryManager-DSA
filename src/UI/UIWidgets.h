#pragma once
#ifndef UI_WIDGETS_H
#define UI_WIDGETS_H

#include "raylib.h"
#include "UIConfig.h"
#include "../Library/StringUtil.h"

#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <cctype>

inline bool g_nativeDialogActive = false;

inline const char* layTieuDeMacDinh(PopupType type) {
    switch (type) {
        case POPUP_SUCCESS: return "Thành Công";
        case POPUP_ERROR:   return "Lỗi";
        case POPUP_WARNING: return "Cảnh Báo";
        case POPUP_INFO:    return "Thông Báo";
        default:            return "Thông Báo";
    }
}

typedef void (*NativeDialogCallback)(void* context);

// Cấu trúc quản lý Hộp thoại thông báo & Xác nhận thuần Raylib (Native In-Engine Dialogs)
struct NativeModalDialog {
    bool active = false;
    bool openedThisFrame = false;
    bool isConfirm = false;
    PopupType type = POPUP_INFO;
    char title[128] = "";
    char message[1024] = "";
    char okLabel[64] = "Đồng Ý";
    char cancelLabel[64] = "Hủy Bỏ";
    NativeDialogCallback onConfirm = nullptr;
    NativeDialogCallback onCancel = nullptr;
    char contextBuffer[128] = {0};
};

inline NativeModalDialog g_nativeDialog;

inline void showPopup(PopupType type, const char* title, const char* message) {
    g_nativeDialogShownThisFrame = true;
    g_nativeDialogActive = true;
    g_nativeDialog.active = true;
    g_nativeDialog.openedThisFrame = true;
    g_nativeDialog.isConfirm = false;
    g_nativeDialog.type = type;
    saoChepChuoi(g_nativeDialog.title, (title && title[0] != '\0') ? title : layTieuDeMacDinh(type), sizeof(g_nativeDialog.title));
    saoChepChuoi(g_nativeDialog.message, message ? message : "", sizeof(g_nativeDialog.message));
    saoChepChuoi(g_nativeDialog.okLabel, "Đồng Ý", sizeof(g_nativeDialog.okLabel));
    g_nativeDialog.onConfirm = nullptr;
    g_nativeDialog.onCancel = nullptr;
    g_nativeDialog.contextBuffer[0] = '\0';
}

inline void showPopup(PopupType type, const char* message) {
    showPopup(type, layTieuDeMacDinh(type), message);
}

template <typename T>
inline void showConfirmDanger(const char* title, const char* message,
                              void (*onConfirm)(T*),
                              const T& contextData,
                              const char* confirmBtnText = "Xác Nhận",
                              const char* cancelBtnText = "Hủy Bỏ",
                              void (*onCancel)(T*) = nullptr) {
    static_assert(sizeof(T) <= sizeof(g_nativeDialog.contextBuffer), "Kích thước context vượt quá contextBuffer");
    g_nativeDialogShownThisFrame = true;
    g_nativeDialogActive = true;
    g_nativeDialog.active = true;
    g_nativeDialog.openedThisFrame = true;
    g_nativeDialog.isConfirm = true;
    g_nativeDialog.type = POPUP_WARNING;
    saoChepChuoi(g_nativeDialog.title, title ? title : "Cảnh Báo", sizeof(g_nativeDialog.title));
    saoChepChuoi(g_nativeDialog.message, message ? message : "", sizeof(g_nativeDialog.message));
    saoChepChuoi(g_nativeDialog.okLabel, confirmBtnText ? confirmBtnText : "Xác Nhận", sizeof(g_nativeDialog.okLabel));
    saoChepChuoi(g_nativeDialog.cancelLabel, cancelBtnText ? cancelBtnText : "Hủy Bỏ", sizeof(g_nativeDialog.cancelLabel));
    memcpy(g_nativeDialog.contextBuffer, &contextData, sizeof(T));
    g_nativeDialog.onConfirm = (NativeDialogCallback)onConfirm;
    g_nativeDialog.onCancel = (NativeDialogCallback)onCancel;
}

// Kiem tra nhan phim Enter
inline bool IsEnterPressed() {
    return IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER);
}

// Nut bam
inline bool GuiButton(Rectangle rect, const char* text, Color bg, Color fg, float fontSize = 15.0f, bool bold = false, float roundness = 0.38f, bool disabled = false) {
    if (disabled) {
        if (g_lightTheme) {
            Color surface = { 235, 239, 245, 255 };
            Color label = { 148, 163, 184, 255 };
            bg = { (unsigned char)((bg.r + 3 * surface.r) / 4),
                   (unsigned char)((bg.g + 3 * surface.g) / 4),
                   (unsigned char)((bg.b + 3 * surface.b) / 4), 255 };
            fg = { (unsigned char)((fg.r + 3 * label.r) / 4),
                   (unsigned char)((fg.g + 3 * label.g) / 4),
                   (unsigned char)((fg.b + 3 * label.b) / 4), 255 };
            DrawRectangleRounded(rect, roundness, 8, bg);
            DrawRectangleRoundedLinesEx(rect, roundness, 8, 1.0f, C_PANEL_BORDER);
        } else {
            DrawRectangleRounded(rect, roundness, 8, Color{ 30, 32, 45, 180 });
            DrawRectangleRoundedLinesEx(rect, roundness, 8, 1.0f, Color{ 48, 52, 70, 150 });
            fg = { 90, 95, 115, 255 };
        }
        Font useFont = (bold && g_fontBold.texture.id > 0) ? g_fontBold : g_fontReg;
        Vector2 size = MeasureTextEx(useFont, text, fontSize, 1.0f);
        Vector2 pos = { rect.x + (rect.width - size.x) / 2.0f, rect.y + (rect.height - size.y) / 2.0f };
        DrawTextEx(useFont, text, pos, fontSize, 1.0f, fg);
        return false;
    }

    Vector2 mousePos = GetMousePosition();
    bool hovered = !IsUIInputBlocked() && CheckCollisionPointRec(mousePos, rect);
    Color drawBg = bg;
    if (hovered) {
        drawBg.r = (unsigned char)timMin(255, bg.r + 25);
        drawBg.g = (unsigned char)timMin(255, bg.g + 25);
        drawBg.b = (unsigned char)timMin(255, bg.b + 25);
    }
    DrawRectangleRounded(rect, roundness, 8, drawBg);
    DrawRectangleRoundedLinesEx(rect, roundness, 8, 1.0f, C_PANEL_BORDER);

    Font useFont = (bold && g_fontBold.texture.id > 0) ? g_fontBold : g_fontReg;
    Vector2 size = MeasureTextEx(useFont, text, fontSize, 1.0f);
    Vector2 pos = { rect.x + (rect.width - size.x) / 2.0f, rect.y + (rect.height - size.y) / 2.0f };
    DrawTextEx(useFont, text, pos, fontSize, 1.0f, fg);

    return !IsUIInputBlocked() && hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

// Di chuyen lui 1 ky tu UTF-8
inline int luiKyTuUTF8(const char* buf, int pos) {
    if (pos <= 0) return 0;
    pos--;
    while (pos > 0 && ((unsigned char)buf[pos] & 0xC0) == 0x80) {
        pos--;
    }
    return pos;
}

// Di chuyen toi 1 ky tu UTF-8
inline int toiKyTuUTF8(const char* buf, int pos, int len) {
    if (pos >= len) return len;
    unsigned char c = (unsigned char)buf[pos];
    int charSize = 1;
    if ((c & 0x80) == 0) charSize = 1;
    else if ((c & 0xE0) == 0xC0) charSize = 2;
    else if ((c & 0xF0) == 0xE0) charSize = 3;
    else if ((c & 0xF8) == 0xF0) charSize = 4;
    pos += charSize;
    if (pos > len) pos = len;
    return pos;
}

// Kiem tra ky tu hop le cua 1 tu (ho tro tieng Viet UTF-8 da byte)
inline bool laKyTuHopLeCuaTuUTF8(const char* buf, int pos, int charBytes) {
    if (charBytes > 1) return true; // Ky tu UTF-8 da byte (nguyen am co dau tieng Viet,...)
    unsigned char c = (unsigned char)buf[pos];
    return (isalnum(c) || c == '_');
}

// Nhay con tro lui ve dau tu phia truoc (Ctrl + Left)
inline int timDauTuPhiaTruoc(const char* buf, int pos) {
    if (pos <= 0) return 0;
    // Buoc 1: Bo qua khoang trang hoac ky tu phan tach phia sau tu
    while (pos > 0) {
        int prev = luiKyTuUTF8(buf, pos);
        int bytes = pos - prev;
        if (laKyTuHopLeCuaTuUTF8(buf, prev, bytes)) break;
        pos = prev;
    }
    // Buoc 2: Bo qua cac ky tu cua tu de ve dau tu
    while (pos > 0) {
        int prev = luiKyTuUTF8(buf, pos);
        int bytes = pos - prev;
        if (!laKyTuHopLeCuaTuUTF8(buf, prev, bytes)) break;
        pos = prev;
    }
    return pos;
}

// Nhay con tro toi ve dau tu ke tiep (Ctrl + Right)
inline int timDauTuKeTiep(const char* buf, int pos, int len) {
    if (pos >= len) return len;
    // Buoc 1: Bo qua cac ky tu cua tu hien tai
    while (pos < len) {
        int next = toiKyTuUTF8(buf, pos, len);
        int bytes = next - pos;
        if (!laKyTuHopLeCuaTuUTF8(buf, pos, bytes)) break;
        pos = next;
    }
    // Buoc 2: Bo qua khoang trang de den dau tu tiep theo
    while (pos < len) {
        int next = toiKyTuUTF8(buf, pos, len);
        int bytes = next - pos;
        unsigned char c = (unsigned char)buf[pos];
        if (bytes > 1 || !isspace(c)) break;
        pos = next;
    }
    return pos;
}

// Xac dinh vi tri con tro chuot (byte offset) dua tren toa do X
inline int layViTriConTroTuToaDoChuotX(Font font, const char* buffer, int len, float fontSize, float localMouseX) {
    if (localMouseX <= 0.0f || len <= 0) return 0;

    float totalW = MeasureTextEx(font, buffer, fontSize, 1.0f).x;
    if (localMouseX >= totalW) return len;

    int bestPos = 0;
    float bestDist = 1e9f;

    int curr = 0;
    while (curr <= len) {
        char tmp[512];
        if (curr < (int)sizeof(tmp)) {
            memcpy(tmp, buffer, curr);
            tmp[curr] = '\0';
            float w = MeasureTextEx(font, tmp, fontSize, 1.0f).x;
            float dist = fabsf(localMouseX - w);
            if (dist < bestDist) {
                bestDist = dist;
                bestPos = curr;
            }
        }
        if (curr >= len) break;
        curr = toiKyTuUTF8(buffer, curr, len);
    }
    return bestPos;
}

const int MAX_THU_TU_INPUT = 32;

struct DanhSachThuTuInput {
    int mangId[MAX_THU_TU_INPUT];
    int soLuong = 0;

    void xoaSach() {
        soLuong = 0;
    }

    void them(int id) {
        if (soLuong < MAX_THU_TU_INPUT) {
            mangId[soLuong++] = id;
        }
    }
};

struct GuiInputState {
    int activeInputId = -1;
    int cursorPos = 0;
    int selStart = -1;
    int selEnd = -1;
    float scrollOffset = 0.0f;
    float blinkTimer = 0.0f;

    // Buffer Undo
    char undoBuffer[512] = "";
    int  undoCursorPos = 0;
    bool hasUndo = false;
    DanhSachThuTuInput previousInputOrder;
    DanhSachThuTuInput currentInputOrder;

    bool hasSelection() const {
        return (selStart >= 0 && selEnd >= 0 && selStart != selEnd);
    }

    void clearSelection() {
        selStart = -1;
        selEnd = -1;
    }

    void getSelectionBounds(int& start, int& end) const {
        if (selStart < selEnd) {
            start = selStart;
            end = selEnd;
        } else {
            start = selEnd;
            end = selStart;
        }
    }

    void saveUndo(const char* buf, int cPos) {
        saoChepChuoi(undoBuffer, buf, sizeof(undoBuffer));
        undoCursorPos = cPos;
        hasUndo = true;
    }

    bool deleteSelection(char* buffer, int& len) {
        if (!hasSelection()) return false;
        int s = 0, e = 0;
        getSelectionBounds(s, e);
        if (s < 0) s = 0;
        if (e > len) e = len;
        if (e > s) {
            saveUndo(buffer, cursorPos);
            memmove(buffer + s, buffer + e, len - e + 1);
            len -= (e - s);
            cursorPos = s;
        }
        clearSelection();
        blinkTimer = (float)GetTime();
        return true;
    }

    void moveCursor(int newPos, bool shift) {
        if (shift) {
            if (!hasSelection()) {
                selStart = cursorPos;
            }
            selEnd = newPos;
        } else {
            clearSelection();
        }
        cursorPos = newPos;
        blinkTimer = (float)GetTime();
    }
};

inline GuiInputState& GetGuiInputState() {
    static GuiInputState s_state;
    return s_state;
}

inline bool IsDoubleClickTarget(int targetId) {
    static int lastTarget = -1;
    static double lastClickTime = 0.0;
    double now = GetTime();
    bool isDoubleClick = (targetId == lastTarget && now - lastClickTime < 0.8);
    lastTarget = targetId;
    lastClickTime = now;
    return isDoubleClick;
}

inline int RenderContextMenu(const char* const items[], int itemCount) {
    if (!g_contextMenu.open || itemCount <= 0) return -1;
    ContextMenuInputScope contextMenuInputScope;

    const float menuW = 170.0f;
    const float itemH = 30.0f;
    float screenW = (float)GetScreenWidth();
    float screenH = (float)GetScreenHeight();
    Rectangle menu = { g_contextMenu.position.x, g_contextMenu.position.y, menuW, itemH * itemCount };
    if (menu.x + menu.width > screenW) menu.x = screenW - menu.width - 4.0f;
    if (menu.y + menu.height > screenH) menu.y = screenH - menu.height - 4.0f;
    menu.x = timMax(4.0f, menu.x);
    menu.y = timMax(4.0f, menu.y);

    DrawRectangleRounded(menu, 0.08f, 6, C_PANEL);
    DrawRectangleRoundedLinesEx(menu, 0.08f, 6, 1.0f, C_PANEL_BORDER);
    Vector2 mouse = GetMousePosition();
    for (int i = 0; i < itemCount; ++i) {
        Rectangle itemRect = { menu.x + 2.0f, menu.y + i * itemH + 1.0f, menu.width - 4.0f, itemH - 1.0f };
        bool hovered = CheckCollisionPointRec(mouse, itemRect);
        if (hovered) DrawRectangleRec(itemRect, C_SELECTED_BG);
        DrawTextEx(g_fontBold, items[i], { itemRect.x + 10.0f, itemRect.y + 8.0f }, 13.0f, 1.0f, C_TEXT);
        if (hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) return i;
    }
    if ((IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) &&
        !CheckCollisionPointRec(mouse, menu)) {
        return -2;
    }
    return -1;
}

inline void BeginGuiInputFrame() {
    GuiInputState& state = GetGuiInputState();
    state.previousInputOrder = state.currentInputOrder;
    state.currentInputOrder.xoaSach();
}

// O nhap van ban (ho tro chuot click/keo boi den, double click chon tu, phim mui ten, Home, End,
// Backspace, Delete, Ctrl+A, Ctrl+C, Ctrl+X, Ctrl+V, Ctrl+Z, Ctrl+Backspace/W, Ctrl+Delete, Ctrl+U/K, Ctrl+Left/Right, Tab/Shift+Tab, UTF-8)
inline void GuiTextInput(Rectangle rect, char* buffer, int maxLen, int inputId, int& activeId, const char* placeholder, bool onlyNumbers = false) {
    GuiInputState& state = GetGuiInputState();
    state.currentInputOrder.them(inputId);
    Vector2 mousePos = GetMousePosition();
    int len = (int)strlen(buffer);
    float fontSize = 14.5f;
    bool overlayActive = (g_datePicker.active || IsUIInputBlocked());

    if (!overlayActive) {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (CheckCollisionPointRec(mousePos, rect)) {
                activeId = inputId;
                state.activeInputId = inputId;
                float localMouseX = mousePos.x - (rect.x + 8.0f) + state.scrollOffset;
                state.cursorPos = layViTriConTroTuToaDoChuotX(g_fontBold, buffer, len, fontSize, localMouseX);
                state.selStart = state.cursorPos;
                state.selEnd = state.cursorPos;
                state.blinkTimer = (float)GetTime();

                // Double click de chon ca tu
                static float lastClickTime = 0.0f;
                static int   lastClickId = -1;
                float curTime = (float)GetTime();
                if (curTime - lastClickTime < 0.35f && lastClickId == inputId && len > 0) {
                    state.selStart = timDauTuPhiaTruoc(buffer, state.cursorPos);
                    state.selEnd = timDauTuKeTiep(buffer, state.selStart, len);
                    state.cursorPos = state.selEnd;
                }
                lastClickTime = curTime;
                lastClickId = inputId;
            } else if (activeId == inputId) {
                activeId = -1;
                state.activeInputId = -1;
                state.clearSelection();
            }
        } else if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && activeId == inputId && CheckCollisionPointRec(mousePos, rect)) {
            float localMouseX = mousePos.x - (rect.x + 8.0f) + state.scrollOffset;
            state.cursorPos = layViTriConTroTuToaDoChuotX(g_fontBold, buffer, len, fontSize, localMouseX);
            state.selEnd = state.cursorPos;
            state.blinkTimer = (float)GetTime();
        } else if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) && activeId == inputId) {
            if (state.selStart == state.selEnd) {
                state.clearSelection();
            }
        }
    }

    bool isActive = (activeId == inputId && !overlayActive);

    if (isActive) {
        // Neu vua duoc focus qua Tab hoac thay doi tu code
        if (state.activeInputId != inputId) {
            state.activeInputId = inputId;
            state.cursorPos = len;
            state.clearSelection();
            state.scrollOffset = 0.0f;
            state.blinkTimer = (float)GetTime();
        }

        // Gioi han con tro an toan va dung bien byte UTF-8
        if (state.cursorPos < 0) state.cursorPos = 0;
        if (state.cursorPos > len) state.cursorPos = len;
        while (state.cursorPos > 0 && ((unsigned char)buffer[state.cursorPos] & 0xC0) == 0x80) {
            state.cursorPos--;
        }

        bool isCtrlDown = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
        bool isShiftDown = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);

        // 1. Phim dieu huong mui ten Trai / Phai, Home, End (co ho tro Shift boi den va Ctrl nhay tu)
        if (IsKeyPressed(KEY_LEFT) || IsKeyPressedRepeat(KEY_LEFT)) {
            int target = isCtrlDown ? timDauTuPhiaTruoc(buffer, state.cursorPos) : luiKyTuUTF8(buffer, state.cursorPos);
            state.moveCursor(target, isShiftDown);
        }
        if (IsKeyPressed(KEY_RIGHT) || IsKeyPressedRepeat(KEY_RIGHT)) {
            int target = isCtrlDown ? timDauTuKeTiep(buffer, state.cursorPos, len) : toiKyTuUTF8(buffer, state.cursorPos, len);
            state.moveCursor(target, isShiftDown);
        }
        if (IsKeyPressed(KEY_HOME)) {
            state.moveCursor(0, isShiftDown);
        }
        if (IsKeyPressed(KEY_END)) {
            state.moveCursor(len, isShiftDown);
        }

        // 2. Ctrl + A: Chon toan bo chuoi
        if (isCtrlDown && IsKeyPressed(KEY_A)) {
            state.selStart = 0;
            state.selEnd = len;
            state.cursorPos = len;
            state.blinkTimer = (float)GetTime();
        }

        // 3. Ctrl + C: Sao chep vao clipboard
        if (isCtrlDown && IsKeyPressed(KEY_C)) {
            if (state.hasSelection()) {
                int s = 0, e = 0;
                state.getSelectionBounds(s, e);
                char copyBuf[512];
                int copyLen = timMin(e - s, (int)sizeof(copyBuf) - 1);
                if (copyLen > 0) {
                    memcpy(copyBuf, buffer + s, copyLen);
                    copyBuf[copyLen] = '\0';
                    SetClipboardText(copyBuf);
                }
            } else if (len > 0) {
                SetClipboardText(buffer);
            }
        }

        // 4. Ctrl + X: Cat vao clipboard
        if (isCtrlDown && IsKeyPressed(KEY_X)) {
            if (state.hasSelection()) {
                int s = 0, e = 0;
                state.getSelectionBounds(s, e);
                char copyBuf[512];
                int copyLen = timMin(e - s, (int)sizeof(copyBuf) - 1);
                if (copyLen > 0) {
                    memcpy(copyBuf, buffer + s, copyLen);
                    copyBuf[copyLen] = '\0';
                    SetClipboardText(copyBuf);
                }
                state.deleteSelection(buffer, len);
            } else if (len > 0) {
                SetClipboardText(buffer);
                state.saveUndo(buffer, state.cursorPos);
                buffer[0] = '\0';
                len = 0;
                state.cursorPos = 0;
                state.clearSelection();
                state.blinkTimer = (float)GetTime();
            }
        }

        // 5. Ctrl + V: Dan tu clipboard
        if (isCtrlDown && IsKeyPressed(KEY_V)) {
            const char* clip = GetClipboardText();
            if (clip != nullptr && clip[0] != '\0') {
                state.deleteSelection(buffer, len);
                state.saveUndo(buffer, state.cursorPos);
                int clipLen = (int)strlen(clip);
                for (int i = 0; i < clipLen && len < maxLen - 1; ) {
                    unsigned char c = (unsigned char)clip[i];
                    int sz = 1;
                    if ((c & 0x80) == 0) sz = 1;
                    else if ((c & 0xE0) == 0xC0) sz = 2;
                    else if ((c & 0xF0) == 0xE0) sz = 3;
                    else if ((c & 0xF8) == 0xF0) sz = 4;
                    if (i + sz > clipLen) break;
                    if (c >= 32 && len + sz < maxLen) {
                        if (c == '|') { i += sz; continue; }
                        if (onlyNumbers && (sz > 1 || c < '0' || c > '9')) { i += sz; continue; }

                        memmove(buffer + state.cursorPos + sz, buffer + state.cursorPos, len - state.cursorPos + 1);
                        memcpy(buffer + state.cursorPos, clip + i, sz);
                        state.cursorPos += sz;
                        len += sz;
                    }
                    i += sz;
                }
                state.clearSelection();
                state.blinkTimer = (float)GetTime();
            }
        }

        // 6. Ctrl + Z: Hoan tac (Undo / Redo)
        if (isCtrlDown && IsKeyPressed(KEY_Z)) {
            if (state.hasUndo) {
                char tmp[512];
                saoChepChuoi(tmp, buffer, sizeof(tmp));
                int tmpPos = state.cursorPos;

                saoChepChuoi(buffer, state.undoBuffer, maxLen);
                len = (int)strlen(buffer);
                state.cursorPos = timMin(state.undoCursorPos, len);
                state.clearSelection();

                saoChepChuoi(state.undoBuffer, tmp, sizeof(state.undoBuffer));
                state.undoCursorPos = tmpPos;
                state.blinkTimer = (float)GetTime();
            }
        }

        // 7. Ctrl + Backspace hoac Ctrl + W: Xoa tu phia truoc
        if (isCtrlDown && (IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE) || IsKeyPressed(KEY_W))) {
            if (!state.deleteSelection(buffer, len) && state.cursorPos > 0) {
                state.saveUndo(buffer, state.cursorPos);
                int p = timDauTuPhiaTruoc(buffer, state.cursorPos);
                int bytesToRemove = state.cursorPos - p;
                memmove(buffer + p, buffer + state.cursorPos, len - state.cursorPos + 1);
                state.cursorPos = p;
                len -= bytesToRemove;
                state.blinkTimer = (float)GetTime();
            }
        }

        // 8. Ctrl + Delete: Xoa tu phia sau
        if (isCtrlDown && (IsKeyPressed(KEY_DELETE) || IsKeyPressedRepeat(KEY_DELETE))) {
            if (!state.deleteSelection(buffer, len) && state.cursorPos < len) {
                state.saveUndo(buffer, state.cursorPos);
                int n = timDauTuKeTiep(buffer, state.cursorPos, len);
                int bytesToRemove = n - state.cursorPos;
                memmove(buffer + state.cursorPos, buffer + n, len - n + 1);
                len -= bytesToRemove;
                state.blinkTimer = (float)GetTime();
            }
        }

        // 9. Ctrl + U: Xoa toan bo noi dung
        if (isCtrlDown && IsKeyPressed(KEY_U)) {
            if (len > 0) {
                state.saveUndo(buffer, state.cursorPos);
                buffer[0] = '\0';
                len = 0;
                state.cursorPos = 0;
                state.clearSelection();
                state.blinkTimer = (float)GetTime();
            }
        }

        // 10. Ctrl + K: Xoa tu con tro den cuoi dong
        if (isCtrlDown && IsKeyPressed(KEY_K)) {
            if (state.cursorPos < len) {
                state.saveUndo(buffer, state.cursorPos);
                buffer[state.cursorPos] = '\0';
                len = state.cursorPos;
                state.clearSelection();
                state.blinkTimer = (float)GetTime();
            }
        }

        // 11. Xoa ky tu (Backspace va Delete thong thuong)
        if (!isCtrlDown) {
            if (IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE)) {
                if (!state.deleteSelection(buffer, len) && state.cursorPos > 0) {
                    state.saveUndo(buffer, state.cursorPos);
                    int prevPos = luiKyTuUTF8(buffer, state.cursorPos);
                    int bytesToRemove = state.cursorPos - prevPos;
                    memmove(buffer + prevPos, buffer + state.cursorPos, len - state.cursorPos + 1);
                    state.cursorPos = prevPos;
                    len -= bytesToRemove;
                    state.blinkTimer = (float)GetTime();
                }
            }
            if (IsKeyPressed(KEY_DELETE) || IsKeyPressedRepeat(KEY_DELETE)) {
                if (!state.deleteSelection(buffer, len) && state.cursorPos < len) {
                    state.saveUndo(buffer, state.cursorPos);
                    int nextPos = toiKyTuUTF8(buffer, state.cursorPos, len);
                    int bytesToRemove = nextPos - state.cursorPos;
                    memmove(buffer + state.cursorPos, buffer + nextPos, len - nextPos + 1);
                    len -= bytesToRemove;
                    state.blinkTimer = (float)GetTime();
                }
            }
        }

        // 12. Nhap ky tu tu ban phim
        if (!isCtrlDown) {
            int key = GetCharPressed();
            while (key > 0) {
                if (key >= 32 && len < maxLen - 1) {
                    if (key == '|') {
                        key = GetCharPressed();
                        continue;
                    }
                    if (onlyNumbers && (key < '0' || key > '9')) {
                        key = GetCharPressed();
                        continue;
                    }
                    state.deleteSelection(buffer, len);
                    state.saveUndo(buffer, state.cursorPos);
                    int utf8Size = 0;
                    const char* utf8 = CodepointToUTF8(key, &utf8Size);
                    if (utf8Size > 0 && len + utf8Size < maxLen) {
                        memmove(buffer + state.cursorPos + utf8Size, buffer + state.cursorPos, len - state.cursorPos + 1);
                        memcpy(buffer + state.cursorPos, utf8, utf8Size);
                        state.cursorPos += utf8Size;
                        len += utf8Size;
                        state.blinkTimer = (float)GetTime();
                    }
                }
                key = GetCharPressed();
            }
        } else {
            // Khi giu Ctrl, doc het queue ky tu de khong bi sot
            while (GetCharPressed() > 0) {}
        }

        // 13. Phim TAB / Shift + TAB chuyen o nhap lieu
        if (IsKeyPressed(KEY_TAB)) {
            const DanhSachThuTuInput& order = state.previousInputOrder;
            int (*groupForInput)(int) = [](int id) -> int {
                if (id >= 40 && id <= 43) return 0;
                if (id < 150) return 1;
                if (id < 200) return 2;
                if (id < 300) return 3;
                if (id < 400) return 4;
                if (id < 500) return 5;
                if (id < 600) return 6;
                return 7;
            };
            int groupInputs[MAX_THU_TU_INPUT];
            int groupCount = 0;
            for (int i = 0; i < order.soLuong; ++i) {
                if (groupForInput(order.mangId[i]) == groupForInput(inputId)) {
                    groupInputs[groupCount++] = order.mangId[i];
                }
            }
            int index = -1;
            for (int i = 0; i < groupCount; ++i) {
                if (groupInputs[i] == inputId) {
                    index = i;
                    break;
                }
            }
            if (index != -1) {
                int step = isShiftDown ? -1 : 1;
                int nextIndex = index + step;
                activeId = (nextIndex >= 0 && nextIndex < groupCount) ? groupInputs[nextIndex] : -1;
            }
            state.activeInputId = -1;
            state.clearSelection();
        }
    }

    // Ve khung input
    float roundness = 0.30f;
    DrawRectangleRounded(rect, roundness, 8, C_INPUT_BG);
    DrawRectangleRoundedLinesEx(rect, roundness, 8, isActive ? 2.0f : 1.0f, isActive ? C_PRIMARY : C_PANEL_BORDER);

    float textY = rect.y + (rect.height - fontSize) / 2.0f;

    // Do be rong chuoi truoc con tro de tinh toa do ve con tro & cuon van ban
    float availW = rect.width - 20.0f;
    if (availW < 10.0f) availW = 10.0f;

    float textBeforeCursorW = 0.0f;
    if (isActive && state.cursorPos > 0) {
        char subBuf[512];
        int cPos = state.cursorPos;
        if (cPos > len) cPos = len;
        if (cPos >= (int)sizeof(subBuf)) cPos = (int)sizeof(subBuf) - 1;
        memcpy(subBuf, buffer, cPos);
        subBuf[cPos] = '\0';
        textBeforeCursorW = MeasureTextEx(g_fontBold, subBuf, fontSize, 1.0f).x;
    }

    if (isActive) {
        if (textBeforeCursorW - state.scrollOffset > availW) {
            state.scrollOffset = textBeforeCursorW - availW;
        }
        if (textBeforeCursorW - state.scrollOffset < 0.0f) {
            state.scrollOffset = textBeforeCursorW;
        }
        float totalW = MeasureTextEx(g_fontBold, buffer, fontSize, 1.0f).x;
        if (totalW <= availW) {
            state.scrollOffset = 0.0f;
        }
    } else {
        state.scrollOffset = 0.0f;
    }

    int scX = (int)rect.x + 4;
    int scY = (int)rect.y + 2;
    int scW = (int)rect.width - 8;
    int scH = (int)rect.height - 4;
    if (scW > 0 && scH > 0) {
        BeginScissorMode(scX, scY, scW, scH);
    }

    float textDrawX = rect.x + 8.0f - (isActive ? state.scrollOffset : 0.0f);

    // Ve vung chon boi den (Selection Highlight)
    if (isActive && state.hasSelection() && len > 0) {
        int s = 0, e = 0;
        state.getSelectionBounds(s, e);
        s = timMin(s, len);
        e = timMin(e, len);

        float selStartX = 0.0f;
        float selEndX = 0.0f;
        char subBuf[512];
        if (s > 0) {
            int cPos = timMin(s, (int)sizeof(subBuf) - 1);
            memcpy(subBuf, buffer, cPos);
            subBuf[cPos] = '\0';
            selStartX = MeasureTextEx(g_fontBold, subBuf, fontSize, 1.0f).x;
        }
        if (e > 0) {
            int cPos = timMin(e, (int)sizeof(subBuf) - 1);
            memcpy(subBuf, buffer, cPos);
            subBuf[cPos] = '\0';
            selEndX = MeasureTextEx(g_fontBold, subBuf, fontSize, 1.0f).x;
        }

        float hlX = textDrawX + selStartX;
        float hlW = selEndX - selStartX;
        float hlY = rect.y + 4.0f;
        float hlH = rect.height - 8.0f;
        DrawRectangleRounded({ hlX, hlY, hlW, hlH }, 0.2f, 4, Color{ 45, 105, 210, 160 });
    }

    if (len == 0 && placeholder != nullptr) {
        DrawTextEx(g_fontBold, placeholder, { rect.x + 8.0f, textY }, fontSize, 1.0f, C_MUTED);
    } else if (len > 0) {
        DrawTextEx(g_fontBold, buffer, { textDrawX, textY }, fontSize, 1.0f, C_TEXT);
    }

    if (isActive) {
        float t = (float)GetTime() - state.blinkTimer;
        if (fmod(t, 1.0f) < 0.5f) {
            float curX = textDrawX + textBeforeCursorW;
            DrawLine((int)curX + 1, (int)rect.y + 4, (int)curX + 1, (int)rect.y + (int)rect.height - 4, C_TEXT);
        }
    }

    if (scW > 0 && scH > 0) {
        EndScissorMode();
    }
}

// Cat ngan chuoi UTF-8 an toan theo do dai pixel toi da
inline void catNganChuoiUTF8(const char* src, char* dest, int maxDestLen, Font font, float fontSize, float maxPixelWidth) {
    if (src == nullptr || dest == nullptr || maxDestLen <= 0) return;
    float curW = MeasureTextEx(font, src, fontSize, 1.0f).x;
    if (curW <= maxPixelWidth) {
        saoChepChuoi(dest, src, maxDestLen);
        return;
    }

    int len = (int)strlen(src);
    int validByteLen = 0;
    for (int i = 0; i < len && i < maxDestLen - 5; ) {
        int charBytes = 1;
        unsigned char c = (unsigned char)src[i];
        if ((c & 0x80) == 0) charBytes = 1;
        else if ((c & 0xE0) == 0xC0) charBytes = 2;
        else if ((c & 0xF0) == 0xE0) charBytes = 3;
        else if ((c & 0xF8) == 0xF0) charBytes = 4;

        if (i + charBytes > len) break;

        char temp[256];
        int copyLen = i + charBytes;
        if (copyLen >= (int)sizeof(temp) - 5) break;
        memcpy(temp, src, copyLen);
        temp[copyLen] = '.';
        temp[copyLen + 1] = '.';
        temp[copyLen + 2] = '.';
        temp[copyLen + 3] = '\0';

        if (MeasureTextEx(font, temp, fontSize, 1.0f).x > maxPixelWidth) {
            break;
        }
        validByteLen = copyLen;
        i += charBytes;
    }

    if (validByteLen > 0) {
        memcpy(dest, src, validByteLen);
        dest[validByteLen] = '.';
        dest[validByteLen + 1] = '.';
        dest[validByteLen + 2] = '.';
        dest[validByteLen + 3] = '\0';
    } else {
        saoChepChuoi(dest, "...", maxDestLen);
    }
}

// Khung Panel
inline void GuiPanel(Rectangle rect, const char* title = nullptr) {
    DrawRectangleRounded(rect, 0.05f, 8, C_PANEL);
    DrawRectangleRoundedLinesEx(rect, 0.05f, 8, 1.0f, C_PANEL_BORDER);
    if (title != nullptr) {
        Font f = (g_fontBold.texture.id > 0) ? g_fontBold : g_fontReg;
        DrawTextEx(f, title, { rect.x + 18.0f, rect.y + 14.0f }, 17.0f, 1.0f, C_TEXT);
        DrawLine((int)rect.x, (int)rect.y + 44, (int)rect.x + (int)rect.width, (int)rect.y + 44, C_PANEL_BORDER);
    }
}

// Menu tha xuong (Dropdown)
inline void GuiDropdown(Rectangle rect, const char* const items[], int itemCount, int& selectedIdx, bool& isOpen, Color customTextCol = Color{ 0, 0, 0, 0 }) {
    Vector2 mousePos = GetMousePosition();
    bool inputBlocked = IsUIInputBlocked();
    bool btnHovered = !inputBlocked && CheckCollisionPointRec(mousePos, rect);

    // Xu ly phim mui ten Trai / Phai / Len / Xuong khi hover hoac khi dang mo
    if (btnHovered || isOpen) {
        if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_UP)) {
            selectedIdx = (selectedIdx - 1 + itemCount) % itemCount;
        }
        if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_DOWN)) {
            selectedIdx = (selectedIdx + 1) % itemCount;
        }
        if (isOpen && (IsEnterPressed() || IsKeyPressed(KEY_SPACE))) {
            isOpen = false;
        }
    }

    DrawRectangleRounded(rect, 0.35f, 8, C_PANEL_ALT);
    DrawRectangleRoundedLinesEx(rect, 0.35f, 8, 1.0f, isOpen ? C_PRIMARY : C_PANEL_BORDER);

    Font fBold = (g_fontBold.texture.id > 0) ? g_fontBold : g_fontReg;

    const char* curText = (selectedIdx >= 0 && selectedIdx < itemCount) ? items[selectedIdx] : "";
    Color textCol = (customTextCol.a > 0) ? customTextCol : C_TEXT;
    float textY = rect.y + (rect.height - 14.0f) / 2.0f;
    DrawTextEx(fBold, curText, { rect.x + 10.0f, textY }, 14.0f, 1.0f, textCol);

    // Ve mui ten tam giac can
    float triX = rect.x + rect.width - 13.0f;
    float triY = rect.y + rect.height / 2.0f;
    Color triCol = isOpen ? C_PRIMARY : C_MUTED;
    if (isOpen) {
        DrawTriangle({ triX - 4.0f, triY + 2.0f }, { triX + 4.0f, triY + 2.0f }, { triX, triY - 3.0f }, triCol);
    } else {
        DrawTriangle({ triX - 4.0f, triY - 2.5f }, { triX, triY + 2.5f }, { triX + 4.0f, triY - 2.5f }, triCol);
    }

    if (!inputBlocked && btnHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        isOpen = !isOpen;
    }
}

inline void GuiDropdownOverlay(Rectangle rect, const char* const items[], int itemCount, int& selectedIdx, bool& isOpen, const Color* itemColors = nullptr) {
    if (!isOpen) return;
    if (IsUIInputBlocked()) return;

    if (IsKeyPressed(KEY_ESCAPE)) {
        isOpen = false;
        return;
    }

    Vector2 mousePos = GetMousePosition();
    float itemH = 30.0f;
    float listH = itemCount * itemH;

    float listY = rect.y + rect.height + 3.0f;
    float screenH = (float)GetScreenHeight();
    if (screenH < 600.0f) screenH = (float)SCREEN_H;
    if (listY + listH > screenH - 10.0f) {
        listY = rect.y - listH - 3.0f;
    }
    Rectangle listRect = { rect.x, listY, rect.width, listH };

    // Bong do sau & Khung
    DrawRectangleRounded({ listRect.x - 3.0f, listRect.y - 1.0f, listRect.width + 6.0f, listRect.height + 6.0f }, 0.20f, 6, { 0, 0, 0, 160 });
    DrawRectangleRounded(listRect, 0.20f, 6, C_SIDEBAR);
    DrawRectangleRoundedLinesEx(listRect, 0.20f, 6, 1.5f, C_PRIMARY);

    Font fBold = (g_fontBold.texture.id > 0) ? g_fontBold : g_fontReg;

    bool clickedOutside = IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !CheckCollisionPointRec(mousePos, listRect) && !CheckCollisionPointRec(mousePos, rect);

    for (int i = 0; i < itemCount; ++i) {
        Rectangle itemRect = { listRect.x + 2.0f, listRect.y + 2.0f + i * itemH, listRect.width - 4.0f, itemH - 3.0f };
        bool itemHovered = CheckCollisionPointRec(mousePos, itemRect);
        bool isSel = (i == selectedIdx);

        if (itemHovered || isSel) {
            DrawRectangleRounded(itemRect, 0.25f, 6, isSel ? C_PRIMARY : C_PANEL_ALT);
        }
        Color itemTextCol = (itemColors != nullptr && !isSel) ? itemColors[i] : (isSel ? WHITE : C_TEXT);
        float itemTextY = itemRect.y + (itemRect.height - 14.0f) / 2.0f;
        DrawTextEx(fBold, items[i], { itemRect.x + 10.0f, itemTextY }, 14.0f, 1.0f, itemTextCol);

        if (itemHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            selectedIdx = i;
            isOpen = false;
            clickedOutside = false;
        }
    }

    if (clickedOutside) {
        isOpen = false;
    }
}

struct KeyEntry { const char* key; const char* desc; };

static void veHangPhimTat(Font fBold, float rx, float ry, const char* keyStr, const char* descStr, Color keyCol) {
    float badgeW = 126.0f;
    float badgeH = 20.0f;
    Rectangle bRect = { rx, ry, badgeW, badgeH };
    DrawRectangleRounded(bRect, 0.30f, 4, C_PANEL);
    DrawRectangleRoundedLinesEx(bRect, 0.30f, 4, 1.0f, C_PANEL_BORDER);

    Vector2 kSz = MeasureTextEx(fBold, keyStr, 11.5f, 1.0f);
    DrawTextEx(fBold, keyStr, { rx + (badgeW - kSz.x) / 2.0f, ry + 3.0f }, 11.5f, 1.0f, keyCol);
    DrawTextEx(fBold, descStr, { rx + badgeW + 10.0f, ry + 3.0f }, 12.5f, 1.0f, C_TEXT);
}

static void veKhungNhomPhimTat(Font fBold, float bx, float by, float bw, float bh, const char* title, Color accentCol,
                              const KeyEntry* items, int itemCount) {
    Rectangle cardRect = { bx, by, bw, bh };
    DrawRectangleRounded(cardRect, 0.05f, 6, C_PANEL_ALT);
    DrawRectangleRoundedLinesEx(cardRect, 0.05f, 6, 1.0f, C_PANEL_BORDER);

    // Header tieu de the
    DrawRectangleRounded({ bx, by, bw, 28.0f }, 0.15f, 6, C_PANEL_ALT);
    DrawTextEx(fBold, title, { bx + 14.0f, by + 6.0f }, 13.0f, 1.0f, accentCol);
    DrawLine((int)bx, (int)by + 28, (int)(bx + bw), (int)by + 28, C_PANEL_BORDER);

    float itemY = by + 34.0f;
    for (int ki = 0; ki < itemCount; ++ki) {
        veHangPhimTat(fBold, bx + 10.0f, itemY, items[ki].key, items[ki].desc, accentCol);
        itemY += 24.0f;
    }
}

// Modal Huong Dan Phim Tat He Thong (Cheat Sheet)
inline void veModalHuongDanPhimTat(bool& showModal, int screenW, int screenH) {
    if (!showModal) return;
    ModalInputScope modalInputScope;

    DrawRectangle(0, 0, screenW, screenH, Color{ 0, 0, 0, 210 });

    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_F1)) {
        showModal = false;
        return;
    }

    float mw = timMin(1060.0f, (float)screenW - 40.0f);
    float mh = timMin(660.0f, (float)screenH - 24.0f);
    float mx = ((float)screenW - mw) / 2.0f;
    float my = ((float)screenH - mh) / 2.0f;
    Rectangle mRect = { mx, my, mw, mh };

    // Khung modal
    DrawRectangleRounded(mRect, 0.04f, 8, C_PANEL);
    DrawRectangleRoundedLinesEx(mRect, 0.04f, 8, 2.0f, C_PRIMARY);

    // Header
    Font fBold = (g_fontBold.texture.id > 0) ? g_fontBold : g_fontReg;
    Font fReg  = (g_fontReg.texture.id > 0) ? g_fontReg : g_fontBold;

    DrawTextEx(fBold, "BẢNG TRA CỨU PHÍM TẮT & ĐIỀU HƯỚNG BÀN PHÍM", { mx + 24.0f, my + 16.0f }, 18.0f, 1.0f, C_PRIMARY);
    DrawTextEx(fReg, "Hỗ trợ thao tác toàn diện không cần chuột: điều hướng danh sách, bộ lọc, phím tắt nhập liệu...",
               { mx + 24.0f, my + 42.0f }, 13.0f, 1.0f, C_MUTED);

    DrawLine((int)mx + 20, (int)my + 68, (int)(mx + mw - 20), (int)my + 68, C_PANEL_BORDER);

    // Ve 4 nhom phim tat (2 hang x 2 cot)
    float pad = 20.0f;
    float gap = 14.0f;
    float contentY = my + 78.0f;
    float footY = my + mh - 44.0f;
    float totalCardH = footY - 10.0f - contentY;
    float colW = (mw - pad * 2.0f - gap) / 2.0f;
    float colH = (totalCardH - gap) / 2.0f;

    // Card 1: Toan cuc & Chuyen Tab
    float x1 = mx + pad;
    float y1 = contentY;
    {
        const KeyEntry c1[] = {
            { "Ctrl + 1..4",   "Chuyển nhanh giữa 4 phân hệ (Tab)" },
            { "Ctrl + S",      "Lưu toàn bộ dữ liệu ra tệp tin (.txt)" },
            { "F1",            "Mở / Đóng bảng tra cứu phím tắt này" },
            { "F11",           "Bật / Tắt chế độ toàn màn hình" },
            { "ESC",           "Hủy thao tác / Đóng cửa sổ / Bỏ chọn" }
        };
        veKhungNhomPhimTat(fBold, x1, y1, colW, colH, "1. HỆ THỐNG & TOÀN CỤC", C_PRIMARY, c1, 5);
    }

    // Card 2: Bang du lieu & Danh sach
    float x2 = x1 + colW + gap;
    float y2 = y1;
    {
        const KeyEntry c2[] = {
            { "Lên / Xuống",    "Chọn dòng phía trên / phía dưới trong bảng" },
            { "Trái / Phải",    "Chuyển trang trước / trang sau (PgUp/PgDn)" },
            { "Home  /  End",    "Chọn dòng đầu tiên / dòng cuối trang" },
            { "Enter",           "Sửa độc giả / Xem danh mục / Trả sách" },
            { "F2  /  Ctrl+E",   "Chỉnh sửa thông tin dòng đang chọn" },
            { "Del  /  Ctrl+D",  "Xóa dòng đang chọn / Báo mất sách" },
            { "Ctrl+N / Insert", "Thêm mới độc giả / đầu sách / mượn sách" },
            { "Ctrl + F",        "Nhảy nhanh con trỏ vào ô tìm kiếm / lọc" },
            { "F5  /  Ctrl+R",   "Xóa trắng bộ lọc & làm mới danh sách" }
        };
        veKhungNhomPhimTat(fBold, x2, y2, colW, colH, "2. BẢNG DỮ LIỆU & PHÂN TRANG", C_SUCCESS, c2, 9);
    }

    // Card 3: Bo loc & Dropdown
    float y3 = y1 + colH + gap;
    {
        const KeyEntry c3[] = {
            { "Trái / Phải",  "Đổi giá trị lựa chọn nhanh (hover hoặc mở)" },
            { "Lên / Xuống",  "Di chuyển lựa chọn trong menu danh sách" },
            { "Enter / Space","Xác nhận chọn giá trị và đóng dropdown" },
            { "ESC",          "Đóng danh sách lựa chọn mà không thay đổi" }
        };
        veKhungNhomPhimTat(fBold, x1, y3, colW, colH, "3. BỘ LỌC ĐA TRƯỜNG & DROPDOWN", C_WARNING, c3, 4);
    }

    // Card 4: Soan thao van ban & Nhap lieu
    {
        const KeyEntry c4[] = {
            { "Ctrl + A",        "Chọn (bôi đen) toàn bộ văn bản trong ô" },
            { "Ctrl + C/X/V",    "Sao chép / Cắt / Dán văn bản qua Clipboard" },
            { "Ctrl + Z",        "Hoàn tác (Undo) nội dung vừa nhập" },
            { "Ctrl+Trái/Phải",  "Nhảy con trỏ từng từ sang trái / phải" },
            { "Shift+Mũi tên",   "Mở rộng vùng bôi đen (kết hợp Home/End)" },
            { "Ctrl+Backspace",  "Xóa nguyên từ phía trước (hoặc Ctrl+W)" },
            { "Ctrl + Delete",   "Xóa nguyên từ phía sau con trỏ" },
            { "Ctrl + U / K",    "Xóa toàn bộ dòng / Xóa đến cuối dòng" },
            { "Tab / Shift+Tab", "Chuyển focus sang ô kế tiếp / ô trước đó" }
        };
        veKhungNhomPhimTat(fBold, x2, y3, colW, colH, "4. SOẠN THẢO VĂN BẢN (Ô NHẬP LIỆU)", Color{ 147, 197, 253, 255 }, c4, 9);
    }

    // Footer
    DrawLine((int)mx + 20, (int)footY, (int)(mx + mw - 20), (int)footY, C_PANEL_BORDER);
    DrawTextEx(fReg, "Mẹo: Bấm ESC hoặc F1 bất kỳ lúc nào để đóng bảng trợ giúp này.",
               { mx + 24.0f, footY + 12.0f }, 13.0f, 1.0f, C_MUTED);

    if (GuiButton({ mx + mw - 140.0f, footY + 6.0f, 120.0f, 32.0f }, "Đóng (ESC)", C_PRIMARY, C_TEXT, 13.5f, true, 0.35f)) {
        showModal = false;
    }
}

// Hộp thoại thông báo và xác nhận in-engine
inline void GuiNativeDialogOverlay(int screenW, int screenH) {
    if (!g_nativeDialog.active) {
        g_nativeDialogActive = false;
        return;
    }
    g_nativeDialogActive = true;
    NativeDialogInputScope dialogScope;

    bool allowInteraction = !g_nativeDialog.openedThisFrame;
    g_nativeDialog.openedThisFrame = false;

    // 1. Phủ màn đen mờ toàn màn hình
    DrawRectangle(0, 0, screenW, screenH, Color{ 0, 0, 0, 185 });

    // 2. Kích thước và vị trí hộp thoại
    int lineCount = 1;
    for (const char* p = g_nativeDialog.message; *p != '\0'; ++p) {
        if (*p == '\n') lineCount++;
    }
    float boxW = 560.0f;
    float boxH = 140.0f + (float)lineCount * 26.0f;
    if (boxH < 220.0f) boxH = 220.0f;
    if (boxH > (float)screenH - 60.0f) boxH = (float)screenH - 60.0f;
    float boxX = ((float)screenW - boxW) / 2.0f;
    float boxY = ((float)screenH - boxH) / 2.0f;
    Rectangle boxRect = { boxX, boxY, boxW, boxH };

    // Bóng đổ hộp thoại
    DrawRectangleRounded({ boxX - 4.0f, boxY - 2.0f, boxW + 8.0f, boxH + 8.0f }, 0.06f, 6, Color{ 0, 0, 0, 160 });

    // Màu sắc theo loại thông báo
    Color headerAccent = C_PRIMARY;
    if (g_nativeDialog.type == POPUP_SUCCESS) headerAccent = C_SUCCESS;
    else if (g_nativeDialog.type == POPUP_ERROR) headerAccent = C_DANGER;
    else if (g_nativeDialog.type == POPUP_WARNING) headerAccent = Color{ 245, 158, 11, 255 };

    // Nền hộp thoại & đường viền
    DrawRectangleRounded(boxRect, 0.06f, 6, C_PANEL);
    DrawRectangleRoundedLinesEx(boxRect, 0.06f, 6, 1.5f, headerAccent);

    // Header bar
    Rectangle headerRect = { boxX, boxY, boxW, 44.0f };
    DrawRectangleRounded(headerRect, 0.06f, 6, C_SIDEBAR);
    DrawLine((int)boxX, (int)boxY + 44, (int)boxX + (int)boxW, (int)boxY + 44, C_PANEL_BORDER);

    // Tiêu đề & thanh điểm nhấn màu
    DrawRectangleRounded({ boxX + 18.0f, boxY + 14.0f, 6.0f, 16.0f }, 0.5f, 4, headerAccent);
    DrawTextEx(g_fontBold, g_nativeDialog.title, { boxX + 32.0f, boxY + 12.0f }, 16.5f, 1.0f, C_TEXT);

    // Nội dung thông báo (tách từng dòng theo '\n')
    float msgY = boxY + 62.0f;
    const char* pMsg = g_nativeDialog.message;
    char lineBuf[256];
    int lineIdx = 0;
    while (*pMsg != '\0') {
        if (*pMsg == '\n' || lineIdx >= (int)sizeof(lineBuf) - 1) {
            lineBuf[lineIdx] = '\0';
            DrawTextEx(g_fontBold, lineBuf, { boxX + 24.0f, msgY }, 14.0f, 1.0f, C_TEXT);
            msgY += 22.0f;
            lineIdx = 0;
            if (*pMsg == '\n') pMsg++;
        } else {
            lineBuf[lineIdx++] = *pMsg++;
        }
    }
    if (lineIdx > 0) {
        lineBuf[lineIdx] = '\0';
        DrawTextEx(g_fontBold, lineBuf, { boxX + 24.0f, msgY }, 14.0f, 1.0f, C_TEXT);
    }

    // Các nút thao tác ở đáy hộp thoại
    float btnH = 36.0f;
    float btnY = boxY + boxH - btnH - 18.0f;

    if (g_nativeDialog.isConfirm) {
        float btnW = 130.0f;
        Rectangle cancelRect = { boxX + boxW - 2 * btnW - 32.0f, btnY, btnW, btnH };
        Rectangle confirmRect = { boxX + boxW - btnW - 20.0f, btnY, btnW, btnH };

        bool clickedCancel = GuiButton(cancelRect, g_nativeDialog.cancelLabel, C_PANEL_ALT, C_TEXT, 14.0f, true, 0.35f);
        bool clickedConfirm = GuiButton(confirmRect, g_nativeDialog.okLabel, headerAccent, C_TEXT, 14.0f, true, 0.35f);

        if (allowInteraction) {
            if (clickedCancel || IsKeyPressed(KEY_ESCAPE)) {
                NativeDialogCallback onCancelCb = g_nativeDialog.onCancel;
                g_nativeDialog.onConfirm = nullptr;
                g_nativeDialog.onCancel = nullptr;
                g_nativeDialog.active = false;
                g_nativeDialogActive = false;
                if (onCancelCb) onCancelCb(g_nativeDialog.contextBuffer);
            } else if (clickedConfirm || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
                NativeDialogCallback onConfirmCb = g_nativeDialog.onConfirm;
                g_nativeDialog.onConfirm = nullptr;
                g_nativeDialog.onCancel = nullptr;
                g_nativeDialog.active = false;
                g_nativeDialogActive = false;
                if (onConfirmCb) onConfirmCb(g_nativeDialog.contextBuffer);
            }
        }
    } else {
        float btnW = 120.0f;
        Rectangle okRect = { boxX + (boxW - btnW) / 2.0f, btnY, btnW, btnH };
        bool clickedOk = GuiButton(okRect, g_nativeDialog.okLabel, headerAccent, C_TEXT, 14.0f, true, 0.35f);

        if (allowInteraction) {
            if (clickedOk || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER) || IsKeyPressed(KEY_ESCAPE)) {
                g_nativeDialog.active = false;
                g_nativeDialogActive = false;
            }
        }
    }
}

#endif // UI_WIDGETS_H
