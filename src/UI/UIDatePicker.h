#pragma once
#ifndef UI_DATEPICKER_H
#define UI_DATEPICKER_H

#include "raylib.h"
#include "UIConfig.h"
#include "UIWidgets.h"
#include "../Library/DateTime.h"

#include <cstdio>
#include <cstring>
#include <ctime>

// ============================================================================
// File: UIDatePicker.h - Hop thoai chon ngay thang truc quan (DatePicker)
// ============================================================================

inline void OpenDatePicker(char* boDemNgayDich, Rectangle btnRect) {
    if (g_datePicker.active && g_datePicker.targetBuffer == boDemNgayDich) {
        g_datePicker.active = false;
        return;
    }
    g_datePicker.active = true;
    g_datePicker.openedThisFrame = true;
    ConsumeMouseClick();
    g_datePicker.targetBuffer = boDemNgayDich;
    g_datePicker.anchorBtnRect = btnRect;
    Date ngayHienTai = layNgayHienTai();
    Date d;
    if (docNgayTuChuoi(boDemNgayDich, d)) {
        if (soSanhNgay(d, ngayHienTai) > 0) {
            d = ngayHienTai;
            dinhDangNgay(ngayHienTai, boDemNgayDich, 20);
        }
        g_datePicker.viewMonth = d.thang;
        g_datePicker.viewYear = d.nam;
    } else {
        g_datePicker.viewMonth = ngayHienTai.thang;
        g_datePicker.viewYear = ngayHienTai.nam;
    }
    if (g_datePicker.viewYear > ngayHienTai.nam ||
        (g_datePicker.viewYear == ngayHienTai.nam && g_datePicker.viewMonth > ngayHienTai.thang)) {
        g_datePicker.viewMonth = ngayHienTai.thang;
        g_datePicker.viewYear = ngayHienTai.nam;
    }

    float chieuRongHopThoai = 312.0f;
    float chieuCaoHopThoai = 368.0f;

    // Can giua hop thoai theo chieu ngang (X) so voi nut "Lich"
    float tamXNutBam = btnRect.x + btnRect.width / 2.0f;
    float toaDoXHopThoai = tamXNutBam - chieuRongHopThoai / 2.0f;

    float screenW = (float)GetScreenWidth();
    if (screenW < 800.0f) screenW = (float)SCREEN_W;
    if (toaDoXHopThoai < 12.0f) toaDoXHopThoai = 12.0f;
    if (toaDoXHopThoai + chieuRongHopThoai > screenW - 12.0f) {
        toaDoXHopThoai = screenW - chieuRongHopThoai - 12.0f;
    }

    // Uu tien hien thi ngay phia tren nut "Lich", cach nut 8px
    float toaDoYHopThoai = btnRect.y - chieuCaoHopThoai - 8.0f;
    // Neu phia tren vuot qua khung header thi hien thi xuong phia duoi nut
    if (toaDoYHopThoai < 65.0f) {
        toaDoYHopThoai = btnRect.y + btnRect.height + 8.0f;
    }

    g_datePicker.anchorPos = { toaDoXHopThoai, toaDoYHopThoai };
}

