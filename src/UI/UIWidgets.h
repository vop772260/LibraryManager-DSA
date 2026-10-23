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
#include <string>
#include <vector>
#include <algorithm>
#include <functional>

#ifdef _WIN32
extern "C" __declspec(dllimport) int __stdcall MessageBoxW(void* hWnd, const wchar_t* lpText, const wchar_t* lpCaption, unsigned int uType);
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int CodePage, unsigned long dwFlags, const char* lpMultiByteStr, int cbMultiByte, wchar_t* lpWideCharStr, int cchWideChar);

#define MB_OK 0x00000000L
#define MB_YESNO 0x00000004L
#define MB_ICONERROR 0x00000010L
#define MB_ICONWARNING 0x00000030L
#define MB_ICONINFORMATION 0x00000040L
#define MB_TOPMOST 0x00040000L
#define IDYES 6

inline std::wstring utf8ToWide(const char* str) {
    if (!str || str[0] == '\0') return L"";
    int len = MultiByteToWideChar(65001 /* CP_UTF8 */, 0, str, -1, NULL, 0);
    if (len <= 0) return L"";
    std::wstring wstr(len, 0);
    MultiByteToWideChar(65001, 0, str, -1, &wstr[0], len);
    return wstr;
}
#else
#include <sys/wait.h>

inline std::string escapeShellArg(const std::string& str) {
    std::string res = "'";
    for (char c : str) {
        if (c == '\'') res += "'\\''";
        else res += c;
    }
    res += "'";
    return res;
}

inline bool isKdeDesktop() {
    const char* desktop = std::getenv("XDG_CURRENT_DESKTOP");
    std::string name = desktop ? desktop : "";
    std::transform(name.begin(), name.end(), name.begin(), [](unsigned char c) { return (char)std::tolower(c); });
    const char* kdeSession = std::getenv("KDE_FULL_SESSION");
    return name.find("kde") != std::string::npos || name.find("plasma") != std::string::npos ||
           (kdeSession != nullptr && kdeSession[0] != '\0');
}
#endif

// Hop thoai xac nhan he dieu hanh
inline bool ShowNativeConfirmDialog(const char* title, const char* message,
                                    const char* okLabel, const char* cancelLabel) {
#ifdef _WIN32
    (void)okLabel; (void)cancelLabel;
    std::wstring wMsg = utf8ToWide(message ? message : "");
    std::wstring wTitle = utf8ToWide(title ? title : "Cảnh Báo");
    int res = MessageBoxW(NULL, wMsg.c_str(), wTitle.c_str(), MB_YESNO | MB_ICONWARNING | MB_TOPMOST);
    return (res == IDYES);
#else
    std::string escTitle = escapeShellArg(title ? title : "Cảnh Báo");
    std::string escMsg = escapeShellArg(message ? message : "");
    std::string escOk = escapeShellArg(okLabel ? okLabel : "Xác Nhận");
    std::string escCancel = escapeShellArg(cancelLabel ? cancelLabel : "Hủy Bỏ");
    std::string cmd;
    if (isKdeDesktop()) {
        std::string kdeCmd = "kdialog --title " + escTitle + " --yesno " + escMsg + " 2>/dev/null";
        std::string gtkCmd = "zenity --question --no-wrap --title=" + escTitle + " --text=" + escMsg +
                             " --ok-label=" + escOk + " --cancel-label=" + escCancel + " 2>/dev/null";
        cmd = "if command -v kdialog >/dev/null 2>&1; then " + kdeCmd + "; else " + gtkCmd + "; fi";
    } else {
        cmd = "zenity --question --no-wrap --title=" + escTitle + " --text=" + escMsg +
              " --ok-label=" + escOk + " --cancel-label=" + escCancel + " 2>/dev/null";
    }
    int ret = std::system(cmd.c_str());
    return ret != -1 && WIFEXITED(ret) && WEXITSTATUS(ret) == 0;
#endif
}

inline const char* layTieuDeMacDinh(PopupType type) {
    switch (type) {
        case POPUP_SUCCESS: return "Thành Công";
        case POPUP_ERROR:   return "Lỗi";
        case POPUP_WARNING: return "Cảnh Báo";
        case POPUP_INFO:    return "Thông Báo";
        default:            return "Thông Báo";
    }
}

