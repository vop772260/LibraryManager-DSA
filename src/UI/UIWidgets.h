#pragma once
#ifndef UI_WIDGETS_H
#define UI_WIDGETS_H

#include "raylib.h"
#include "UIConfig.h"
#include "../Library/Structs.h"
#include "../Library/StringUtil.h"

#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <cctype>

struct StateDocGia;
struct StateDauSach;
struct StateMuonTra;

inline bool hopThoaiDangMo = false;

inline const char* layTieuDeMacDinh(PopupType type) {
    switch (type) {
        case POPUP_SUCCESS: return "Thao Tác Thành Công";
        case POPUP_ERROR:   return "Lỗi Hệ Thống";
        case POPUP_WARNING: return "Cảnh Báo";
        case POPUP_INFO:    return "Thông Báo Hệ Thống";
        default:            return "Thông Báo Hệ Thống";
    }
}

enum ConfirmActionType {
    CONFIRM_ACTION_NONE = 0,
    CONFIRM_ACTION_XOA_DOC_GIA,
    CONFIRM_ACTION_XOA_DAU_SACH,
    CONFIRM_ACTION_THANH_LY_SACH,
    CONFIRM_ACTION_BOI_THUONG_SACH,
    CONFIRM_ACTION_BAO_MAT_SACH
};

struct ConfirmContextXoaDocGia {
    TreeDocGia* gocCayDocGia = nullptr;
    StateDocGia* trangThaiDocGia = nullptr;
    int maThe = 0;
};

struct ConfirmContextXoaDauSach {
    DanhSachDauSach* danhSachDauSach = nullptr;
    StateDauSach* trangThaiDauSach = nullptr;
    char isbn[MAX_ISBN] = {0};
};

struct ConfirmContextThanhLySach {
    DanhSachDauSach* danhSachDauSach = nullptr;
    StateDauSach* trangThaiDauSach = nullptr;
    char maSach[MAX_MASACH] = {0};
};

struct ConfirmContextBoiThuongSach {
    TreeDocGia* gocCayDocGia = nullptr;
    StateMuonTra* trangThaiMuonTra = nullptr;
    int maThe = 0;
    char maSach[MAX_MASACH] = {0};
};

struct ConfirmContextBaoMatSach {
    TreeDocGia* gocCayDocGia = nullptr;
    DanhSachDauSach* danhSachDauSach = nullptr;
    StateMuonTra* trangThaiMuonTra = nullptr;
    int maThe = 0;
    char maSach[MAX_MASACH] = {0};
    Date ngayMat = {};
};

void thucHienHanhDongXacNhan();

// Cau truc quan ly hop thoai thong bao va xac nhan
struct NativeModalDialog {
    bool active = false;
    bool openedThisFrame = false;
    bool waitingMouseRelease = false;
    bool isConfirm = false;
    PopupType type = POPUP_INFO;
    char title[128] = "";
    char message[1024] = "";
    char okLabel[64] = "Đồng Ý";
    char cancelLabel[64] = "Hủy Bỏ";
    float animProgress = 1.0f;

    ConfirmActionType confirmAction = CONFIRM_ACTION_NONE;
    ConfirmContextXoaDocGia ctxXoaDocGia = {};
    ConfirmContextXoaDauSach ctxXoaDauSach = {};
    ConfirmContextThanhLySach ctxThanhLySach = {};
    ConfirmContextBoiThuongSach ctxBoiThuongSach = {};
    ConfirmContextBaoMatSach ctxBaoMatSach = {};
};

inline NativeModalDialog hopThoaiXacNhan;

inline void resetConfirmState() {
    hopThoaiXacNhan.confirmAction = CONFIRM_ACTION_NONE;
    hopThoaiXacNhan.ctxXoaDocGia = {};
    hopThoaiXacNhan.ctxXoaDauSach = {};
    hopThoaiXacNhan.ctxThanhLySach = {};
    hopThoaiXacNhan.ctxBoiThuongSach = {};
    hopThoaiXacNhan.ctxBaoMatSach = {};
}

inline void showPopup(PopupType type, const char* title, const char* message) {
    hopThoaiHienTrongKhungNay = true;
    hopThoaiDangMo = true;
    hopThoaiXacNhan.active = true;
    hopThoaiXacNhan.openedThisFrame = true;
    hopThoaiXacNhan.waitingMouseRelease = true;
    hopThoaiXacNhan.animProgress = 0.0f;
    hopThoaiXacNhan.isConfirm = false;
    hopThoaiXacNhan.type = type;
    resetConfirmState();
    ConsumeMouseClick();
    const char* finalTitle = (title && title[0] != '\0') ? title : layTieuDeMacDinh(type);
    if (strcmp(finalTitle, "Lỗi") == 0 || strcmp(finalTitle, "Thành Công") == 0 ||
        strcmp(finalTitle, "Cảnh Báo") == 0 || strcmp(finalTitle, "Thông Báo") == 0) {
        finalTitle = layTieuDeMacDinh(type);
    }
    saoChepChuoi(hopThoaiXacNhan.title, finalTitle, sizeof(hopThoaiXacNhan.title));
    saoChepChuoi(hopThoaiXacNhan.message, message ? message : "", sizeof(hopThoaiXacNhan.message));
    saoChepChuoi(hopThoaiXacNhan.okLabel, "Đồng Ý", sizeof(hopThoaiXacNhan.okLabel));
}

inline void showPopup(PopupType type, const char* message) {
    showPopup(type, layTieuDeMacDinh(type), message);
}

inline void batDauConfirmDialog(const char* title, const char* message, const char* confirmBtnText, const char* cancelBtnText) {
    hopThoaiHienTrongKhungNay = true;
    hopThoaiDangMo = true;
    hopThoaiXacNhan.active = true;
    hopThoaiXacNhan.openedThisFrame = true;
    hopThoaiXacNhan.waitingMouseRelease = true;
    hopThoaiXacNhan.animProgress = 0.0f;
    hopThoaiXacNhan.isConfirm = true;
    hopThoaiXacNhan.type = POPUP_WARNING;
    ConsumeMouseClick();
    saoChepChuoi(hopThoaiXacNhan.title, title ? title : "Cảnh Báo", sizeof(hopThoaiXacNhan.title));
    saoChepChuoi(hopThoaiXacNhan.message, message ? message : "", sizeof(hopThoaiXacNhan.message));
    saoChepChuoi(hopThoaiXacNhan.okLabel, confirmBtnText ? confirmBtnText : "Xác Nhận", sizeof(hopThoaiXacNhan.okLabel));
    saoChepChuoi(hopThoaiXacNhan.cancelLabel, cancelBtnText ? cancelBtnText : "Hủy Bỏ", sizeof(hopThoaiXacNhan.cancelLabel));
}

inline void showConfirmXoaDocGia(TreeDocGia* gocCayDocGia, StateDocGia* trangThaiDocGia, int maThe, const char* title, const char* message, const char* confirmBtnText = "Xác Nhận", const char* cancelBtnText = "Hủy Bỏ") {
    batDauConfirmDialog(title, message, confirmBtnText, cancelBtnText);
    resetConfirmState();
    hopThoaiXacNhan.confirmAction = CONFIRM_ACTION_XOA_DOC_GIA;
    hopThoaiXacNhan.ctxXoaDocGia.gocCayDocGia = gocCayDocGia;
    hopThoaiXacNhan.ctxXoaDocGia.trangThaiDocGia = trangThaiDocGia;
    hopThoaiXacNhan.ctxXoaDocGia.maThe = maThe;
}

inline void showConfirmXoaDauSach(DanhSachDauSach* danhSachDauSach, StateDauSach* trangThaiDauSach, const char* isbn, const char* title, const char* message, const char* confirmBtnText = "Xác Nhận", const char* cancelBtnText = "Hủy Bỏ") {
    batDauConfirmDialog(title, message, confirmBtnText, cancelBtnText);
    resetConfirmState();
    hopThoaiXacNhan.confirmAction = CONFIRM_ACTION_XOA_DAU_SACH;
    hopThoaiXacNhan.ctxXoaDauSach.danhSachDauSach = danhSachDauSach;
    hopThoaiXacNhan.ctxXoaDauSach.trangThaiDauSach = trangThaiDauSach;
    saoChepChuoi(hopThoaiXacNhan.ctxXoaDauSach.isbn, isbn ? isbn : "", MAX_ISBN);
}

inline void showConfirmThanhLySach(DanhSachDauSach* danhSachDauSach, StateDauSach* trangThaiDauSach, const char* maSach, const char* title, const char* message, const char* confirmBtnText = "Xác Nhận", const char* cancelBtnText = "Hủy Bỏ") {
    batDauConfirmDialog(title, message, confirmBtnText, cancelBtnText);
    resetConfirmState();
    hopThoaiXacNhan.confirmAction = CONFIRM_ACTION_THANH_LY_SACH;
    hopThoaiXacNhan.ctxThanhLySach.danhSachDauSach = danhSachDauSach;
    hopThoaiXacNhan.ctxThanhLySach.trangThaiDauSach = trangThaiDauSach;
    saoChepChuoi(hopThoaiXacNhan.ctxThanhLySach.maSach, maSach ? maSach : "", MAX_MASACH);
}