inline void GuiDatePickerOverlay() {
    if (!g_datePicker.active || g_datePicker.targetBuffer == nullptr) return;
    ModalInputScope modalInputScope;

    Date curToday = layNgayHienTai();

    float pX = g_datePicker.anchorPos.x;
    float pY = g_datePicker.anchorPos.y;
    float pW = 312.0f;
    float pH = 368.0f;
    Rectangle panel = { pX, pY, pW, pH };

    Vector2 mousePos = GetMousePosition();

    if (g_datePicker.openedThisFrame) {
        g_datePicker.openedThisFrame = false;
    } else {
        if (IsKeyPressed(KEY_ESCAPE) ||
            (IsMouseClickAvailable(MOUSE_BUTTON_LEFT) &&
             !CheckCollisionPointRec(mousePos, panel) &&
             !CheckCollisionPointRec(mousePos, g_datePicker.anchorBtnRect))) {
            g_datePicker.active = false;
            ConsumeMouseClick(MOUSE_BUTTON_LEFT);
            return;
        }
    }

    // Do bong va khung DatePicker
    for (int s = 0; s < 4; ++s) {
        float spread = (float)(4 - s) * 3.0f;
        float offsetY = (float)(s + 1) * 2.5f;
        unsigned char shadowAlpha = (unsigned char)(g_lightTheme ? (7 + s * 6) : (10 + s * 8));
        DrawRectangleRounded(
            { pX - spread, pY - spread + offsetY, pW + spread * 2.0f, pH + spread * 2.0f },
            0.06f, 8, Color{ 0, 0, 0, shadowAlpha }
        );
    }
    Color dpBg = g_lightTheme ? Color{ 255, 255, 255, 255 } : Color{ 30, 31, 48, 255 };
    DrawRectangleRounded(panel, 0.05f, 6, dpBg);
    DrawRectangleRoundedLinesEx(panel, 0.05f, 6, 1.2f, C_PANEL_BORDER);

    // ========================================================================
    // HANG 1: DIEU HUONG NAM
    // ========================================================================
    if (GuiButton({ pX + 12.0f, pY + 10.0f, 34.0f, 28.0f }, "<", C_PANEL, C_TEXT, 13, true, 0.35f)) {
        g_datePicker.viewYear--;
    }

    char yearStr[32];
    snprintf(yearStr, sizeof(yearStr), "Năm %d", g_datePicker.viewYear);
    Vector2 ySize = MeasureTextEx(g_fontBold, yearStr, 15.0f, 1.0f);
    DrawTextEx(g_fontBold, yearStr, { pX + (pW - ySize.x) / 2.0f, pY + 15.0f }, 15.0f, 1.0f, C_PRIMARY_HOVER);

    bool nextYearDisabled = (g_datePicker.viewYear >= curToday.nam);
    if (GuiButton({ pX + pW - 46.0f, pY + 10.0f, 34.0f, 28.0f }, ">", C_PANEL, C_TEXT, 13, true, 0.35f, nextYearDisabled)) {
        g_datePicker.viewYear++;
        if (g_datePicker.viewYear == curToday.nam && g_datePicker.viewMonth > curToday.thang) {
            g_datePicker.viewMonth = curToday.thang;
        }
    }

    // ========================================================================
    // HANG 2: DIEU HUONG THANG
    // ========================================================================
    if (GuiButton({ pX + 12.0f, pY + 44.0f, 34.0f, 28.0f }, "<", C_PANEL, C_TEXT, 13, true, 0.35f)) {
        g_datePicker.viewMonth--;
        if (g_datePicker.viewMonth < 1) {
            g_datePicker.viewMonth = 12;
            g_datePicker.viewYear--;
        }
    }

    char monthStr[32];
    snprintf(monthStr, sizeof(monthStr), "Tháng %02d", g_datePicker.viewMonth);
    Vector2 mSize = MeasureTextEx(g_fontBold, monthStr, 15.0f, 1.0f);
    DrawTextEx(g_fontBold, monthStr, { pX + (pW - mSize.x) / 2.0f, pY + 49.0f }, 15.0f, 1.0f, C_TEXT);

    bool nextMonthDisabled = (g_datePicker.viewYear > curToday.nam) ||
                             (g_datePicker.viewYear == curToday.nam && g_datePicker.viewMonth >= curToday.thang);
    if (GuiButton({ pX + pW - 46.0f, pY + 44.0f, 34.0f, 28.0f }, ">", C_PANEL, C_TEXT, 13, true, 0.35f, nextMonthDisabled)) {
        g_datePicker.viewMonth++;
        if (g_datePicker.viewMonth > 12) {
            g_datePicker.viewMonth = 1;
            g_datePicker.viewYear++;
        }
        if (g_datePicker.viewYear == curToday.nam && g_datePicker.viewMonth > curToday.thang) {
            g_datePicker.viewMonth = curToday.thang;
        }
    }

    // Duong ke ngan cach
    DrawLine((int)(pX + 12.0f), (int)(pY + 79.0f), (int)(pX + pW - 12.0f), (int)(pY + 79.0f), C_PANEL_BORDER);

    // ========================================================================
    // HANG 3: TIEU DE THU TRONG TUAN
    // ========================================================================
    const char* const dayHeaders[7] = { "T2", "T3", "T4", "T5", "T6", "T7", "CN" };
    float colW = (pW - 24.0f) / 7.0f;
    float dayHeaderY = pY + 86.0f;
    for (int c = 0; c < 7; ++c) {
        float hX = pX + 12.0f + c * colW;
        Vector2 hSize = MeasureTextEx(g_fontBold, dayHeaders[c], 13.5f, 1.0f);
        Color hCol;
        if (c == 6) {
            hCol = g_lightTheme ? Color{ 220, 38, 38, 255 } : Color{ 248, 113, 113, 255 }; // Chu nhat (CN)
        } else if (c == 5) {
            hCol = C_WARNING; // Thu 7 (T7)
        } else {
            hCol = C_TEXT;    // Thu 2 - Thu 6
        }
        DrawTextEx(g_fontBold, dayHeaders[c], { hX + (colW - hSize.x) / 2.0f, dayHeaderY }, 13.5f, 1.0f, hCol);
    }

    // ========================================================================
    // HANG 4: LUOI CHON NGAY
    // ========================================================================
    struct tm t = {};
    t.tm_mday = 1;
    t.tm_mon = g_datePicker.viewMonth - 1;
    t.tm_year = g_datePicker.viewYear - 1900;
    mktime(&t);
    int firstWday = (t.tm_wday + 6) % 7;
    int daysInMonth = soNgayTrongThang(g_datePicker.viewMonth, g_datePicker.viewYear);

    Date selDate;
    bool hasSel = docNgayTuChuoi(g_datePicker.targetBuffer, selDate);

    float gridStartY = pY + 110.0f;
    float rowH = 32.0f;
    float rowGap = 3.0f;

    for (int d = 1; d <= daysInMonth; ++d) {
        int cellIdx = firstWday + (d - 1);
        int col = cellIdx % 7;
        int row = cellIdx / 7;

        float cX = pX + 12.0f + col * colW;
        float cY = gridStartY + row * (rowH + rowGap);
        Rectangle cellRect = { cX + 1.5f, cY, colW - 3.0f, rowH };

        Date cellDate(d, g_datePicker.viewMonth, g_datePicker.viewYear);
        bool isFuture = (soSanhNgay(cellDate, curToday) > 0);
        bool cellHovered = !isFuture && CheckCollisionPointRec(mousePos, cellRect);
        bool isSelected = (hasSel && selDate.ngay == d && selDate.thang == g_datePicker.viewMonth && selDate.nam == g_datePicker.viewYear);

        Color cellBg;
        Color cellFg;
        if (isFuture) {
            cellBg = ColorAlpha(C_PANEL_ALT, 0.5f);
            cellFg = C_MUTED;
        } else if (isSelected) {
            cellBg = C_PRIMARY;
            cellFg = WHITE;
        } else if (cellHovered) {
            cellBg = C_SELECTED_BG;
            cellFg = (col == 6) ? (g_lightTheme ? Color{ 220, 38, 38, 255 } : Color{ 248, 113, 113, 255 }) : C_PRIMARY;
        } else {
            cellBg = g_lightTheme ? Color{ 248, 250, 252, 255 } : C_PANEL;
            if (col == 6) {
                cellFg = g_lightTheme ? Color{ 220, 38, 38, 255 } : Color{ 248, 113, 113, 255 }; // Chu nhat
            } else {
                cellFg = C_TEXT;
            }
        }

        DrawRectangleRounded(cellRect, 0.25f, 6, cellBg);
        if (isSelected) {
            DrawRectangleRoundedLinesEx(cellRect, 0.25f, 6, 1.5f, C_PRIMARY_HOVER);
        } else if (cellHovered) {
            DrawRectangleRoundedLinesEx(cellRect, 0.25f, 6, 1.0f, C_PRIMARY);
        } else if (g_lightTheme) {
            DrawRectangleRoundedLinesEx(cellRect, 0.25f, 6, 1.0f, Color{ 235, 239, 245, 255 });
        }

        char dStr[16];
        snprintf(dStr, sizeof(dStr), "%d", d);
        Vector2 dSize = MeasureTextEx(g_fontBold, dStr, 14.0f, 1.0f);
        DrawTextEx(g_fontBold, dStr,
                   { cellRect.x + (cellRect.width - dSize.x) / 2.0f, cellRect.y + (cellRect.height - dSize.y) / 2.0f },
                   14.0f, 1.0f, cellFg);

        if (!isFuture && cellHovered && IsMouseClickAvailable(MOUSE_BUTTON_LEFT)) {
            snprintf(g_datePicker.targetBuffer, 20, "%02d/%02d/%04d", d, g_datePicker.viewMonth, g_datePicker.viewYear);
            g_datePicker.active = false;
            ConsumeMouseClick(MOUSE_BUTTON_LEFT);
        }
    }

    // ========================================================================
    // HANG 5: NUT CHON NHANH "HOM NAY"
    // ========================================================================
    char todayStr[32];
    snprintf(todayStr, sizeof(todayStr), "Hôm nay: %02d/%02d/%04d", curToday.ngay, curToday.thang, curToday.nam);
    float todayY = pY + pH - 38.0f;
    if (GuiButton({ pX + 12.0f, todayY, pW - 24.0f, 28.0f }, todayStr, C_PANEL_ALT, C_PRIMARY, 13.0f, true, 0.35f)) {
        snprintf(g_datePicker.targetBuffer, 20, "%02d/%02d/%04d", curToday.ngay, curToday.thang, curToday.nam);
        g_datePicker.active = false;
        ConsumeMouseClick(MOUSE_BUTTON_LEFT);
    }
}

#endif // UI_DATEPICKER_H