// Hop thoai thong bao he dieu hanh
inline void ShowNativeMsgDialog(PopupType type, const char* title, const char* message) {
    const char* useTitle = (title && title[0] != '\0') ? title : layTieuDeMacDinh(type);
#ifdef _WIN32
    unsigned int uType = MB_OK | MB_TOPMOST;
    if (type == POPUP_ERROR) uType |= MB_ICONERROR;
    else if (type == POPUP_WARNING) uType |= MB_ICONWARNING;
    else uType |= MB_ICONINFORMATION;
    std::wstring wMsg = utf8ToWide(message ? message : "");
    std::wstring wTitle = utf8ToWide(useTitle);
    MessageBoxW(NULL, wMsg.c_str(), wTitle.c_str(), uType);
#else
    std::string escTitle = escapeShellArg(useTitle);
    std::string escMsg = escapeShellArg(message ? message : "");
    const char* zenityType = "--info";
    const char* kdeType = "--msgbox";
    if (type == POPUP_ERROR) {
        zenityType = "--error";
        kdeType = "--error";
    } else if (type == POPUP_WARNING) {
        zenityType = "--warning";
        kdeType = "--sorry";
    }

    std::string zenityCmd = std::string("zenity ") + zenityType + " --no-wrap --title=" + escTitle + " --text=" + escMsg + " 2>/dev/null";
    std::string cmd = zenityCmd;
    if (isKdeDesktop()) {
        std::string kdeCmd = std::string("kdialog ") + kdeType + " " + escMsg + " --title " + escTitle + " 2>/dev/null";
        cmd = "if command -v kdialog >/dev/null 2>&1; then " + kdeCmd + "; else " + zenityCmd + "; fi";
    }
    std::system(cmd.c_str());
#endif
}

// Ngat dong van ban theo chieu rong toi da, ghi vao out[], tra ve so dong
inline int wrapTextToLines(const char* text, Font font, float fontSize, float maxW,
                           char out[][512], int maxLines) {
    if (!text || text[0] == '\0') {
        if (maxLines > 0) out[0][0] = '\0';
        return (maxLines > 0) ? 1 : 0;
    }

    int lineCount = 0;

    const char* paraStart = text;
    bool done = false;

    while (!done && lineCount < maxLines) {
        // Tim ket thuc doan hien tai
        const char* paraEnd = paraStart;
        while (*paraEnd && *paraEnd != '\n') paraEnd++;
        done = (*paraEnd == '\0');

        // Xu ly doan nay: ngat dong theo maxW
        // curWord: con tro dau tu, curLine: buffer dong hien tai
        char curLine[512];
        curLine[0] = '\0';
        int curLineLen = 0;

        const char* p = paraStart;
        while (p < paraEnd && lineCount < maxLines) {
            // Bo qua khoang trang truoc tu
            while (p < paraEnd && (*p == ' ' || *p == '\t')) p++;
            if (p >= paraEnd) break;

            // Tim ket thuc tu
            const char* wordEnd = p;
            while (wordEnd < paraEnd && *wordEnd != ' ' && *wordEnd != '\t') wordEnd++;
            int wordLen = (int)(wordEnd - p);

            // Thu them tu vao dong hien tai
            char testLine[512];
            if (curLineLen == 0) {
                // Dong trong: lay nhanh tu
                if (wordLen < (int)sizeof(testLine) - 1) {
                    memcpy(testLine, p, wordLen);
                    testLine[wordLen] = '\0';
                } else {
                    memcpy(testLine, p, sizeof(testLine) - 1);
                    testLine[sizeof(testLine) - 1] = '\0';
                }
            } else {
                // Noi voi khoang trang
                int totalLen = curLineLen + 1 + wordLen;
                if (totalLen < (int)sizeof(testLine) - 1) {
                    memcpy(testLine, curLine, curLineLen);
                    testLine[curLineLen] = ' ';
                    memcpy(testLine + curLineLen + 1, p, wordLen);
                    testLine[totalLen] = '\0';
                } else {
                    memcpy(testLine, curLine, curLineLen);
                    testLine[curLineLen] = '\0';
                }
            }

            Vector2 sz = MeasureTextEx(font, testLine, fontSize, 1.0f);
            if (sz.x <= maxW || curLineLen == 0) {
                // Vua vao dong: cap nhat dong hien tai
                int copyLen = (int)strlen(testLine);
                if (copyLen >= (int)sizeof(curLine)) copyLen = (int)sizeof(curLine) - 1;
                memcpy(curLine, testLine, copyLen);
                curLine[copyLen] = '\0';
                curLineLen = copyLen;
                p = wordEnd;
            } else {
                // Khong vua: luu dong hien tai, bat dau dong moi
                if (lineCount < maxLines) {
                    memcpy(out[lineCount], curLine, curLineLen + 1);
                    lineCount++;
                }
                curLine[0] = '\0';
                curLineLen = 0;
                // Khong tang p, xu ly lai tu nay
            }
        }

        // Luu dong cuoi cua doan
        if (lineCount < maxLines) {
            memcpy(out[lineCount], curLine, curLineLen + 1);
            lineCount++;
        }

        paraStart = paraEnd + 1; // Qua '\n'
    }

    return (lineCount > 0) ? lineCount : 1;
}