inline void showConfirmBoiThuongSach(TreeDocGia* gocCayDocGia, StateMuonTra* trangThaiMuonTra, int maThe, const char* maSach, const char* title, const char* message, const char* confirmBtnText = "Xác Nhận", const char* cancelBtnText = "Hủy Bỏ") {
    batDauConfirmDialog(title, message, confirmBtnText, cancelBtnText);
    resetConfirmState();
    hopThoaiXacNhan.confirmAction = CONFIRM_ACTION_BOI_THUONG_SACH;
    hopThoaiXacNhan.ctxBoiThuongSach.gocCayDocGia = gocCayDocGia;
    hopThoaiXacNhan.ctxBoiThuongSach.trangThaiMuonTra = trangThaiMuonTra;
    hopThoaiXacNhan.ctxBoiThuongSach.maThe = maThe;
    saoChepChuoi(hopThoaiXacNhan.ctxBoiThuongSach.maSach, maSach ? maSach : "", MAX_MASACH);
}

inline void showConfirmBaoMatSach(TreeDocGia* gocCayDocGia, DanhSachDauSach* danhSachDauSach, StateMuonTra* trangThaiMuonTra, int maThe, const char* maSach, const Date& ngayMat, const char* title, const char* message, const char* confirmBtnText = "Xác Nhận", const char* cancelBtnText = "Hủy Bỏ") {
    batDauConfirmDialog(title, message, confirmBtnText, cancelBtnText);
    resetConfirmState();
    hopThoaiXacNhan.confirmAction = CONFIRM_ACTION_BAO_MAT_SACH;
    hopThoaiXacNhan.ctxBaoMatSach.gocCayDocGia = gocCayDocGia;
    hopThoaiXacNhan.ctxBaoMatSach.danhSachDauSach = danhSachDauSach;
    hopThoaiXacNhan.ctxBaoMatSach.trangThaiMuonTra = trangThaiMuonTra;
    hopThoaiXacNhan.ctxBaoMatSach.maThe = maThe;
    saoChepChuoi(hopThoaiXacNhan.ctxBaoMatSach.maSach, maSach ? maSach : "", MAX_MASACH);
    hopThoaiXacNhan.ctxBaoMatSach.ngayMat = ngayMat;
}

// Kiem tra nhan phim Enter
inline bool IsEnterPressed() {
    return IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER);
}