inline void showPopup(PopupType type, const char* title, const char* message) {
#ifndef _WIN32
    ShowNativeMsgDialog(type, title, message);
#else
    g_popup.active = true;
    g_popup.type = type;
    g_popup.isConfirm = false;
    const char* useTitle = (title && title[0] != '\0') ? title : layTieuDeMacDinh(type);
    saoChepChuoi(g_popup.title, useTitle, sizeof(g_popup.title));
    saoChepChuoi(g_popup.message, message ? message : "", sizeof(g_popup.message));
    saoChepChuoi(g_popup.confirmBtnText, "Đóng", sizeof(g_popup.confirmBtnText));
    g_popup.cancelBtnText[0] = '\0';
    g_popup.onConfirm = nullptr;
    g_popup.onCancel = nullptr;
#endif
}

inline void showPopup(PopupType type, const char* message) {
    showPopup(type, layTieuDeMacDinh(type), message);
}

inline void showConfirmDanger(const char* title, const char* message,
                              std::function<void()> onConfirm,
                              const char* confirmBtnText = "Xác Nhận",
                              const char* cancelBtnText = "Hủy Bỏ",
                              std::function<void()> onCancel = nullptr) {
#ifndef _WIN32
    if (ShowNativeConfirmDialog(title, message, confirmBtnText, cancelBtnText)) {
        if (onConfirm) onConfirm();
    } else if (onCancel) {
        onCancel();
    }
#else
    g_popup.active = true;
    g_popup.type = POPUP_CONFIRM_DANGER;
    g_popup.isConfirm = true;
    const char* useTitle = (title && title[0] != '\0') ? title : "Cảnh Báo";
    saoChepChuoi(g_popup.title, useTitle, sizeof(g_popup.title));
    saoChepChuoi(g_popup.message, message ? message : "", sizeof(g_popup.message));
    saoChepChuoi(g_popup.confirmBtnText, (confirmBtnText && confirmBtnText[0] != '\0') ? confirmBtnText : "Xác Nhận", sizeof(g_popup.confirmBtnText));
    saoChepChuoi(g_popup.cancelBtnText, (cancelBtnText && cancelBtnText[0] != '\0') ? cancelBtnText : "Hủy Bỏ", sizeof(g_popup.cancelBtnText));
    g_popup.onConfirm = onConfirm;
    g_popup.onCancel = onCancel;
#endif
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

    if (g_popup.active) {
        DrawRectangleRounded(rect, roundness, 8, bg);
        DrawRectangleRoundedLinesEx(rect, roundness, 8, 1.0f, C_PANEL_BORDER);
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
        drawBg.r = (unsigned char)std::min(255, bg.r + 25);
        drawBg.g = (unsigned char)std::min(255, bg.g + 25);
        drawBg.b = (unsigned char)std::min(255, bg.b + 25);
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
inline int utf8Prev(const char* buf, int pos) {
    if (pos <= 0) return 0;
    pos--;
    while (pos > 0 && ((unsigned char)buf[pos] & 0xC0) == 0x80) {
        pos--;
    }
    return pos;
}

// Di chuyen toi 1 ky tu UTF-8
inline int utf8Next(const char* buf, int pos, int len) {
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
inline bool isWordCharUTF8(const char* buf, int pos, int charBytes) {
    if (charBytes > 1) return true; // Ky tu UTF-8 da byte (nguyen am co dau tieng Viet,...)
    unsigned char c = (unsigned char)buf[pos];
    return (isalnum(c) || c == '_');
}

// Nhay con tro lui ve dau tu phia truoc (Ctrl + Left)
inline int prevWordPos(const char* buf, int pos) {
    if (pos <= 0) return 0;
    // Buoc 1: Bo qua khoang trang hoac ky tu phan tach phia sau tu
    while (pos > 0) {
        int prev = utf8Prev(buf, pos);
        int bytes = pos - prev;
        if (isWordCharUTF8(buf, prev, bytes)) break;
        pos = prev;
    }
    // Buoc 2: Bo qua cac ky tu cua tu de ve dau tu
    while (pos > 0) {
        int prev = utf8Prev(buf, pos);
        int bytes = pos - prev;
        if (!isWordCharUTF8(buf, prev, bytes)) break;
        pos = prev;
    }
    return pos;
}

// Nhay con tro toi ve dau tu ke tiep (Ctrl + Right)
inline int nextWordPos(const char* buf, int pos, int len) {
    if (pos >= len) return len;
    // Buoc 1: Bo qua cac ky tu cua tu hien tai
    while (pos < len) {
        int next = utf8Next(buf, pos, len);
        int bytes = next - pos;
        if (!isWordCharUTF8(buf, pos, bytes)) break;
        pos = next;
    }
    // Buoc 2: Bo qua khoang trang de den dau tu tiep theo
    while (pos < len) {
        int next = utf8Next(buf, pos, len);
        int bytes = next - pos;
        unsigned char c = (unsigned char)buf[pos];
        if (bytes > 1 || !isspace(c)) break;
        pos = next;
    }
    return pos;
}

// Xac dinh vi tri con tro chuot (byte offset) dua tren toa do X
inline int GetCursorFromMouseX(Font font, const char* buffer, int len, float fontSize, float localMouseX) {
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
        curr = utf8Next(buffer, curr, len);
    }
    return bestPos;
}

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
    std::vector<int> previousInputOrder;
    std::vector<int> currentInputOrder;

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
    menu.x = std::max(4.0f, menu.x);
    menu.y = std::max(4.0f, menu.y);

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
    state.previousInputOrder.swap(state.currentInputOrder);
    state.currentInputOrder.clear();
}

// O nhap van ban (ho tro chuot click/keo boi den, double click chon tu, phim mui ten, Home, End,
// Backspace, Delete, Ctrl+A, Ctrl+C, Ctrl+X, Ctrl+V, Ctrl+Z, Ctrl+Backspace/W, Ctrl+Delete, Ctrl+U/K, Ctrl+Left/Right, Tab/Shift+Tab, UTF-8)
inline void GuiTextInput(Rectangle rect, char* buffer, int maxLen, int inputId, int& activeId, const char* placeholder) {
    GuiInputState& state = GetGuiInputState();
    state.currentInputOrder.push_back(inputId);
    Vector2 mousePos = GetMousePosition();
    int len = (int)strlen(buffer);
    float fontSize = 14.5f;
    bool overlayActive = (g_popup.active || g_datePicker.active || IsUIInputBlocked());

    if (!overlayActive) {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (CheckCollisionPointRec(mousePos, rect)) {
                activeId = inputId;
                state.activeInputId = inputId;
                float localMouseX = mousePos.x - (rect.x + 8.0f) + state.scrollOffset;
                state.cursorPos = GetCursorFromMouseX(g_fontBold, buffer, len, fontSize, localMouseX);
                state.selStart = state.cursorPos;
                state.selEnd = state.cursorPos;
                state.blinkTimer = (float)GetTime();

                // Double click de chon ca tu
                static float lastClickTime = 0.0f;
                static int   lastClickId = -1;
                float curTime = (float)GetTime();
                if (curTime - lastClickTime < 0.35f && lastClickId == inputId && len > 0) {
                    state.selStart = prevWordPos(buffer, state.cursorPos);
                    state.selEnd = nextWordPos(buffer, state.selStart, len);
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
            state.cursorPos = GetCursorFromMouseX(g_fontBold, buffer, len, fontSize, localMouseX);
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

        auto saveUndo = [&](const char* buf, int cPos) {
            saoChepChuoi(state.undoBuffer, buf, sizeof(state.undoBuffer));
            state.undoCursorPos = cPos;
            state.hasUndo = true;
        };

        auto deleteSelection = [&]() -> bool {
            if (!state.hasSelection()) return false;
            int s = 0, e = 0;
            state.getSelectionBounds(s, e);
            if (s < 0) s = 0;
            if (e > len) e = len;
            if (e > s) {
                saveUndo(buffer, state.cursorPos);
                memmove(buffer + s, buffer + e, len - e + 1);
                len -= (e - s);
                state.cursorPos = s;
            }
            state.clearSelection();
            state.blinkTimer = (float)GetTime();
            return true;
        };

        // 1. Phim dieu huong mui ten Trai / Phai, Home, End (co ho tro Shift boi den va Ctrl nhay tu)
        auto moveCursor = [&](int newPos, bool shift) {
            if (shift) {
                if (!state.hasSelection()) {
                    state.selStart = state.cursorPos;
                }
                state.selEnd = newPos;
            } else {
                state.clearSelection();
            }
            state.cursorPos = newPos;
            state.blinkTimer = (float)GetTime();
        };

        if (IsKeyPressed(KEY_LEFT) || IsKeyPressedRepeat(KEY_LEFT)) {
            int target = isCtrlDown ? prevWordPos(buffer, state.cursorPos) : utf8Prev(buffer, state.cursorPos);
            moveCursor(target, isShiftDown);
        }
        if (IsKeyPressed(KEY_RIGHT) || IsKeyPressedRepeat(KEY_RIGHT)) {
            int target = isCtrlDown ? nextWordPos(buffer, state.cursorPos, len) : utf8Next(buffer, state.cursorPos, len);
            moveCursor(target, isShiftDown);
        }
        if (IsKeyPressed(KEY_HOME)) {
            moveCursor(0, isShiftDown);
        }
        if (IsKeyPressed(KEY_END)) {
            moveCursor(len, isShiftDown);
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
                int copyLen = std::min(e - s, (int)sizeof(copyBuf) - 1);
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
                int copyLen = std::min(e - s, (int)sizeof(copyBuf) - 1);
                if (copyLen > 0) {
                    memcpy(copyBuf, buffer + s, copyLen);
                    copyBuf[copyLen] = '\0';
                    SetClipboardText(copyBuf);
                }
                deleteSelection();
            } else if (len > 0) {
                SetClipboardText(buffer);
                saveUndo(buffer, state.cursorPos);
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
                deleteSelection();
                saveUndo(buffer, state.cursorPos);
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
                state.cursorPos = std::min(state.undoCursorPos, len);
                state.clearSelection();

                saoChepChuoi(state.undoBuffer, tmp, sizeof(state.undoBuffer));
                state.undoCursorPos = tmpPos;
                state.blinkTimer = (float)GetTime();
            }
        }

        // 7. Ctrl + Backspace hoac Ctrl + W: Xoa tu phia truoc
        if (isCtrlDown && (IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE) || IsKeyPressed(KEY_W))) {
            if (!deleteSelection() && state.cursorPos > 0) {
                saveUndo(buffer, state.cursorPos);
                int p = prevWordPos(buffer, state.cursorPos);
                int bytesToRemove = state.cursorPos - p;
                memmove(buffer + p, buffer + state.cursorPos, len - state.cursorPos + 1);
                state.cursorPos = p;
                len -= bytesToRemove;
                state.blinkTimer = (float)GetTime();
            }
        }

        // 8. Ctrl + Delete: Xoa tu phia sau
        if (isCtrlDown && (IsKeyPressed(KEY_DELETE) || IsKeyPressedRepeat(KEY_DELETE))) {
            if (!deleteSelection() && state.cursorPos < len) {
                saveUndo(buffer, state.cursorPos);
                int n = nextWordPos(buffer, state.cursorPos, len);
                int bytesToRemove = n - state.cursorPos;
                memmove(buffer + state.cursorPos, buffer + n, len - n + 1);
                len -= bytesToRemove;
                state.blinkTimer = (float)GetTime();
            }
        }

        // 9. Ctrl + U: Xoa toan bo noi dung
        if (isCtrlDown && IsKeyPressed(KEY_U)) {
            if (len > 0) {
                saveUndo(buffer, state.cursorPos);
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
                saveUndo(buffer, state.cursorPos);
                buffer[state.cursorPos] = '\0';
                len = state.cursorPos;
                state.clearSelection();
                state.blinkTimer = (float)GetTime();
            }
        }

        // 11. Xoa ky tu (Backspace va Delete thong thuong)
        if (!isCtrlDown) {
            if (IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE)) {
                if (!deleteSelection() && state.cursorPos > 0) {
                    saveUndo(buffer, state.cursorPos);
                    int prevPos = utf8Prev(buffer, state.cursorPos);
                    int bytesToRemove = state.cursorPos - prevPos;
                    memmove(buffer + prevPos, buffer + state.cursorPos, len - state.cursorPos + 1);
                    state.cursorPos = prevPos;
                    len -= bytesToRemove;
                    state.blinkTimer = (float)GetTime();
                }
            }
            if (IsKeyPressed(KEY_DELETE) || IsKeyPressedRepeat(KEY_DELETE)) {
                if (!deleteSelection() && state.cursorPos < len) {
                    saveUndo(buffer, state.cursorPos);
                    int nextPos = utf8Next(buffer, state.cursorPos, len);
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
                    deleteSelection();
                    saveUndo(buffer, state.cursorPos);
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
            const std::vector<int>& order = state.previousInputOrder;
            auto groupForInput = [](int id) {
                if (id >= 40 && id <= 43) return 0;
                if (id < 150) return 1;
                if (id < 200) return 2;
                if (id < 300) return 3;
                if (id < 400) return 4;
                if (id < 500) return 5;
                if (id < 600) return 6;
                return 7;
            };
            std::vector<int> groupInputs;
            for (int id : order) {
                if (groupForInput(id) == groupForInput(inputId)) groupInputs.push_back(id);
            }
            auto current = std::find(groupInputs.begin(), groupInputs.end(), inputId);
            if (current != groupInputs.end()) {
                int index = (int)(current - groupInputs.begin());
                int step = isShiftDown ? -1 : 1;
                int nextIndex = index + step;
                activeId = (nextIndex >= 0 && nextIndex < (int)groupInputs.size()) ? groupInputs[nextIndex] : -1;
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
        s = std::min(s, len);
        e = std::min(e, len);

        float selStartX = 0.0f;
        float selEndX = 0.0f;
        char subBuf[512];
        if (s > 0) {
            int cPos = std::min(s, (int)sizeof(subBuf) - 1);
            memcpy(subBuf, buffer, cPos);
            subBuf[cPos] = '\0';
            selStartX = MeasureTextEx(g_fontBold, subBuf, fontSize, 1.0f).x;
        }
        if (e > 0) {
            int cPos = std::min(e, (int)sizeof(subBuf) - 1);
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

// Modal Popup Dialog thong bao / xac nhan tich hop truc tiep trong Raylib (0ms delay, giao dien dong bo)
inline void RenderModalPopup() {
    if (!g_popup.active) return;
    ModalInputScope modalInputScope;

    int screenW = GetScreenWidth();
    int screenH = GetScreenHeight();
    if (screenW < 800) screenW = SCREEN_W;
    if (screenH < 600) screenH = SCREEN_H;

    // Lop nen toi phu toan bo man hinh
    DrawRectangle(0, 0, screenW, screenH, Color{ 0, 0, 0, 190 });

    Font fBold = (g_fontBold.texture.id > 0) ? g_fontBold : g_fontReg;
    Font fReg  = (g_fontReg.texture.id > 0) ? g_fontReg : g_fontBold;

    Color accentCol = C_PRIMARY;
    const char* badgeText = "THÔNG BÁO";
    if (g_popup.type == POPUP_SUCCESS) {
        accentCol = C_SUCCESS;
        badgeText = "THÀNH CÔNG";
    } else if (g_popup.type == POPUP_ERROR) {
        accentCol = C_DANGER;
        badgeText = "LỖI";
    } else if (g_popup.type == POPUP_WARNING) {
        accentCol = C_WARNING;
        badgeText = "CẢNH BÁO";
    } else if (g_popup.type == POPUP_CONFIRM_DANGER) {
        accentCol = C_DANGER;
        badgeText = "XÁC NHẬN";
    }

    float dialogW = std::min(530.0f, (float)screenW - 40.0f);
    float availTextW = dialogW - 56.0f;
    float fontSize = 14.5f;
    float lineH = 23.0f;

    static char wrappedLines[32][512];
    int numLines = wrapTextToLines(g_popup.message, fReg, fontSize, availTextW, wrappedLines, 32);
    float textH = (float)numLines * lineH;
    float contentH = std::max(48.0f, textH + 16.0f);
    float headerH = 50.0f;
    float footerH = 60.0f;
    float dialogH = headerH + contentH + footerH;

    float dialogX = ((float)screenW - dialogW) / 2.0f;
    float dialogY = ((float)screenH - dialogH) / 2.0f;
    Rectangle dialogRect = { dialogX, dialogY, dialogW, dialogH };

    // Bong do sau & Khung hop thoai
    DrawRectangleRounded({ dialogRect.x - 4.0f, dialogRect.y - 2.0f, dialogRect.width + 8.0f, dialogRect.height + 8.0f }, 0.08f, 8, Color{ 0, 0, 0, 180 });
    DrawRectangleRounded(dialogRect, 0.08f, 8, C_PANEL);
    DrawRectangleRoundedLinesEx(dialogRect, 0.08f, 8, 2.0f, accentCol);

    // Header bar
    DrawRectangleRounded({ dialogRect.x + 2.0f, dialogRect.y + 2.0f, dialogRect.width - 4.0f, headerH - 2.0f }, 0.16f, 6, C_PANEL_ALT);
    DrawLine((int)dialogRect.x, (int)(dialogRect.y + headerH), (int)(dialogRect.x + dialogRect.width), (int)(dialogRect.y + headerH), C_PANEL_BORDER);

    // Badge loai thong bao
    Vector2 bSz = MeasureTextEx(fBold, badgeText, 11.5f, 1.0f);
    float bW = bSz.x + 16.0f;
    float bH = 24.0f;
    Rectangle badgeRect = { dialogRect.x + 16.0f, dialogRect.y + (headerH - bH) / 2.0f, bW, bH };
    DrawRectangleRounded(badgeRect, 0.35f, 4, Color{ 20, 22, 34, 255 });
    DrawRectangleRoundedLinesEx(badgeRect, 0.35f, 4, 1.0f, accentCol);
    DrawTextEx(fBold, badgeText, { badgeRect.x + 8.0f, badgeRect.y + 5.0f }, 11.5f, 1.0f, accentCol);

    // Tieu de
    const char* displayTitle = (g_popup.title[0] != '\0') ? g_popup.title : layTieuDeMacDinh(g_popup.type);
    DrawTextEx(fBold, displayTitle, { dialogRect.x + 24.0f + bW, dialogRect.y + 16.0f }, 16.0f, 1.0f, C_TEXT);

    // Phan cach footer
    DrawLine((int)dialogRect.x, (int)(dialogRect.y + dialogH - footerH), (int)(dialogRect.x + dialogRect.width), (int)(dialogRect.y + dialogH - footerH), C_PANEL_BORDER);

    // Noi dung thong bao
    float textStartY = dialogRect.y + headerH + 16.0f;
    for (int i = 0; i < numLines; ++i) {
        DrawTextEx(fReg, wrappedLines[i], { dialogRect.x + 28.0f, textStartY + (float)i * lineH }, fontSize, 1.0f, C_TEXT);
    }

    // Helper ve nut modal
    Vector2 mousePos = GetMousePosition();
    auto modalBtn = [&](Rectangle btnRect, const char* text, Color bg, Color fg) -> bool {
        bool hovered = CheckCollisionPointRec(mousePos, btnRect);
        Color drawBg = bg;
        if (hovered) {
            drawBg.r = (unsigned char)std::min(255, bg.r + 25);
            drawBg.g = (unsigned char)std::min(255, bg.g + 25);
            drawBg.b = (unsigned char)std::min(255, bg.b + 25);
        }
        DrawRectangleRounded(btnRect, 0.35f, 8, drawBg);
        DrawRectangleRoundedLinesEx(btnRect, 0.35f, 8, 1.0f, hovered ? accentCol : C_PANEL_BORDER);
        Vector2 sz = MeasureTextEx(fBold, text, 13.5f, 1.0f);
        Vector2 pos = { btnRect.x + (btnRect.width - sz.x) / 2.0f, btnRect.y + (btnRect.height - sz.y) / 2.0f };
        DrawTextEx(fBold, text, pos, 13.5f, 1.0f, fg);
        return hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    };

    // Nut bam & Phim tat
    if (g_popup.isConfirm) {
        float btnW = 145.0f;
        float btnH = 36.0f;
        float gap = 16.0f;
        float btnY = dialogRect.y + dialogH - footerH + (footerH - btnH) / 2.0f;
        float totalBtnW = btnW * 2.0f + gap;
        float startX = dialogRect.x + (dialogW - totalBtnW) / 2.0f;

        Rectangle cancelRect = { startX, btnY, btnW, btnH };
        Rectangle confirmRect = { startX + btnW + gap, btnY, btnW, btnH };

        char cancelLabel[96];
        snprintf(cancelLabel, sizeof(cancelLabel), "%s (ESC)", (g_popup.cancelBtnText[0] != '\0') ? g_popup.cancelBtnText : "Hủy Bỏ");
        char confirmLabel[96];
        snprintf(confirmLabel, sizeof(confirmLabel), "%s (Enter)", (g_popup.confirmBtnText[0] != '\0') ? g_popup.confirmBtnText : "Xác Nhận");

        bool doConfirm = IsEnterPressed() || modalBtn(confirmRect, confirmLabel, accentCol, WHITE);
        bool doCancel  = IsKeyPressed(KEY_ESCAPE) || modalBtn(cancelRect, cancelLabel, C_PANEL_ALT, C_TEXT);

        if (doConfirm) {
            auto cb = g_popup.onConfirm;
            g_popup.active = false;
            if (cb) cb();
        } else if (doCancel) {
            auto cb = g_popup.onCancel;
            g_popup.active = false;
            if (cb) cb();
        }
    } else {
        float btnW = 180.0f;
        float btnH = 36.0f;
        float btnY = dialogRect.y + dialogH - footerH + (footerH - btnH) / 2.0f;
        Rectangle btnRect = { dialogRect.x + (dialogW - btnW) / 2.0f, btnY, btnW, btnH };

        char closeLabel[96];
        snprintf(closeLabel, sizeof(closeLabel), "%s (ESC / Enter)", (g_popup.confirmBtnText[0] != '\0') ? g_popup.confirmBtnText : "Đóng");

        bool doClose = IsEnterPressed() || IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_SPACE) || modalBtn(btnRect, closeLabel, accentCol, WHITE);
        if (doClose) {
            auto cb = g_popup.onConfirm;
            g_popup.active = false;
            if (cb) cb();
        }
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

// Modal Huong Dan Phim Tat He Thong (Cheat Sheet)
inline void RenderHotkeyHelpModal(bool& showModal, int screenW, int screenH) {
    if (!showModal) return;
    ModalInputScope modalInputScope;

    DrawRectangle(0, 0, screenW, screenH, Color{ 0, 0, 0, 210 });
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {}

    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_F1)) {
        showModal = false;
        return;
    }

    float mw = std::min(1060.0f, (float)screenW - 40.0f);
    float mh = std::min(660.0f, (float)screenH - 24.0f);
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

    auto drawKeyRow = [&](float rx, float ry, const char* keyStr, const char* descStr, Color keyCol) {
        float badgeW = 126.0f;
        float badgeH = 20.0f;
        Rectangle bRect = { rx, ry, badgeW, badgeH };
        DrawRectangleRounded(bRect, 0.30f, 4, C_PANEL);
        DrawRectangleRoundedLinesEx(bRect, 0.30f, 4, 1.0f, C_PANEL_BORDER);

        Vector2 kSz = MeasureTextEx(fBold, keyStr, 11.5f, 1.0f);
        DrawTextEx(fBold, keyStr, { rx + (badgeW - kSz.x) / 2.0f, ry + 3.0f }, 11.5f, 1.0f, keyCol);
        DrawTextEx(fBold, descStr, { rx + badgeW + 10.0f, ry + 3.0f }, 12.5f, 1.0f, C_TEXT);
    };

    // drawCategoryBox khong dung std::vector: truyen mang C fixed-size
    struct KeyEntry { const char* key; const char* desc; };
    auto drawCategoryBox = [&](float bx, float by, float bw, float bh, const char* title, Color accentCol,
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
            drawKeyRow(bx + 10.0f, itemY, items[ki].key, items[ki].desc, accentCol);
            itemY += 24.0f;
        }
    };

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
        drawCategoryBox(x1, y1, colW, colH, "1. HỆ THỐNG & TOÀN CỤC", C_PRIMARY, c1, 5);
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
        drawCategoryBox(x2, y2, colW, colH, "2. BẢNG DỮ LIỆU & PHÂN TRANG", C_SUCCESS, c2, 9);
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
        drawCategoryBox(x1, y3, colW, colH, "3. BỘ LỌC ĐA TRƯỜNG & DROPDOWN", C_WARNING, c3, 4);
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
        drawCategoryBox(x2, y3, colW, colH, "4. SOẠN THẢO VĂN BẢN (Ô NHẬP LIỆU)", Color{ 147, 197, 253, 255 }, c4, 9);
    }

    // Footer
    DrawLine((int)mx + 20, (int)footY, (int)(mx + mw - 20), (int)footY, C_PANEL_BORDER);
    DrawTextEx(fReg, "Mẹo: Bấm ESC hoặc F1 bất kỳ lúc nào để đóng bảng trợ giúp này.",
               { mx + 24.0f, footY + 12.0f }, 13.0f, 1.0f, C_MUTED);

    if (GuiButton({ mx + mw - 140.0f, footY + 6.0f, 120.0f, 32.0f }, "Đóng (ESC)", C_PRIMARY, C_TEXT, 13.5f, true, 0.35f)) {
        showModal = false;
    }
}

#endif // UI_WIDGETS_H