// Nut bam
inline bool GuiButton(Rectangle rect, const char* text, Color bg, Color fg, float fontSize = 15.0f, bool bold = false, float roundness = 0.38f, bool disabled = false) {
    if (disabled) {
        if (cheDoGiaoDienSang) {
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
        Font useFont = (bold && fontInDam.texture.id > 0) ? fontInDam : fontMacDinh;
        Vector2 size = MeasureTextEx(useFont, text, fontSize, 1.0f);
        Vector2 pos = { rect.x + (rect.width - size.x) / 2.0f, rect.y + (rect.height - size.y) / 2.0f };
        DrawTextEx(useFont, text, pos, fontSize, 1.0f, fg);
        return false;
    }

    Vector2 mousePos = GetMousePosition();
    bool hovered = !IsUIInputBlocked() && CheckCollisionPointRec(mousePos, rect);
    bool pressed = hovered && IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    Color drawBg = bg;
    if (hovered) {
        if (cheDoGiaoDienSang && bg.r > 215 && bg.g > 215 && bg.b > 215) {
            drawBg.r = (unsigned char)timMax(0, bg.r - 18);
            drawBg.g = (unsigned char)timMax(0, bg.g - 18);
            drawBg.b = (unsigned char)timMax(0, bg.b - 18);
        } else {
            drawBg.r = (unsigned char)timMin(255, bg.r + 25);
            drawBg.g = (unsigned char)timMin(255, bg.g + 25);
            drawBg.b = (unsigned char)timMin(255, bg.b + 25);
        }
    }
    Rectangle drawRect = rect;
    if (pressed && !cheDoGiamChuyenDong) {
        drawRect.y += 1.0f;
    }
    DrawRectangleRounded(drawRect, roundness, 8, drawBg);
    bool isColoredButton = (bg.r == C_PRIMARY.r && bg.g == C_PRIMARY.g && bg.b == C_PRIMARY.b) ||
                           (bg.r == C_SUCCESS.r && bg.g == C_SUCCESS.g && bg.b == C_SUCCESS.b) ||
                           (bg.r == C_DANGER.r  && bg.g == C_DANGER.g  && bg.b == C_DANGER.b)  ||
                           (bg.r == C_WARNING.r && bg.g == C_WARNING.g && bg.b == C_WARNING.b);
    if (!isColoredButton) {
        DrawRectangleRoundedLinesEx(drawRect, roundness, 8, 1.0f, hovered ? C_PRIMARY_HOVER : C_PANEL_BORDER);
    }

    // Tu dong chuyen chu sang trang neu nen mau dam o che do sang
    Color drawFg = fg;
    if (cheDoGiaoDienSang) {
        float lum = (0.299f * bg.r + 0.587f * bg.g + 0.114f * bg.b);
        if (lum < 175.0f && (fg.r == C_TEXT.r && fg.g == C_TEXT.g && fg.b == C_TEXT.b)) {
            drawFg = WHITE;
        } else if ((bg.r == C_PRIMARY.r && bg.g == C_PRIMARY.g && bg.b == C_PRIMARY.b) ||
                   (bg.r == C_DANGER.r  && bg.g == C_DANGER.g  && bg.b == C_DANGER.b)  ||
                   (bg.r == C_SUCCESS.r && bg.g == C_SUCCESS.g && bg.b == C_SUCCESS.b) ||
                   (bg.r == C_WARNING.r && bg.g == C_WARNING.g && bg.b == C_WARNING.b)) {
            if (fg.r == C_TEXT.r && fg.g == C_TEXT.g && fg.b == C_TEXT.b) {
                drawFg = WHITE;
            }
        }
    }

    Font useFont = (bold && fontInDam.texture.id > 0) ? fontInDam : fontMacDinh;
    Vector2 size = MeasureTextEx(useFont, text, fontSize, 1.0f);
    Vector2 pos = { drawRect.x + (drawRect.width - size.x) / 2.0f, drawRect.y + (drawRect.height - size.y) / 2.0f };
    DrawTextEx(useFont, text, pos, fontSize, 1.0f, drawFg);

    bool clicked = !IsUIInputBlocked() && hovered && IsMouseClickAvailable(MOUSE_BUTTON_LEFT);
    if (clicked) {
        ConsumeMouseClick(MOUSE_BUTTON_LEFT);
    }
    return clicked;
}

// Mau nen hang khi di chuot
inline Color GetRowHoverBg(Color baseBg) {
    if (cheDoGiaoDienSang) {
        return Color{ (unsigned char)timMax(0, baseBg.r - 8),
                      (unsigned char)timMax(0, baseBg.g - 8),
                      (unsigned char)timMax(0, baseBg.b - 8), baseBg.a };
    } else {
        return Color{ (unsigned char)timMin(255, baseBg.r + 10),
                      (unsigned char)timMin(255, baseBg.g + 10),
                      (unsigned char)timMin(255, baseBg.b + 14), baseBg.a };
    }
}

// Di chuyen lui 1 ky tu UTF-8
inline int luiKyTuUTF8(const char* buf, int pos) {
    if (pos <= 0) return 0;
    pos--;
    // Trong UTF-8, cac byte phu (continuation bytes: 10xxxxxx) co mat na (c & 0xC0) == 0x80:
    // Lui qua cac byte phu de tro dung ve byte dan dau cua ky tu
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
    // Nhan dien do dai byte cua ky tu UTF-8 qua byte dau tien (RFC 3629):
    if ((c & 0x80) == 0) charSize = 1;          // 0xxxxxxx: ASCII 1 byte
    else if ((c & 0xE0) == 0xC0) charSize = 2; // 110xxxxx: 2 byte (mat na 0xE0 = 11100000)
    else if ((c & 0xF0) == 0xE0) charSize = 3; // 1110xxxx: 3 byte (mat na 0xF0 = 11110000, tieng Viet co dau)
    else if ((c & 0xF8) == 0xF0) charSize = 4; // 11110xxx: 4 byte (mat na 0xF8 = 11111000, emoji)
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
inline int layViTriConTroTuX(Font font, const char* buffer, int len, float fontSize, float localMouseX) {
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
        for (int i = 0; i < soLuong; ++i) {
            if (mangId[i] == id) return;
        }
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
    bool justDoubleClicked = false;

    // Buffer Undo
    char undoBuffer[512] = "";
    int  undoCursorPos = 0;
    bool hasUndo = false;
    DanhSachThuTuInput previousInputOrder;
    DanhSachThuTuInput currentInputOrder;
    bool tabHandledThisFrame = false;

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

inline bool IsDoubleClickTarget(int targetId, double maxInterval = 0.80) {
    static int lastTarget = -1;
    static double lastClickTime = 0.0;
    double now = GetTime();
    bool isDoubleClick = (targetId == lastTarget && (now - lastClickTime) < maxInterval && (now - lastClickTime) > 0.001);
    if (isDoubleClick) {
        lastTarget = -1;
        lastClickTime = 0.0;
    } else {
        lastTarget = targetId;
        lastClickTime = now;
    }
    return isDoubleClick;
}

inline int RenderContextMenu(const char* const items[], int itemCount) {
    if (!menuNguCanh.open || itemCount <= 0) return -1;
    ContextMenuInputScope contextMenuInputScope;

    const float menuW = 180.0f;
    const float itemH = 32.0f;
    float screenW = (float)GetScreenWidth();
    float screenH = (float)GetScreenHeight();
    float menuH = itemCount * itemH + 8.0f;
    Rectangle menu = { menuNguCanh.position.x, menuNguCanh.position.y, menuW, menuH };
    if (menu.x + menu.width > screenW) menu.x = screenW - menu.width - 6.0f;
    if (menu.y + menu.height > screenH) menu.y = screenH - menu.height - 6.0f;
    menu.x = timMax(6.0f, menu.x);
    menu.y = timMax(6.0f, menu.y);

    // Lop do bong cho phan tu
    for (int s = 0; s < 3; ++s) {
        float spread = (float)(3 - s) * 2.5f;
        float offsetY = (float)(s + 1) * 2.0f;
        unsigned char shadowAlpha = (unsigned char)(cheDoGiaoDienSang ? (8 + s * 6) : (12 + s * 8));
        DrawRectangleRounded(
            { menu.x - spread, menu.y - spread + offsetY, menu.width + spread * 2.0f, menu.height + spread * 2.0f },
            0.12f, 6, Color{ 0, 0, 0, shadowAlpha }
        );
    }

    Color bg = cheDoGiaoDienSang ? Color{ 255, 255, 255, 255 } : Color{ 30, 32, 48, 255 };
    DrawRectangleRounded(menu, 0.12f, 6, bg);
    DrawRectangleRoundedLinesEx(menu, 0.12f, 6, 1.2f, C_PANEL_BORDER);

    Vector2 mouse = GetMousePosition();
    for (int i = 0; i < itemCount; ++i) {
        Rectangle itemRect = { menu.x + 4.0f, menu.y + 4.0f + i * itemH, menu.width - 8.0f, itemH - 2.0f };
        bool hovered = CheckCollisionPointRec(mouse, itemRect);
        if (hovered) {
            Color hoverBg = cheDoGiaoDienSang ? Color{ 241, 245, 249, 255 } : Color{ 38, 40, 58, 255 };
            DrawRectangleRounded(itemRect, 0.18f, 4, hoverBg);
        }
        DrawTextEx(fontInDam, items[i], { itemRect.x + 10.0f, itemRect.y + (itemH - 14.0f) / 2.0f }, 13.5f, 1.0f, hovered ? C_PRIMARY : C_TEXT);
        if (hovered && IsMouseClickAvailable(MOUSE_BUTTON_LEFT)) {
            ConsumeMouseClick(MOUSE_BUTTON_LEFT);
            return i;
        }
    }
    if ((IsMouseClickAvailable(MOUSE_BUTTON_LEFT) || IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) &&
        !CheckCollisionPointRec(mouse, menu)) {
        if (IsMouseClickAvailable(MOUSE_BUTTON_LEFT)) {
            ConsumeMouseClick(MOUSE_BUTTON_LEFT);
        }
        return -2;
    }
    return -1;
}

inline void BeginGuiInputFrame() {
    GuiInputState& state = GetGuiInputState();
    state.previousInputOrder = state.currentInputOrder;
    state.currentInputOrder.xoaSach();
    state.tabHandledThisFrame = false;
}

// O nhap van ban (ho tro chuot click/keo boi den, double click chon tu, phim mui ten, Home, End,
// Backspace, Delete, Ctrl+A, Ctrl+C, Ctrl+X, Ctrl+V, Ctrl+Z, Ctrl+Backspace/W, Ctrl+Delete, Ctrl+U/K, Ctrl+Left/Right, Tab/Shift+Tab, UTF-8)
inline void GuiTextInput(Rectangle rect, char* buffer, int maxLen, int inputId, int& activeId, const char* placeholder, bool onlyNumbers = false) {
    GuiInputState& state = GetGuiInputState();
    state.currentInputOrder.them(inputId);
    Vector2 mousePos = GetMousePosition();
    int len = (int)strlen(buffer);
    float fontSize = 14.5f;
    bool overlayActive = (khungChonNgay.active || IsUIInputBlocked());

    if (!overlayActive) {
        if (IsMouseClickAvailable(MOUSE_BUTTON_LEFT)) {
            if (CheckCollisionPointRec(mousePos, rect)) {
                activeId = inputId;
                state.activeInputId = inputId;
                float localMouseX = mousePos.x - (rect.x + 8.0f) + state.scrollOffset;
                state.cursorPos = layViTriConTroTuX(fontInDam, buffer, len, fontSize, localMouseX);
                state.selStart = state.cursorPos;
                state.selEnd = state.cursorPos;
                state.blinkTimer = (float)GetTime();
                ConsumeMouseClick(MOUSE_BUTTON_LEFT);

                // Double click de chon ca tu
                static float lastClickTime = 0.0f;
                static int   lastClickId = -1;
                float curTime = (float)GetTime();
                if (curTime - lastClickTime < 0.80f && curTime - lastClickTime > 0.001f && lastClickId == inputId && len > 0) {
                    state.selStart = timDauTuPhiaTruoc(buffer, state.cursorPos);
                    state.selEnd = timDauTuKeTiep(buffer, state.selStart, len);
                    state.cursorPos = state.selEnd;
                    state.justDoubleClicked = true;
                    lastClickTime = 0.0f;
                    lastClickId = -1;
                } else {
                    lastClickTime = curTime;
                    lastClickId = inputId;
                }
            } else if (activeId == inputId) {
                activeId = -1;
                state.activeInputId = -1;
                state.clearSelection();
            }
        } else if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && activeId == inputId && CheckCollisionPointRec(mousePos, rect)) {
            if (!state.justDoubleClicked) {
                float localMouseX = mousePos.x - (rect.x + 8.0f) + state.scrollOffset;
                state.cursorPos = layViTriConTroTuX(fontInDam, buffer, len, fontSize, localMouseX);
                state.selEnd = state.cursorPos;
                state.blinkTimer = (float)GetTime();
            }
        } else if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) && activeId == inputId) {
            state.justDoubleClicked = false;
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
        // Canh chinh con tro chuot ve dung byte dan dau UTF-8 neu bi lech vao byte phu (continuation byte: 10xxxxxx):
        while (state.cursorPos > 0 && ((unsigned char)buffer[state.cursorPos] & 0xC0) == 0x80) {
            state.cursorPos--;
        }

        bool isCtrlDown = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
        bool isShiftDown = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);

        // Phim dieu huong mui ten Trai / Phai, Home, End (co ho tro Shift boi den va Ctrl nhay tu)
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

        // Ctrl + A: Chon toan bo chuoi
        if (isCtrlDown && IsKeyPressed(KEY_A)) {
            state.selStart = 0;
            state.selEnd = len;
            state.cursorPos = len;
            state.blinkTimer = (float)GetTime();
        }

        // Ctrl + C: Sao chep vao clipboard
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

        // Ctrl + X: Cat vao clipboard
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

        // Ctrl + V: Dan tu clipboard
        if (isCtrlDown && IsKeyPressed(KEY_V)) {
            const char* clip = GetClipboardText();
            if (clip != nullptr && clip[0] != '\0') {
                state.deleteSelection(buffer, len);
                state.saveUndo(buffer, state.cursorPos);
                int clipLen = (int)strlen(clip);
                for (int i = 0; i < clipLen && len < maxLen - 1; ) {
                    unsigned char c = (unsigned char)clip[i];
                    int sz = 1;
                    // Xac dinh do dai byte de sao chep tron ven ky tu UTF-8 (1..4 byte):
                    if ((c & 0x80) == 0) sz = 1;          // ASCII 1 byte
                    else if ((c & 0xE0) == 0xC0) sz = 2; // 2 byte (mat na 0xE0)
                    else if ((c & 0xF0) == 0xE0) sz = 3; // 3 byte (mat na 0xF0, tieng Viet co dau)
                    else if ((c & 0xF8) == 0xF0) sz = 4; // 4 byte (mat na 0xF8, emoji)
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

        // Ctrl + Z: Hoan tac (Undo / Redo)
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

        // Ctrl + Backspace hoac Ctrl + W: Xoa tu phia truoc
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

        // Ctrl + Delete: Xoa tu phia sau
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

        // Ctrl + U: Xoa toan bo noi dung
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

        // Ctrl + K: Xoa tu con tro den cuoi dong
        if (isCtrlDown && IsKeyPressed(KEY_K)) {
            if (state.cursorPos < len) {
                state.saveUndo(buffer, state.cursorPos);
                buffer[state.cursorPos] = '\0';
                len = state.cursorPos;
                state.clearSelection();
                state.blinkTimer = (float)GetTime();
            }
        }

        // Xoa ky tu (Backspace va Delete thong thuong)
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

        // Nhap ky tu tu ban phim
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

        // Phim TAB / Shift + TAB chuyen o nhap lieu
        if (IsKeyPressed(KEY_TAB) && !state.tabHandledThisFrame) {
            state.tabHandledThisFrame = true;
            const DanhSachThuTuInput& order = (state.previousInputOrder.soLuong > 0)
                                            ? state.previousInputOrder
                                            : state.currentInputOrder;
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
                int curId = order.mangId[i];
                if (groupForInput(curId) == groupForInput(inputId)) {
                    bool already = false;
                    for (int g = 0; g < groupCount; ++g) {
                        if (groupInputs[g] == curId) { already = true; break; }
                    }
                    if (!already) {
                        groupInputs[groupCount++] = curId;
                    }
                }
            }
            int index = -1;
            for (int i = 0; i < groupCount; ++i) {
                if (groupInputs[i] == inputId) {
                    index = i;
                    break;
                }
            }
            if (index != -1 && groupCount > 0) {
                int step = isShiftDown ? -1 : 1;
                int nextIndex = (index + step + groupCount) % groupCount;
                activeId = groupInputs[nextIndex];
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
        textBeforeCursorW = MeasureTextEx(fontInDam, subBuf, fontSize, 1.0f).x;
    }

    if (isActive) {
        if (textBeforeCursorW - state.scrollOffset > availW) {
            state.scrollOffset = textBeforeCursorW - availW;
        }
        if (textBeforeCursorW - state.scrollOffset < 0.0f) {
            state.scrollOffset = textBeforeCursorW;
        }
        float totalW = MeasureTextEx(fontInDam, buffer, fontSize, 1.0f).x;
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
            selStartX = MeasureTextEx(fontInDam, subBuf, fontSize, 1.0f).x;
        }
        if (e > 0) {
            int cPos = timMin(e, (int)sizeof(subBuf) - 1);
            memcpy(subBuf, buffer, cPos);
            subBuf[cPos] = '\0';
            selEndX = MeasureTextEx(fontInDam, subBuf, fontSize, 1.0f).x;
        }

        float hlX = textDrawX + selStartX;
        float hlW = selEndX - selStartX;
        float hlY = rect.y + 4.0f;
        float hlH = rect.height - 8.0f;
        Color selBg = cheDoGiaoDienSang ? Color{ 59, 130, 246, 80 } : Color{ 59, 130, 246, 130 };
        DrawRectangleRounded({ hlX, hlY, hlW, hlH }, 0.2f, 4, selBg);
    }

    if (len == 0 && placeholder != nullptr) {
        DrawTextEx(fontInDam, placeholder, { rect.x + 8.0f, textY }, fontSize, 1.0f, C_MUTED);
    } else if (len > 0) {
        DrawTextEx(fontInDam, buffer, { textDrawX, textY }, fontSize, 1.0f, C_TEXT);
    }

    if (isActive) {
        float t = (float)GetTime() - state.blinkTimer;
        if (fmod(t, 1.0f) < 0.5f) {
            float curX = textDrawX + textBeforeCursorW;
            DrawLineEx({ curX + 1.0f, rect.y + 4.5f }, { curX + 1.0f, rect.y + rect.height - 4.5f }, 1.8f, C_PRIMARY);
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
        // Nhan dien so byte cua ky tu UTF-8 tiep theo:
        if ((c & 0x80) == 0) charBytes = 1;          // ASCII 1 byte
        else if ((c & 0xE0) == 0xC0) charBytes = 2; // 2 byte (mat na 0xE0)
        else if ((c & 0xF0) == 0xE0) charBytes = 3; // 3 byte (mat na 0xF0, tieng Viet co dau)
        else if ((c & 0xF8) == 0xF0) charBytes = 4; // 4 byte (mat na 0xF8, emoji)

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
        Font f = (fontInDam.texture.id > 0) ? fontInDam : fontMacDinh;
        DrawTextEx(f, title, { rect.x + 18.0f, rect.y + 14.0f }, 17.0f, 1.0f, C_TEXT);
        DrawLine((int)rect.x, (int)rect.y + 44, (int)rect.x + (int)rect.width, (int)rect.y + 44, C_PANEL_BORDER);
    }
}

// Menu tha xuong (Dropdown Trigger Button)
inline void GuiDropdown(Rectangle rect, const char* const items[], int itemCount, int& selectedIdx, bool& isOpen, Color customTextCol = Color{ 0, 0, 0, 0 }) {
    Vector2 mousePos = GetMousePosition();
    bool inputBlocked = IsUIInputBlocked();
    bool btnHovered = !inputBlocked && CheckCollisionPointRec(mousePos, rect);

    // Xu ly phim khi menu dang mo
    if (isOpen) {
        if (IsKeyPressed(KEY_UP)) {
            selectedIdx = (selectedIdx - 1 + itemCount) % itemCount;
        }
        if (IsKeyPressed(KEY_DOWN)) {
            selectedIdx = (selectedIdx + 1) % itemCount;
        }
        if (IsEnterPressed() || IsKeyPressed(KEY_SPACE)) {
            isOpen = false;
        }
    }

    // Mau nen dropdown theo trang thai
    Color bg = isOpen ? (cheDoGiaoDienSang ? Color{ 237, 242, 249, 255 } : Color{ 40, 42, 62, 255 })
                      : (btnHovered ? (cheDoGiaoDienSang ? Color{ 238, 242, 248, 255 } : Color{ 42, 44, 64, 255 })
                                    : (cheDoGiaoDienSang ? Color{ 248, 250, 252, 255 } : C_PANEL_ALT));

    Color borderCol = isOpen ? C_PRIMARY : (btnHovered ? C_PRIMARY_HOVER : C_PANEL_BORDER);
    float borderThick = isOpen ? 1.4f : 1.0f;

    DrawRectangleRounded(rect, 0.22f, 6, bg);
    DrawRectangleRoundedLinesEx(rect, 0.22f, 6, borderThick, borderCol);

    Font fBold = (fontInDam.texture.id > 0) ? fontInDam : fontMacDinh;

    const char* curText = (selectedIdx >= 0 && selectedIdx < itemCount) ? items[selectedIdx] : "";
    Color textCol = (customTextCol.a > 0) ? customTextCol : (btnHovered || isOpen ? C_PRIMARY : C_TEXT);
    float textY = rect.y + (rect.height - 14.0f) / 2.0f;

    // Cat ngan chuoi neu vuot qua chieu rong nut
    float maxTextW = rect.width - 32.0f;
    char shortText[128];
    catNganChuoiUTF8(curText, shortText, sizeof(shortText), fBold, 13.5f, maxTextW);
    DrawTextEx(fBold, shortText, { rect.x + 10.0f, textY }, 13.5f, 1.0f, textCol);

    // Mui ten dropdown
    float arrX = rect.x + rect.width - 14.0f;
    float arrY = rect.y + rect.height / 2.0f;
    Color arrCol = (isOpen || btnHovered) ? C_PRIMARY : C_MUTED;
    float arrSz = 3.5f;
    if (isOpen) {
        DrawLineEx({ arrX - arrSz, arrY + 1.5f }, { arrX, arrY - 2.5f }, 1.8f, arrCol);
        DrawLineEx({ arrX, arrY - 2.5f }, { arrX + arrSz, arrY + 1.5f }, 1.8f, arrCol);
    } else {
        DrawLineEx({ arrX - arrSz, arrY - 2.0f }, { arrX, arrY + 2.0f }, 1.8f, arrCol);
        DrawLineEx({ arrX, arrY + 2.0f }, { arrX + arrSz, arrY - 2.0f }, 1.8f, arrCol);
    }

    if (!inputBlocked && btnHovered && IsMouseClickAvailable(MOUSE_BUTTON_LEFT)) {
        isOpen = !isOpen;
        ConsumeMouseClick(MOUSE_BUTTON_LEFT);
    }
}

// Menu tha xuong noi (Dropdown Overlay Menu)
inline void GuiDropdownOverlay(Rectangle rect, const char* const items[], int itemCount, int& selectedIdx, bool& isOpen, const Color* itemColors = nullptr) {
    if (!isOpen) return;
    if (IsUIInputBlocked()) return;

    if (IsKeyPressed(KEY_ESCAPE)) {
        isOpen = false;
        return;
    }

    Vector2 mousePos = GetMousePosition();
    float itemH = 32.0f;
    float listH = itemCount * itemH + 8.0f;

    float listY = rect.y + rect.height + 4.0f;
    float screenH = (float)GetScreenHeight();
    if (screenH < 600.0f) screenH = (float)SCREEN_H;
    if (listY + listH > screenH - 10.0f) {
        listY = rect.y - listH - 4.0f;
    }
    Rectangle listRect = { rect.x, listY, rect.width, listH };

    // Do bong dropdown overlay
    for (int s = 0; s < 3; ++s) {
        float spread = (float)(3 - s) * 2.5f;
        float offsetY = (float)(s + 1) * 2.0f;
        unsigned char shadowAlpha = (unsigned char)(cheDoGiaoDienSang ? (8 + s * 6) : (12 + s * 8));
        DrawRectangleRounded(
            { listRect.x - spread, listRect.y - spread + offsetY, listRect.width + spread * 2.0f, listRect.height + spread * 2.0f },
            0.12f, 6, Color{ 0, 0, 0, shadowAlpha }
        );
    }

    // Khung nen overlay
    Color dropBg = cheDoGiaoDienSang ? Color{ 255, 255, 255, 255 } : Color{ 30, 32, 48, 255 };
    DrawRectangleRounded(listRect, 0.12f, 6, dropBg);
    DrawRectangleRoundedLinesEx(listRect, 0.12f, 6, 1.2f, C_PANEL_BORDER);

    Font fBold = (fontInDam.texture.id > 0) ? fontInDam : fontMacDinh;

    bool clickedOutside = IsMouseClickAvailable(MOUSE_BUTTON_LEFT) && !CheckCollisionPointRec(mousePos, listRect) && !CheckCollisionPointRec(mousePos, rect);

    for (int i = 0; i < itemCount; ++i) {
        Rectangle itemRect = { listRect.x + 4.0f, listRect.y + 4.0f + i * itemH, listRect.width - 8.0f, itemH - 2.0f };
        bool itemHovered = CheckCollisionPointRec(mousePos, itemRect);
        bool isSel = (i == selectedIdx);

        if (isSel) {
            DrawRectangleRounded(itemRect, 0.18f, 4, C_SELECTED_BG);
            DrawRectangleRoundedLinesEx(itemRect, 0.18f, 4, 1.0f, C_SELECTED_BORDER);
        } else if (itemHovered) {
            Color hoverBg = cheDoGiaoDienSang ? Color{ 241, 245, 249, 255 } : Color{ 38, 40, 58, 255 };
            DrawRectangleRounded(itemRect, 0.18f, 4, hoverBg);
        }

        Color itemTextCol = (itemColors != nullptr) ? itemColors[i] : (isSel ? C_PRIMARY : (itemHovered ? C_TEXT : C_TEXT));
        float itemTextY = itemRect.y + (itemRect.height - 14.0f) / 2.0f;
        DrawTextEx(fBold, items[i], { itemRect.x + 10.0f, itemTextY }, 13.5f, 1.0f, itemTextCol);

        // Dau tich muc dang chon
        if (isSel) {
            float chkX = itemRect.x + itemRect.width - 15.0f;
            float chkY = itemRect.y + itemRect.height / 2.0f;
            Color chkCol = (itemColors != nullptr) ? itemColors[i] : C_PRIMARY;
            DrawLineEx({ chkX - 4.5f, chkY }, { chkX - 1.5f, chkY + 3.0f }, 1.8f, chkCol);
            DrawLineEx({ chkX - 1.5f, chkY + 3.0f }, { chkX + 4.0f, chkY - 3.0f }, 1.8f, chkCol);
        }

        if (itemHovered && IsMouseClickAvailable(MOUSE_BUTTON_LEFT)) {
            selectedIdx = i;
            isOpen = false;
            clickedOutside = false;
            ConsumeMouseClick(MOUSE_BUTTON_LEFT);
        }
    }

    if (clickedOutside) {
        isOpen = false;
        ConsumeMouseClick(MOUSE_BUTTON_LEFT);
    }
}

// ============================================================================
// STATUS PILL & BADGES
// ============================================================================
enum StatusPillType {
    PILL_SUCCESS = 0,
    PILL_DANGER,
    PILL_WARNING,
    PILL_PRIMARY,
    PILL_MUTED,
    PILL_CATEGORY
};

inline void GuiStatusPill(Rectangle rect, const char* text, StatusPillType type, float fontSize = 12.0f, bool withDot = true) {
    Color bg, fg, border, dotCol;
    switch (type) {
        case PILL_SUCCESS:
            bg = C_SUCCESS_BG; fg = C_SUCCESS; border = C_SUCCESS_BORDER; dotCol = C_SUCCESS; break;
        case PILL_DANGER:
            bg = C_DANGER_BG; fg = C_DANGER; border = C_DANGER_BORDER; dotCol = C_DANGER; break;
        case PILL_WARNING:
            bg = C_WARNING_BG; fg = C_WARNING; border = C_WARNING_BORDER; dotCol = C_WARNING; break;
        case PILL_PRIMARY:
            bg = C_PRIMARY_BG; fg = C_PRIMARY; border = C_PRIMARY_BORDER; dotCol = C_PRIMARY; break;
        case PILL_CATEGORY:
            bg = C_CATEGORY_BG; fg = C_CATEGORY; border = C_CATEGORY_BORDER; dotCol = C_CATEGORY; break;
        default:
        case PILL_MUTED:
            bg = C_MUTED_BG; fg = C_MUTED; border = C_MUTED_BORDER; dotCol = C_MUTED; break;
    }

    DrawRectangleRounded(rect, 0.40f, 6, bg);
    DrawRectangleRoundedLinesEx(rect, 0.40f, 6, 1.0f, border);

    Font fBold = (fontInDam.texture.id > 0) ? fontInDam : fontMacDinh;
    Vector2 tSz = MeasureTextEx(fBold, text, fontSize, 1.0f);

    float startX = rect.x;
    if (withDot) {
        float dotRadius = 3.0f;
        float dotGap = 5.0f;
        float contentW = dotRadius * 2.0f + dotGap + tSz.x;
        startX = rect.x + timMax(6.0f, (rect.width - contentW) / 2.0f);
        float dotY = rect.y + rect.height / 2.0f;
        DrawCircleV({ startX + dotRadius, dotY }, dotRadius, dotCol);
        startX += dotRadius * 2.0f + dotGap;
    } else {
        startX = rect.x + timMax(4.0f, (rect.width - tSz.x) / 2.0f);
    }

    float textY = rect.y + (rect.height - tSz.y) / 2.0f;
    DrawTextEx(fBold, text, { startX, textY }, fontSize, 1.0f, fg);
}

struct KeyEntry { const char* key; const char* desc; };

static void veHangPhimTat(Font fBold, float rx, float ry, const char* keyStr, const char* descStr, Color keyCol) {
    float badgeW = 126.0f;
    float badgeH = 20.0f;
    Rectangle bRect = { rx, ry, badgeW, badgeH };
    Color badgeBg = cheDoGiaoDienSang ? Color{ 241, 245, 249, 255 } : C_PANEL;
    Color badgeBorder = cheDoGiaoDienSang ? Color{ 203, 213, 225, 255 } : C_PANEL_BORDER;
    DrawRectangleRounded(bRect, 0.30f, 4, badgeBg);
    DrawRectangleRoundedLinesEx(bRect, 0.30f, 4, 1.0f, badgeBorder);

    Vector2 kSz = MeasureTextEx(fBold, keyStr, 11.5f, 1.0f);
    DrawTextEx(fBold, keyStr, { rx + (badgeW - kSz.x) / 2.0f, ry + 3.0f }, 11.5f, 1.0f, keyCol);
    DrawTextEx(fBold, descStr, { rx + badgeW + 10.0f, ry + 3.0f }, 12.5f, 1.0f, C_TEXT);
}

static void veKhungNhomPhimTat(Font fBold, float bx, float by, float bw, float bh, const char* title, Color accentCol,
                              const KeyEntry* items, int itemCount) {
    Rectangle cardRect = { bx, by, bw, bh };
    DrawRectangleRounded(cardRect, 0.05f, 6, C_PANEL);
    DrawRectangleRoundedLinesEx(cardRect, 0.05f, 6, 1.0f, C_PANEL_BORDER);

    // Header tieu de the
    Color headerBg = cheDoGiaoDienSang ? Color{ 241, 245, 249, 255 } : C_PANEL_ALT;
    DrawRectangleRounded({ bx, by, bw, 28.0f }, 0.15f, 6, headerBg);
    DrawTextEx(fBold, title, { bx + 14.0f, by + 6.0f }, 13.0f, 1.0f, accentCol);
    DrawLine((int)bx, (int)by + 28, (int)(bx + bw), (int)by + 28, C_PANEL_BORDER);

    float itemY = by + 34.0f;
    for (int ki = 0; ki < itemCount; ++ki) {
        veHangPhimTat(fBold, bx + 10.0f, itemY, items[ki].key, items[ki].desc, accentCol);
        itemY += 24.0f;
    }
}

// Ve khung nen modal (backdrop, do bong, khung the va nut dong)
inline bool veKhungModal(Rectangle boxRect, int screenW, int screenH, [[maybe_unused]] Color accentColor = C_PRIMARY, bool hasCloseBtn = true, float animEase = 1.0f) {
    float ease = cheDoGiamChuyenDong ? 1.0f : timMax(0.0f, timMin(1.0f, animEase));

    // Man mo nen (Backdrop)
    unsigned char maxAlpha = cheDoGiaoDienSang ? 115 : 180;
    unsigned char bgAlpha = (unsigned char)(maxAlpha * ease);
    Color backdropCol = cheDoGiaoDienSang ? Color{ 15, 23, 42, bgAlpha } : Color{ 8, 10, 18, bgAlpha };
    DrawRectangle(0, 0, screenW, screenH, backdropCol);

    // Do bong modal
    for (int s = 0; s < 5; ++s) {
        float spread = (float)(5 - s) * 3.5f;
        float offsetY = (float)(s + 1) * 3.0f;
        unsigned char baseShadow = (unsigned char)(cheDoGiaoDienSang ? (6 + s * 5) : (9 + s * 7));
        unsigned char shadowAlpha = (unsigned char)(baseShadow * ease);
        DrawRectangleRounded(
            { boxRect.x - spread, boxRect.y - spread + offsetY, boxRect.width + spread * 2.0f, boxRect.height + spread * 2.0f },
            0.04f, 8, Color{ 0, 0, 0, shadowAlpha }
        );
    }

    // Than hop thoai va vien
    Color cardBg = cheDoGiaoDienSang ? Color{ 255, 255, 255, 255 } : Color{ 30, 31, 48, 255 };
    DrawRectangleRounded(boxRect, 0.04f, 8, cardBg);
    DrawRectangleRoundedLinesEx(boxRect, 0.04f, 8, 1.2f, C_PANEL_BORDER);

    // Nut dong [✕]
    bool clickedClose = false;
    if (hasCloseBtn) {
        Rectangle closeBtnRect = { boxRect.x + boxRect.width - 42.0f, boxRect.y + 16.0f, 26.0f, 26.0f };
        Vector2 mousePos = GetMousePosition();
        bool hoveredClose = CheckCollisionPointRec(mousePos, closeBtnRect);
        if (hoveredClose) {
            Color closeBg = cheDoGiaoDienSang ? Color{ 226, 232, 240, 200 } : Color{ 48, 52, 72, 200 };
            DrawRectangleRounded(closeBtnRect, 0.35f, 4, closeBg);
        }
        Vector2 cMid = { closeBtnRect.x + 13.0f, closeBtnRect.y + 13.0f };
        Color xColor = hoveredClose ? C_TEXT : C_MUTED;
        float xSz = 4.5f;
        DrawLineEx({ cMid.x - xSz, cMid.y - xSz }, { cMid.x + xSz, cMid.y + xSz }, 1.8f, xColor);
        DrawLineEx({ cMid.x + xSz, cMid.y - xSz }, { cMid.x - xSz, cMid.y + xSz }, 1.8f, xColor);
        if (!IsUIInputBlocked() && hoveredClose && IsMouseClickAvailable(MOUSE_BUTTON_LEFT)) {
            ConsumeMouseClick(MOUSE_BUTTON_LEFT);
            clickedClose = true;
        }
    }

    return clickedClose;
}

// Modal huong dan phim tat he thong
inline void veHuongDanPhimTat(bool& showModal, int screenW, int screenH) {
    static float s_hotkeyAnim = 0.0f;
    if (!showModal) {
        s_hotkeyAnim = 0.0f;
        return;
    }

    float dt = GetFrameTime();
    if (dt <= 0.0f || dt > 0.1f) dt = 0.016f;
    s_hotkeyAnim = cheDoGiamChuyenDong ? 1.0f : timMin(1.0f, s_hotkeyAnim + dt * 14.0f);
    float ease = 1.0f - (1.0f - s_hotkeyAnim) * (1.0f - s_hotkeyAnim);

    if (phimTatDangChoNhaChuot) {
        if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            phimTatDangChoNhaChuot = false;
        }
    }
    bool allowInteraction = !modalPhimTatVuaMo && !phimTatDangChoNhaChuot && (s_hotkeyAnim >= 0.5f);
    modalPhimTatVuaMo = false;
    ModalInputScope modalInputScope(allowInteraction);

    float mw = timMin(1060.0f, (float)screenW - 40.0f);
    float mh = timMin(660.0f, (float)screenH - 24.0f);
    float mx = ((float)screenW - mw) / 2.0f;
    float offsetY = cheDoGiamChuyenDong ? 0.0f : (1.0f - ease) * -10.0f;
    float my = ((float)screenH - mh) / 2.0f + offsetY;
    Rectangle mRect = { mx, my, mw, mh };

    bool clickedClose = veKhungModal(mRect, screenW, screenH, C_PRIMARY, true, ease);

    if (clickedClose || IsKeyPressed(KEY_ESCAPE)) {
        showModal = false;
        thoiGianChoPhimTatModal = 0.0f;
        phimTatDangChoNhaChuot = false;
        s_hotkeyAnim = 0.0f;
        ConsumeMouseClick(MOUSE_BUTTON_LEFT);
        return;
    }

    // Header
    Font fBold = (fontInDam.texture.id > 0) ? fontInDam : fontMacDinh;
    Font fReg  = (fontMacDinh.texture.id > 0) ? fontMacDinh : fontInDam;

    DrawTextEx(fBold, "BẢNG TRA CỨU PHÍM TẮT & ĐIỀU HƯỚNG BÀN PHÍM", { mx + 24.0f, my + 18.0f }, 17.5f, 1.0f, C_TEXT);
    DrawTextEx(fReg, "Hỗ trợ thao tác toàn diện không cần chuột: điều hướng danh sách, bộ lọc, phím tắt nhập liệu...",
               { mx + 24.0f, my + 44.0f }, 13.0f, 1.0f, C_MUTED);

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
            { "F9",            "Bật / Tắt hiệu ứng chuyển động (Reduced Motion)" },
            { "F11",           "Bật / Tắt chế độ toàn màn hình" },
            { "ESC",           "Hủy thao tác / Đóng cửa sổ / Bỏ chọn" }
        };
        veKhungNhomPhimTat(fBold, x1, y1, colW, colH, "1. HỆ THỐNG & TOÀN CỤC", C_PRIMARY, c1, 6);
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
        // Mau nhan nhom soan thao van ban
        Color card4Col = cheDoGiaoDienSang ? Color{ 109, 40, 217, 255 } : Color{ 192, 132, 252, 255 };
        veKhungNhomPhimTat(fBold, x2, y3, colW, colH, "4. SOẠN THẢO VĂN BẢN (Ô NHẬP LIỆU)", card4Col, c4, 9);
    }

    // Footer
    DrawLine((int)mx + 20, (int)footY, (int)(mx + mw - 20), (int)footY, C_PANEL_BORDER);
    DrawTextEx(fReg, "Mẹo: Bấm ESC hoặc F1 bất kỳ lúc nào để đóng bảng trợ giúp này.",
               { mx + 24.0f, footY + 12.0f }, 13.0f, 1.0f, C_MUTED);

    if (GuiButton({ mx + mw - 140.0f, footY + 6.0f, 120.0f, 32.0f }, "Đóng (ESC)", C_PRIMARY, C_TEXT, 13.5f, true, 0.35f)) {
        showModal = false;
        thoiGianChoPhimTatModal = 0.0f;
        phimTatDangChoNhaChuot = false;
        ConsumeMouseClick(MOUSE_BUTTON_LEFT);
    }
}

// Ve bieu tuong hop thoai thong bao
inline void veIconThongBao(Vector2 center, PopupType type, Color accent) {
    if (type == POPUP_SUCCESS) {
        // Dau tich xanh (checkmark)
        Vector2 p1 = { center.x - 7.5f, center.y + 0.5f };
        Vector2 p2 = { center.x - 2.0f, center.y + 6.0f };
        Vector2 p3 = { center.x + 8.0f, center.y - 5.5f };
        DrawLineEx(p1, p2, 2.8f, accent);
        DrawLineEx(p2, p3, 2.8f, accent);
        DrawCircleV(p1, 1.4f, accent);
        DrawCircleV(p2, 1.4f, accent);
        DrawCircleV(p3, 1.4f, accent);
    } else if (type == POPUP_ERROR) {
        // Dau cheo do (cross)
        float sz = 6.0f;
        DrawLineEx({ center.x - sz, center.y - sz }, { center.x + sz, center.y + sz }, 2.8f, accent);
        DrawLineEx({ center.x + sz, center.y - sz }, { center.x - sz, center.y + sz }, 2.8f, accent);
        DrawCircleV({ center.x - sz, center.y - sz }, 1.4f, accent);
        DrawCircleV({ center.x + sz, center.y + sz }, 1.4f, accent);
        DrawCircleV({ center.x + sz, center.y - sz }, 1.4f, accent);
        DrawCircleV({ center.x - sz, center.y + sz }, 1.4f, accent);
    } else if (type == POPUP_WARNING) {
        // Dau cham than canh bao (!)
        DrawLineEx({ center.x, center.y - 8.5f }, { center.x, center.y + 1.5f }, 3.0f, accent);
        DrawCircleV({ center.x, center.y - 8.5f }, 1.5f, accent);
        DrawCircleV({ center.x, center.y + 1.5f }, 1.5f, accent);
        DrawCircleV({ center.x, center.y + 7.0f }, 2.0f, accent);
    } else { // POPUP_INFO
        // Chu 'i' thong tin
        DrawCircleV({ center.x, center.y - 7.0f }, 2.0f, accent);
        DrawLineEx({ center.x, center.y - 2.0f }, { center.x, center.y + 7.5f }, 2.8f, accent);
        DrawCircleV({ center.x, center.y - 2.0f }, 1.4f, accent);
        DrawCircleV({ center.x, center.y + 7.5f }, 1.4f, accent);
    }
}

// Cau truc luu tru cac dong van ban tu dong be dong theo pixel
struct DialogWrappedText {
    char lines[32][256];
    int count = 0;
};

// Tu dong phan tach chuoi theo ranh gioi tu va pixel ma khong lam rach UTF-8
inline DialogWrappedText wrapDialogMessage(const char* message, Font font, float fontSize, float maxWidth) {
    DialogWrappedText res;
    res.count = 0;
    if (!message || message[0] == '\0') {
        res.lines[0][0] = '\0';
        res.count = 1;
        return res;
    }

    const char* p = message;
    char currentLine[256] = "";

    while (*p != '\0' && res.count < 30) {
        if (*p == '\n') {
            saoChepChuoi(res.lines[res.count++], currentLine, 256);
            currentLine[0] = '\0';
            p++;
            continue;
        }

        while (*p == ' ') p++;
        if (*p == '\0' || *p == '\n') continue;

        char word[256];
        int wlen = 0;
        while (*p != '\0' && *p != ' ' && *p != '\n') {
            unsigned char c = (unsigned char)*p;
            int charBytes = 1;
            // Tinh so byte cua ky tu UTF-8 trong tu (1..4 byte):
            if ((c & 0x80) == 0) charBytes = 1;          // ASCII 1 byte
            else if ((c & 0xE0) == 0xC0) charBytes = 2; // 2 byte (mat na 0xE0)
            else if ((c & 0xF0) == 0xE0) charBytes = 3; // 3 byte (mat na 0xF0, tieng Viet co dau)
            else if ((c & 0xF8) == 0xF0) charBytes = 4; // 4 byte (mat na 0xF8, emoji)

            if (wlen + charBytes >= 254) break;
            for (int k = 0; k < charBytes && *p != '\0'; ++k) {
                word[wlen++] = *p++;
            }
        }
        word[wlen] = '\0';

        char testLine[512];
        if (currentLine[0] == '\0') {
            saoChepChuoi(testLine, word, sizeof(testLine));
        } else {
            snprintf(testLine, sizeof(testLine), "%s %s", currentLine, word);
        }

        float testW = MeasureTextEx(font, testLine, fontSize, 1.0f).x;
        if (testW <= maxWidth || currentLine[0] == '\0') {
            saoChepChuoi(currentLine, testLine, sizeof(currentLine));
        } else {
            saoChepChuoi(res.lines[res.count++], currentLine, 256);
            saoChepChuoi(currentLine, word, sizeof(currentLine));
        }
    }

    if (currentLine[0] != '\0' && res.count < 30) {
        saoChepChuoi(res.lines[res.count++], currentLine, 256);
    }
    if (res.count == 0) {
        res.lines[0][0] = '\0';
        res.count = 1;
    }
    return res;
}

// Nut bam rieng biet cho hop thoai thong bao/xac nhan
inline bool GuiDialogButton(Rectangle rect, const char* text, Color bg, Color fg, Color borderCol, float fontSize = 13.5f, bool bold = true, float roundness = 0.35f) {
    Vector2 mousePos = GetMousePosition();
    bool hovered = CheckCollisionPointRec(mousePos, rect);
    Color drawBg = bg;
    if (hovered) {
        if (cheDoGiaoDienSang) {
            if (bg.r > 230 && bg.g > 230 && bg.b > 230) {
                drawBg = Color{ (unsigned char)(bg.r - 18), (unsigned char)(bg.g - 18), (unsigned char)(bg.b - 18), bg.a };
            } else {
                drawBg = Color{ (unsigned char)timMin(255, bg.r + 20), (unsigned char)timMin(255, bg.g + 20), (unsigned char)timMin(255, bg.b + 20), bg.a };
            }
        } else {
            drawBg = Color{ (unsigned char)timMin(255, bg.r + 25), (unsigned char)timMin(255, bg.g + 25), (unsigned char)timMin(255, bg.b + 25), bg.a };
        }
    }
    DrawRectangleRounded(rect, roundness, 6, drawBg);
    if (borderCol.a > 0) {
        DrawRectangleRoundedLinesEx(rect, roundness, 6, 1.0f, borderCol);
    }

    Font useFont = (bold && fontInDam.texture.id > 0) ? fontInDam : fontMacDinh;
    Vector2 size = MeasureTextEx(useFont, text, fontSize, 1.0f);
    Vector2 pos = { rect.x + (rect.width - size.x) / 2.0f, rect.y + (rect.height - size.y) / 2.0f };
    DrawTextEx(useFont, text, pos, fontSize, 1.0f, fg);

    bool clicked = hovered && IsMouseClickAvailable(MOUSE_BUTTON_LEFT);
    if (clicked) {
        ConsumeMouseClick(MOUSE_BUTTON_LEFT);
    }
    return clicked;
}

// Hop thoai thong bao va xac nhan
inline void GuiNativeDialogOverlay(int screenW, int screenH) {
    if (!hopThoaiXacNhan.active) {
        hopThoaiDangMo = false;
        return;
    }
    hopThoaiDangMo = true;
    NativeDialogInputScope dialogScope;

    if (hopThoaiXacNhan.waitingMouseRelease) {
        if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            hopThoaiXacNhan.waitingMouseRelease = false;
        }
    }

    bool allowInteraction = !hopThoaiXacNhan.openedThisFrame && !hopThoaiXacNhan.waitingMouseRelease && (hopThoaiXacNhan.animProgress >= 0.5f);
    hopThoaiXacNhan.openedThisFrame = false;

    // Phong chu va tu dong xuong dong
    Font fBold = (fontInDam.texture.id > 0) ? fontInDam : fontMacDinh;
    Font fReg  = (fontMacDinh.texture.id > 0) ? fontMacDinh : fontInDam;

    float boxW = 550.0f;
    if (boxW > (float)screenW - 32.0f) boxW = (float)screenW - 32.0f;

    float maxTextW = boxW - 56.0f;
    DialogWrappedText wrapped = wrapDialogMessage(hopThoaiXacNhan.message, fReg, 14.0f, maxTextW);

    float bodyTextH = 0.0f;
    for (int i = 0; i < wrapped.count; ++i) {
        if (wrapped.lines[i][0] == '\0') bodyTextH += 10.0f;
        else bodyTextH += 22.0f;
    }
    if (bodyTextH < 44.0f) bodyTextH = 44.0f;

    float headerH = 64.0f;
    float footerH = 56.0f;
    float boxH = headerH + bodyTextH + footerH + 10.0f;
    if (boxH < 180.0f) boxH = 180.0f;
    if (boxH > (float)screenH - 40.0f) boxH = (float)screenH - 40.0f;

    // Hieu ung chuyen dong xuat hien
    float dt = GetFrameTime();
    if (dt <= 0.0f || dt > 0.1f) dt = 0.016f;
    hopThoaiXacNhan.animProgress = cheDoGiamChuyenDong ? 1.0f : timMin(1.0f, hopThoaiXacNhan.animProgress + dt * 14.0f);
    float animOffset = cheDoGiamChuyenDong ? 0.0f : ((1.0f - hopThoaiXacNhan.animProgress) * -8.0f);

    float boxX = ((float)screenW - boxW) / 2.0f;
    float boxY = ((float)screenH - boxH) / 2.0f + animOffset;
    Rectangle boxRect = { boxX, boxY, boxW, boxH };

    // Man mo nen (Backdrop)
    unsigned char bgAlpha = (unsigned char)(cheDoGiaoDienSang ? (115.0f * hopThoaiXacNhan.animProgress) : (180.0f * hopThoaiXacNhan.animProgress));
    Color backdropCol = cheDoGiaoDienSang ? Color{ 15, 23, 42, bgAlpha } : Color{ 8, 10, 18, bgAlpha };
    DrawRectangle(0, 0, screenW, screenH, backdropCol);

    // Do bong
    for (int s = 0; s < 5; ++s) {
        float spread = (float)(5 - s) * 3.5f;
        float offsetY = (float)(s + 1) * 3.0f;
        unsigned char shadowAlpha = (unsigned char)((cheDoGiaoDienSang ? (6 + s * 5) : (9 + s * 7)) * hopThoaiXacNhan.animProgress);
        DrawRectangleRounded(
            { boxX - spread, boxY - spread + offsetY, boxW + spread * 2.0f, boxH + spread * 2.0f },
            0.07f, 8, Color{ 0, 0, 0, shadowAlpha }
        );
    }

    // Than hop thoai va duong vien
    Color cardBg = cheDoGiaoDienSang ? Color{ 255, 255, 255, 255 } : Color{ 30, 31, 48, 255 };
    DrawRectangleRounded(boxRect, 0.07f, 8, cardBg);
    DrawRectangleRoundedLinesEx(boxRect, 0.07f, 8, 1.2f, C_PANEL_BORDER);

    // Mau sac diem nhan theo phan loai thong bao
    Color headerAccent = C_PRIMARY;
    const char* defaultTitle = layTieuDeMacDinh(hopThoaiXacNhan.type);

    if (hopThoaiXacNhan.isConfirm) {
        headerAccent = (hopThoaiXacNhan.type == POPUP_ERROR) ? C_DANGER : Color{ 245, 158, 11, 255 };
        defaultTitle = "Xác Nhận Hành Động";
    } else if (hopThoaiXacNhan.type == POPUP_SUCCESS) {
        headerAccent = C_SUCCESS;
    } else if (hopThoaiXacNhan.type == POPUP_ERROR) {
        headerAccent = C_DANGER;
    } else if (hopThoaiXacNhan.type == POPUP_WARNING) {
        headerAccent = Color{ 245, 158, 11, 255 };
    }

    // Bieu tuong trang thai
    Vector2 badgeCenter = { boxX + 46.0f, boxY + 36.0f };
    Color badgeBg = headerAccent;
    badgeBg.a = cheDoGiaoDienSang ? 30 : 38;
    DrawCircleV(badgeCenter, 19.0f, badgeBg);
    Color badgeRing = headerAccent;
    badgeRing.a = cheDoGiaoDienSang ? 75 : 85;
    DrawRing(badgeCenter, 18.0f, 19.0f, 0, 360, 36, badgeRing);
    veIconThongBao(badgeCenter, hopThoaiXacNhan.type, headerAccent);

    // Tieu de hop thoai
    float titleX = boxX + 78.0f;
    const char* displayTitle = (hopThoaiXacNhan.title[0] != '\0') ? hopThoaiXacNhan.title : defaultTitle;
    DrawTextEx(fBold, displayTitle, { titleX, boxY + 27.5f }, 17.5f, 1.0f, C_TEXT);

    // Nut dong [✕]
    Rectangle closeBtnRect = { boxX + boxW - 40.0f, boxY + 16.0f, 26.0f, 26.0f };
    Vector2 mousePos = GetMousePosition();
    bool hoveredClose = CheckCollisionPointRec(mousePos, closeBtnRect);
    if (hoveredClose) {
        Color closeBg = cheDoGiaoDienSang ? Color{ 226, 232, 240, 200 } : Color{ 48, 52, 72, 200 };
        DrawRectangleRounded(closeBtnRect, 0.35f, 4, closeBg);
    }
    Vector2 cMid = { closeBtnRect.x + 13.0f, closeBtnRect.y + 13.0f };
    Color xColor = hoveredClose ? C_TEXT : C_MUTED;
    float xSz = 4.5f;
    DrawLineEx({ cMid.x - xSz, cMid.y - xSz }, { cMid.x + xSz, cMid.y + xSz }, 1.8f, xColor);
    DrawLineEx({ cMid.x + xSz, cMid.y - xSz }, { cMid.x - xSz, cMid.y + xSz }, 1.8f, xColor);
    bool clickedClose = allowInteraction && hoveredClose && IsMouseClickAvailable(MOUSE_BUTTON_LEFT);
    if (clickedClose) {
        ConsumeMouseClick(MOUSE_BUTTON_LEFT);
    }

    // Duong ngan cach Header - Body
    DrawLine((int)boxX + 24, (int)boxY + 62, (int)(boxX + boxW) - 24, (int)boxY + 62, C_PANEL_BORDER);

    // Noi dung chi tiet thong bao
    float curMsgY = boxY + 76.0f;
    Color textColor = cheDoGiaoDienSang ? Color{ 51, 65, 85, 255 } : Color{ 220, 228, 245, 255 };

    for (int i = 0; i < wrapped.count; ++i) {
        const char* ltext = wrapped.lines[i];
        if (ltext[0] == '\0') {
            curMsgY += 10.0f;
            continue;
        }

        const char* prefixes[] = { "Nguyên nhân:", "Quy định:", "Lưu ý:", "Ghi chú:" };
        int matchIdx = -1;
        for (int p = 0; p < 4; ++p) {
            int plen = (int)strlen(prefixes[p]);
            if (strncmp(ltext, prefixes[p], plen) == 0) {
                matchIdx = p;
                break;
            }
        }

        if (matchIdx >= 0) {
            const char* pref = prefixes[matchIdx];
            DrawTextEx(fBold, pref, { boxX + 26.0f, curMsgY }, 14.0f, 1.0f, headerAccent);
            float pW = MeasureTextEx(fBold, pref, 14.0f, 1.0f).x;
            const char* rest = ltext + strlen(pref);
            while (*rest == ' ') rest++;
            DrawTextEx(fReg, rest, { boxX + 26.0f + pW + 6.0f, curMsgY }, 14.0f, 1.0f, textColor);
        } else {
            DrawTextEx(fReg, ltext, { boxX + 26.0f, curMsgY }, 14.0f, 1.0f, textColor);
        }
        curMsgY += 22.0f;
    }

    // Cac nut thao tac o footer
    float footerY = boxY + boxH - footerH;
    DrawLine((int)boxX + 24, (int)footerY, (int)(boxX + boxW) - 24, (int)footerY, C_PANEL_BORDER);

    float btnH = 34.0f;
    float btnY = footerY + (footerH - btnH) / 2.0f;

    bool clickedCancel = false;
    bool clickedConfirm = false;
    bool clickedOk = false;

    if (hopThoaiXacNhan.isConfirm) {
        float btnW = 120.0f;
        Rectangle cancelRect = { boxX + boxW - 24.0f - btnW * 2.0f - 12.0f, btnY, btnW, btnH };
        Rectangle confirmRect = { boxX + boxW - 24.0f - btnW, btnY, btnW, btnH };

        Color cancelBg = cheDoGiaoDienSang ? Color{ 241, 245, 249, 255 } : C_PANEL_ALT;
        Color cancelFg = cheDoGiaoDienSang ? Color{ 51, 65, 85, 255 } : C_TEXT;
        Color cancelBorder = cheDoGiaoDienSang ? Color{ 203, 213, 225, 255 } : C_PANEL_BORDER;

        clickedCancel = GuiDialogButton(cancelRect, hopThoaiXacNhan.cancelLabel, cancelBg, cancelFg, cancelBorder, 13.5f, true, 0.35f);
        clickedConfirm = GuiDialogButton(confirmRect, hopThoaiXacNhan.okLabel, headerAccent, Color{ 255, 255, 255, 255 }, Color{ 0, 0, 0, 0 }, 13.5f, true, 0.35f);
    } else {
        const char* okBtnText = hopThoaiXacNhan.okLabel;
        if (strcmp(okBtnText, "Đồng Ý") == 0) {
            if (hopThoaiXacNhan.type == POPUP_ERROR || hopThoaiXacNhan.type == POPUP_WARNING) {
                okBtnText = "Đã Hiểu";
            }
        }

        float btnW = 120.0f;
        Rectangle okRect = { boxX + boxW - 24.0f - btnW, btnY, btnW, btnH };
        clickedOk = GuiDialogButton(okRect, okBtnText, headerAccent, Color{ 255, 255, 255, 255 }, Color{ 0, 0, 0, 0 }, 13.5f, true, 0.35f);
    }

    // Xu ly tuong tac chuot va phim tat
    bool clickedOutside = allowInteraction && IsMouseClickAvailable(MOUSE_BUTTON_LEFT) && !CheckCollisionPointRec(mousePos, boxRect);
    if (clickedOutside) {
        ConsumeMouseClick(MOUSE_BUTTON_LEFT);
    }

    if (allowInteraction) {
        if (hopThoaiXacNhan.isConfirm) {
            if (clickedCancel || clickedClose || IsKeyPressed(KEY_ESCAPE)) {
                hopThoaiXacNhan.active = false;
                hopThoaiDangMo = false;
                hopThoaiDongTrongKhungNay = true;
                resetConfirmState();
                ConsumeMouseClick(MOUSE_BUTTON_LEFT);
            } else if (clickedConfirm || IsEnterPressed()) {
                hopThoaiXacNhan.active = false;
                hopThoaiDangMo = false;
                hopThoaiDongTrongKhungNay = true;
                ConsumeMouseClick(MOUSE_BUTTON_LEFT);
                thucHienHanhDongXacNhan();
            }
        } else {
            if (clickedOk || clickedClose || clickedOutside || IsEnterPressed() || IsKeyPressed(KEY_ESCAPE)) {
                hopThoaiXacNhan.active = false;
                hopThoaiDangMo = false;
                hopThoaiDongTrongKhungNay = true;
                resetConfirmState();
                ConsumeMouseClick(MOUSE_BUTTON_LEFT);
            }
        }
    }
}

// ============================================================================
// TOAST OVERLAY (Thong bao noi)
// ============================================================================
inline void RenderToastOverlay(int screenW, [[maybe_unused]] int screenH) {
    if (!thongBaoToast.active) return;

    float dt = GetFrameTime();
    if (dt <= 0.0f || dt > 0.1f) dt = 0.016f;
    thongBaoToast.timer -= dt;
    if (thongBaoToast.timer <= 0.0f) {
        thongBaoToast.active = false;
        return;
    }

    float elapsed = thongBaoToast.maxDuration - thongBaoToast.timer;
    float inP = timMin(1.0f, elapsed / 0.22f);
    float outP = timMin(1.0f, thongBaoToast.timer / 0.30f);
    float alphaP = inP * outP;
    if (alphaP <= 0.01f) return;

    float slideY = cheDoGiamChuyenDong ? 0.0f : ((1.0f - inP) * -14.0f);

    Font fBold = (fontInDam.texture.id > 0) ? fontInDam : fontMacDinh;
    Vector2 tSz = MeasureTextEx(fBold, thongBaoToast.message, 13.5f, 1.0f);

    float dotRadius = 4.0f;
    float dotGap = 8.0f;
    float padH = 18.0f;
    float toastW = tSz.x + dotRadius * 2.0f + dotGap + padH * 2.0f;
    if (toastW < 220.0f) toastW = 220.0f;
    if (toastW > (float)screenW - 40.0f) toastW = (float)screenW - 40.0f;

    float toastH = 38.0f;
    float toastX = (float)SIDEBAR_W + ((float)screenW - (float)SIDEBAR_W - toastW) / 2.0f;
    float toastY = 66.0f + slideY;
    Rectangle tRect = { toastX, toastY, toastW, toastH };

    Color accentCol;
    switch (thongBaoToast.type) {
        case POPUP_SUCCESS: accentCol = C_SUCCESS; break;
        case POPUP_ERROR:   accentCol = C_DANGER; break;
        case POPUP_WARNING: accentCol = C_WARNING; break;
        default:
        case POPUP_INFO:    accentCol = C_PRIMARY; break;
    }

    // Do bong toast
    for (int s = 0; s < 3; ++s) {
        float spread = (float)(3 - s) * 2.5f;
        float offsetY = (float)(s + 1) * 2.0f;
        unsigned char sAlpha = (unsigned char)((cheDoGiaoDienSang ? (8 + s * 6) : (14 + s * 8)) * alphaP);
        DrawRectangleRounded(
            { tRect.x - spread, tRect.y - spread + offsetY, tRect.width + spread * 2.0f, tRect.height + spread * 2.0f },
            0.35f, 6, Color{ 0, 0, 0, sAlpha }
        );
    }

    Color bg = cheDoGiaoDienSang ? Color{ 255, 255, 255, (unsigned char)(255 * alphaP) }
                                 : Color{ 32, 34, 52, (unsigned char)(245 * alphaP) };
    Color border = ColorAlpha(accentCol, 0.45f * alphaP);

    DrawRectangleRounded(tRect, 0.35f, 6, bg);
    DrawRectangleRoundedLinesEx(tRect, 0.35f, 6, 1.2f, border);

    // Diem cham trang thai (Anchor Dot)
    float dotX = tRect.x + padH + dotRadius;
    float dotY = tRect.y + tRect.height / 2.0f;
    Color dotCol = ColorAlpha(accentCol, alphaP);
    DrawCircleV({ dotX, dotY }, dotRadius, dotCol);

    // Vong vien quanh cham trang thai
    Color dotRing = ColorAlpha(accentCol, 0.35f * alphaP);
    DrawCircleLines((int)dotX, (int)dotY, dotRadius + 2.0f, dotRing);

    // Van ban thong bao
    float textX = dotX + dotRadius + dotGap;
    float textY = tRect.y + (tRect.height - tSz.y) / 2.0f;
    Color textCol = ColorAlpha(C_TEXT, alphaP);
    DrawTextEx(fBold, thongBaoToast.message, { textX, textY }, 13.5f, 1.0f, textCol);

    // Click vao toast de dong ngay lap tuc
    Vector2 mousePos = GetMousePosition();
    if (CheckCollisionPointRec(mousePos, tRect) && IsMouseClickAvailable(MOUSE_BUTTON_LEFT)) {
        ConsumeMouseClick(MOUSE_BUTTON_LEFT);
        thongBaoToast.active = false;
    }
}

#endif // UI_WIDGETS_H
