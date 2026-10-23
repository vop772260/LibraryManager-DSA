#pragma once
#ifndef UI_TAB_OVERVIEW_H
#define UI_TAB_OVERVIEW_H

#include "raylib.h"
#include "UIConfig.h"
#include "UIWidgets.h"
#include "UIState.h"
#include "../DocGia/DocGia.h"
#include "../DauSach/DauSach.h"
#include "../MuonTra/MuonTra.h"

#include <cstdio>
#include <cstring>
#include <ctime>
#include <algorithm>

// ============================================================================
// File: UITabOverview.h - Giao dien tong quan hoat dong va bao cao thong ke
// ============================================================================

inline void renderTabOverview(TreeDocGia& rootDocGia, DanhSachDauSach& dsDauSach, StateOverview& stOV, Rectangle panelRect, int screenW, int screenH) {
    GuiPanel(panelRect, "TỔNG QUAN HOẠT ĐỘNG THƯ VIỆN & BÁO CÁO");

    // Lay thoi gian thuc gom ngay va gio chi tiet den tung giay
    Date curDate = layNgayHienTai();
    std::time_t rawtime;
    std::time(&rawtime);
    struct tm* tInfo = std::localtime(&rawtime);
    char curDateTimeStr[64];
    std::strftime(curDateTimeStr, sizeof(curDateTimeStr), "%d/%m/%Y  |  %H:%M:%S", tInfo);

    char topSub[100];
    snprintf(topSub, sizeof(topSub), "Hôm nay: %s", curDateTimeStr);
    Vector2 topSubSz = MeasureTextEx(g_fontBold, topSub, 13.5f, 1.0f);
    DrawTextEx(g_fontBold, topSub, { panelRect.x + panelRect.width - topSubSz.x - 20.0f, panelRect.y + 15.0f }, 13.5f, 1.0f, C_TEXT);

    // 1. Thong ke doc gia & muon tra (static de tranh tran stack tren Windows/Wine)
    static DanhSachDocGiaTam dsTamDG;
    dsTamDG.n = 0;
    chuyenCaySangDanhSachTam(rootDocGia, &dsTamDG);
    int tongDocGia = dsTamDG.n;
    int theHoatDong = 0;
    int theBiKhoa = 0;
    int docGiaDangMuon = 0;
    int tongSoSachDangMuon = 0;

    for (int i = 0; i < dsTamDG.n; ++i) {
        if (dsTamDG.nodes[i]->trangThai == 1) theHoatDong++;
        else theBiKhoa++;

        int dangMuonCuaDG = demSachDangMuon(dsTamDG.nodes[i]->dsMuonTra);
        if (dangMuonCuaDG > 0) docGiaDangMuon++;
        tongSoSachDangMuon += dangMuonCuaDG;
    }

    // 2. Thong ke dau sach & ban sao
    int tongDauSach = dsDauSach.n;
    int tongBanSao = 0;
    int banSaoChoMuonDuoc = 0;
    for (int i = 0; i < dsDauSach.n; ++i) {
        for (NodeDanhMucSach* pDMS = dsDauSach.nodes[i]->dms; pDMS != nullptr; pDMS = pDMS->pNext) {
            tongBanSao++;
            if (pDMS->data.trangThai == 0) banSaoChoMuonDuoc++;
        }
    }

    // 3. Danh sach muon qua han
    static DanhSachQuaHan dsQH;
    dsQH.n = 0;
    thuThapDocGiaQuaHan(rootDocGia, dsDauSach, curDate, dsQH);
    sapXepDocGiaQuaHanGiamDan(dsQH);

    // 4. Top 10 sach muon nhieu nhat
    static DanhSachThongKeSach tkTop;
    tkTop.n = 0;
    layTopLuotMuon(dsDauSach, tkTop);

    // ================================================================
    // CAC THE THONG KE KPI (4 STAT CARDS) - Dynamic Widths
    // ================================================================
    float cardY = panelRect.y + 54.0f;
    float cardH = 84.0f;
    float cardGap = 16.0f;
    float totalGap = cardGap * 3.0f + 40.0f;
    float singleCardW = (panelRect.width - totalGap) / 4.0f;
    float cardX[4];
    cardX[0] = panelRect.x + 20.0f;
    for (int k = 1; k < 4; ++k) cardX[k] = cardX[k - 1] + singleCardW + cardGap;

    struct StatCardInfo {
        const char* title;
        Color accent;
        char valStr[32];
        char subStr[64];
    };

    StatCardInfo cards[4];
    // The 1: Dau sach
    cards[0].title = "KHO ĐẦU SÁCH";
    cards[0].accent = C_PRIMARY;
    snprintf(cards[0].valStr, sizeof(cards[0].valStr), "%d đầu sách", tongDauSach);
    snprintf(cards[0].subStr, sizeof(cards[0].subStr), "%d bản sao (%d sẵn sàng)", tongBanSao, banSaoChoMuonDuoc);

    // The 2: Doc gia
    cards[1].title = "HỆ THỐNG ĐỘC GIẢ";
    cards[1].accent = C_SUCCESS;
    snprintf(cards[1].valStr, sizeof(cards[1].valStr), "%d độc giả", tongDocGia);
    snprintf(cards[1].subStr, sizeof(cards[1].subStr), "%d hoạt động | %d bị khóa", theHoatDong, theBiKhoa);

    // The 3: Dang muon
    cards[2].title = "SÁCH ĐANG MƯỢN";
    cards[2].accent = C_WARNING;
    snprintf(cards[2].valStr, sizeof(cards[2].valStr), "%d cuốn", tongSoSachDangMuon);
    snprintf(cards[2].subStr, sizeof(cards[2].subStr), "%d độc giả đang giữ", docGiaDangMuon);

    // The 4: Qua han
    cards[3].title = "CẢNH BÁO QUÁ HẠN";
    cards[3].accent = (dsQH.n > 0) ? C_DANGER : C_SUCCESS;
    snprintf(cards[3].valStr, sizeof(cards[3].valStr), "%d lượt quá hạn", dsQH.n);
    if (dsQH.n > 0) {
        snprintf(cards[3].subStr, sizeof(cards[3].subStr), "Quá hạn > 7 ngày, cần thu hồi!");
    } else {
        snprintf(cards[3].subStr, sizeof(cards[3].subStr), "Không có sách quá hạn");
    }

    for (int k = 0; k < 4; ++k) {
        Rectangle cRect = { cardX[k], cardY, singleCardW, cardH };
        DrawRectangleRounded(cRect, 0.12f, 6, C_PANEL_ALT);
        DrawRectangleRoundedLinesEx(cRect, 0.12f, 6, 1.0f, C_PANEL_BORDER);
        // Dai mau ben trai
        DrawRectangleRounded({ cRect.x + 3.0f, cRect.y + 10.0f, 4.0f, cRect.height - 20.0f }, 0.5f, 4, cards[k].accent);

        DrawTextEx(g_fontBold, cards[k].title, { cRect.x + 16.0f, cRect.y + 10.0f }, 13.0f, 1.0f, cards[k].accent);
        DrawTextEx(g_fontBold, cards[k].valStr, { cRect.x + 16.0f, cRect.y + 27.0f }, 21.0f, 1.0f, C_TEXT);
        DrawTextEx(g_fontBold, cards[k].subStr, { cRect.x + 16.0f, cRect.y + 57.0f }, 13.0f, 1.0f, (k == 3 && dsQH.n > 0) ? C_DANGER : C_TEXT);
    }

    // ================================================================
    // KHUNG DUAL SPLIT DASHBOARD (Responsive)
    // Cot Trai (53%): Top 10 Sach Muon Nhieu Nhat
    // Cot Phai (47%): Sach Qua Han Can Thu Hoi
    // ================================================================
    float splitY = cardY + cardH + 12.0f;
    float splitH = panelRect.height - (splitY - panelRect.y) - 14.0f;
    float splitGap = 16.0f;
    float leftW = (panelRect.width - 40.0f - splitGap) * 0.53f;
    float rightW = (panelRect.width - 40.0f - splitGap) * 0.47f;
    Rectangle leftRect  = { panelRect.x + 20.0f, splitY, leftW, splitH };
    Rectangle rightRect = { leftRect.x + leftW + splitGap, splitY, rightW, splitH };

    // ----------------------------------------------------------------
    // COT TRAI: TOP 10 SACH MUON NHIEU NHAT
    // ----------------------------------------------------------------
    DrawRectangleRounded(leftRect, 0.04f, 6, C_PANEL_ALT);
    DrawRectangleRoundedLinesEx(leftRect, 0.04f, 6, 1.0f, C_PANEL_BORDER);

    DrawTextEx(g_fontBold, "TOP 10 ĐẦU SÁCH MƯỢN NHIỀU NHẤT", { leftRect.x + 16.0f, leftRect.y + 11.0f }, 15.0f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "Xếp theo tổng lượt mượn", { leftRect.x + 16.0f, leftRect.y + 31.0f }, 13.5f, 1.0f, C_MUTED);

    float tLeftY = leftRect.y + 54.0f;
    DrawRectangleRounded({ leftRect.x + 10.0f, tLeftY, leftRect.width - 20.0f, 28.0f }, 0.20f, 6, C_SIDEBAR);
    DrawTextEx(g_fontBold, "Hạng", { leftRect.x + 16.0f, tLeftY + 6.0f }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "ISBN", { leftRect.x + 56.0f, tLeftY + 6.0f }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "Tên Sách", { leftRect.x + 170.0f, tLeftY + 6.0f }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "Thể Loại", { leftRect.x + leftRect.width - 180.0f, tLeftY + 6.0f }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "Lượt Mượn", { leftRect.x + leftRect.width - 90.0f, tLeftY + 6.0f }, 13.5f, 1.0f, C_TEXT);

    int topCount = std::min(10, tkTop.n);
    float topColTenW = (leftRect.width - 180.0f) - 170.0f - 10.0f;
    for (int i = 0; i < topCount; ++i) {
        float rY = tLeftY + 32.0f + i * 36.0f;
        Color bg = (i % 2 == 0) ? C_PANEL : C_PANEL_ALT;
        DrawRectangleRounded({ leftRect.x + 10.0f, rY, leftRect.width - 20.0f, 33.0f }, 0.18f, 6, bg);

        char buf[32];
        snprintf(buf, sizeof(buf), "#%d", i + 1);
        Color topCol = C_MUTED;
        if (i == 0) topCol = { 250, 204, 21, 255 };       // Vang Gold
        else if (i == 1) topCol = { 203, 213, 225, 255 };  // Bac Silver
        else if (i == 2) topCol = { 249, 115, 22, 255 };   // Dong Bronze
        DrawTextEx(g_fontBold, buf, { leftRect.x + 16.0f, rY + 8.0f }, 14, 1.0f, topCol);

        DrawTextEx(g_fontBold, tkTop.nodes[i].ISBN, { leftRect.x + 56.0f, rY + 8.0f }, 13.0f, 1.0f, C_TEXT);

        char shortTen[64];
        catNganChuoiUTF8(tkTop.nodes[i].tenSach, shortTen, sizeof(shortTen), g_fontBold, 13.5f, topColTenW);
        DrawTextEx(g_fontBold, shortTen, { leftRect.x + 170.0f, rY + 8.0f }, 13.5f, 1.0f, C_TEXT);

        char shortTL[48];
        catNganChuoiUTF8(tkTop.nodes[i].theLoai, shortTL, sizeof(shortTL), g_fontBold, 13.0f, 80.0f);
        DrawTextEx(g_fontBold, shortTL, { leftRect.x + leftRect.width - 180.0f, rY + 8.0f }, 13.0f, 1.0f, C_MUTED);

        snprintf(buf, sizeof(buf), "%d lượt", tkTop.nodes[i].soLuotMuon);
        DrawTextEx(g_fontBold, buf, { leftRect.x + leftRect.width - 90.0f, rY + 8.0f }, 13.5f, 1.0f, C_SUCCESS);
    }

    if (tkTop.n == 0) {
        DrawTextEx(g_fontReg, "Thư viện hiện chưa có lượt mượn nào.", { leftRect.x + 20.0f, tLeftY + 50.0f }, 14, 1.0f, C_MUTED);
    }

    // ----------------------------------------------------------------
    // COT PHAI: SACH QUA HAN CAN THU HOI
    // ----------------------------------------------------------------
    DrawRectangleRounded(rightRect, 0.04f, 6, C_PANEL_ALT);
    DrawRectangleRoundedLinesEx(rightRect, 0.04f, 6, 1.0f, C_PANEL_BORDER);

    DrawTextEx(g_fontBold, "SÁCH QUÁ HẠN CẦN THU HỒI", { rightRect.x + 14.0f, rightRect.y + 11.0f }, 15.0f, 1.0f, (dsQH.n > 0) ? C_WARNING : C_TEXT);
    DrawTextEx(g_fontBold, "Giảm dần theo số ngày quá hạn", { rightRect.x + 14.0f, rightRect.y + 31.0f }, 13.5f, 1.0f, C_MUTED);

    // Nut xem tat ca o goc phai tren
    char btnAllTxt[48];
    snprintf(btnAllTxt, sizeof(btnAllTxt), "Xem Tất Cả (%d) >", dsQH.n);
    Color btnAllBg = (dsQH.n > 0) ? C_PRIMARY : C_PANEL;
    if (!stOV.showFullOverdueModal) {
        if (GuiButton({ rightRect.x + rightRect.width - 146.0f, rightRect.y + 12.0f, 134.0f, 30.0f }, btnAllTxt, btnAllBg, C_TEXT, 12, true, 0.35f)) {
            stOV.showFullOverdueModal = true;
            stOV.overduePage = 0;
            g_modalInputLock = true;
        }
    }

    float tRightY = rightRect.y + 54.0f;
    DrawRectangleRounded({ rightRect.x + 10.0f, tRightY, rightRect.width - 20.0f, 28.0f }, 0.20f, 6, C_SIDEBAR);
    DrawTextEx(g_fontBold, "Mã Thẻ", { rightRect.x + 16.0f, tRightY + 6.0f }, 13.0f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "Họ Tên Độc Giả", { rightRect.x + 68.0f, tRightY + 6.0f }, 13.0f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "Mã Sách", { rightRect.x + rightRect.width - 245.0f, tRightY + 6.0f }, 13.0f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "Quá Hạn", { rightRect.x + rightRect.width - 90.0f, tRightY + 6.0f }, 13.0f, 1.0f, C_TEXT);

    int previewQHCount = std::min(9, dsQH.n);
    float qhTenW = (rightRect.width - 245.0f) - 68.0f - 8.0f;
    for (int i = 0; i < previewQHCount; ++i) {
        float rY = tRightY + 32.0f + i * 36.0f;
        Color bg = (i % 2 == 0) ? C_PANEL : C_PANEL_ALT;
        DrawRectangleRounded({ rightRect.x + 10.0f, rY, rightRect.width - 20.0f, 33.0f }, 0.18f, 6, bg);

        char buf[32];
        snprintf(buf, sizeof(buf), "%d", dsQH.nodes[i].maThe);
        DrawTextEx(g_fontBold, buf, { rightRect.x + 16.0f, rY + 8.0f }, 13.5f, 1.0f, C_TEXT);

        char shortHT[64];
        catNganChuoiUTF8(dsQH.nodes[i].hoTen, shortHT, sizeof(shortHT), g_fontBold, 13.0f, qhTenW);
        DrawTextEx(g_fontBold, shortHT, { rightRect.x + 68.0f, rY + 8.0f }, 13.0f, 1.0f, C_TEXT);

        DrawTextEx(g_fontBold, dsQH.nodes[i].maSach, { rightRect.x + rightRect.width - 245.0f, rY + 8.0f }, 13.0f, 1.0f, C_TEXT);

        snprintf(buf, sizeof(buf), "%d ngày", dsQH.nodes[i].soNgayQuaHan);
        DrawTextEx(g_fontBold, buf, { rightRect.x + rightRect.width - 90.0f, rY + 8.0f }, 13.5f, 1.0f, C_DANGER);
    }

    if (dsQH.n == 0) {
        DrawTextEx(g_fontBold, "Tuyệt vời!", { rightRect.x + 20.0f, tRightY + 45.0f }, 16, 1.0f, C_SUCCESS);
        DrawTextEx(g_fontBold, "Hiện không có độc giả nào mượn quá hạn.", { rightRect.x + 20.0f, tRightY + 75.0f }, 13.5f, 1.0f, C_TEXT);
    } else if (dsQH.n > 9) {
        char moreStr[64];
        snprintf(moreStr, sizeof(moreStr), "+ Còn %d lượt quá hạn khác...", dsQH.n - 9);
        DrawTextEx(g_fontBold, moreStr, { rightRect.x + 16.0f, tRightY + 32.0f + 9 * 36.0f + 6.0f }, 13.0f, 1.0f, C_TEXT);
    }

    // ====================================================================
    // DANH SACH DOC GIA MUON QUA HAN
    // ====================================================================
    if (stOV.showFullOverdueModal) {
        ModalInputScope modalInputScope;
        // Lop phu mo toan man hinh (phu hop kich thuoc cua so thuc te)
        DrawRectangle(0, 0, screenW, screenH, { 0, 0, 0, 215 });

        float mW = std::min(1080.0f, (float)screenW - 40.0f);
        float mH = std::min(660.0f, (float)screenH - 40.0f);
        float mX = (screenW - mW) / 2.0f;
        float mY = (screenH - mH) / 2.0f;
        Rectangle mRect = { mX, mY, mW, mH };

        DrawRectangleRounded(mRect, 0.03f, 6, C_PANEL);
        DrawRectangleRoundedLinesEx(mRect, 0.03f, 6, 2.0f, C_PRIMARY);

        // Tieu de Modal
        DrawTextEx(g_fontBold, "DANH SÁCH ĐỘC GIẢ MƯỢN SÁCH QUÁ HẠN (SẮP XẾP GIẢM DẦN)", { mX + 24.0f, mY + 16.0f }, 18, 1.0f, C_TEXT);
        char qhSub[128];
        snprintf(qhSub, sizeof(qhSub), "Quy định mượn tối đa: 7 ngày   |   Tổng cộng: %d lượt mượn quá hạn", dsQH.n);
        DrawTextEx(g_fontBold, qhSub, { mX + 24.0f, mY + 40.0f }, 13.5f, 1.0f, C_TEXT);

        DrawLine((int)mX, (int)mY + 64, (int)mX + (int)mW, (int)mY + 64, C_PANEL_BORDER);

        // Bang du lieu
        float tY = mY + 76.0f;
        DrawRectangleRounded({ mX + 18.0f, tY, mW - 36.0f, 32.0f }, 0.20f, 6, C_SIDEBAR);
        DrawTextEx(g_fontBold, "STT", { mX + 28.0f, tY + 7.0f }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(g_fontBold, "Mã Thẻ", { mX + 78.0f, tY + 7.0f }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(g_fontBold, "Họ & Tên Độc Giả", { mX + 158.0f, tY + 7.0f }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(g_fontBold, "Phái", { mX + 345.0f, tY + 7.0f }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(g_fontBold, "Mã Sách", { mX + 395.0f, tY + 7.0f }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(g_fontBold, "Tên Sách", { mX + 540.0f, tY + 7.0f }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(g_fontBold, "Ngày Mượn", { mX + mW - 220.0f, tY + 7.0f }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(g_fontBold, "Quá Hạn", { mX + mW - 110.0f, tY + 7.0f }, 13.5f, 1.0f, C_TEXT);

        int totalPages = (dsQH.n == 0) ? 1 : ((dsQH.n + stOV.overduePageSize - 1) / stOV.overduePageSize);
        if (stOV.overduePage >= totalPages) stOV.overduePage = totalPages - 1;
        if (stOV.overduePage < 0) stOV.overduePage = 0;

        // Phim Left / Right hoac PageUp / PageDown chuyen trang
        if (!g_contextMenu.open && (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_PAGE_UP))) {
            if (stOV.overduePage > 0) stOV.overduePage--;
        }
        if (!g_contextMenu.open && (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_PAGE_DOWN))) {
            if (stOV.overduePage < totalPages - 1) stOV.overduePage++;
        }

        int startIdx = stOV.overduePage * stOV.overduePageSize;
        int endIdx = std::min(startIdx + stOV.overduePageSize, dsQH.n);
        float overdueTenW = (mW - 230.0f) - 540.0f - 10.0f;

        for (int i = startIdx; i < endIdx; ++i) {
            float rY = tY + 38.0f + (i - startIdx) * 38.0f;
            Color bg = ((i - startIdx) % 2 == 0) ? C_PANEL_ALT : C_PANEL;
            DrawRectangleRounded({ mX + 18.0f, rY, mW - 36.0f, 35.0f }, 0.18f, 6, bg);

            char buf[32];
            snprintf(buf, sizeof(buf), "%d", i + 1);
            DrawTextEx(g_fontBold, buf, { mX + 28.0f, rY + 8.0f }, 13.5f, 1.0f, C_TEXT);

            snprintf(buf, sizeof(buf), "%d", dsQH.nodes[i].maThe);
            DrawTextEx(g_fontBold, buf, { mX + 78.0f, rY + 8.0f }, 13.5f, 1.0f, C_PRIMARY);

            DrawTextEx(g_fontBold, dsQH.nodes[i].hoTen, { mX + 158.0f, rY + 8.0f }, 13.5f, 1.0f, C_TEXT);
            DrawTextEx(g_fontBold, strcmp(dsQH.nodes[i].phai, "Nu") == 0 ? "Nữ" : "Nam", { mX + 345.0f, rY + 8.0f }, 13.5f, 1.0f, C_TEXT);
            DrawTextEx(g_fontBold, dsQH.nodes[i].maSach, { mX + 395.0f, rY + 8.0f }, 13.5f, 1.0f, C_TEXT);

            char shortTen[64];
            catNganChuoiUTF8(dsQH.nodes[i].tenSach, shortTen, sizeof(shortTen), g_fontBold, 13.5f, overdueTenW);
            DrawTextEx(g_fontBold, shortTen, { mX + 540.0f, rY + 8.0f }, 13.5f, 1.0f, C_TEXT);

            dinhDangNgay(dsQH.nodes[i].ngayMuon, buf, sizeof(buf));
            DrawTextEx(g_fontBold, buf, { mX + mW - 220.0f, rY + 8.0f }, 13.5f, 1.0f, C_TEXT);

            snprintf(buf, sizeof(buf), "%d ngày", dsQH.nodes[i].soNgayQuaHan);
            DrawTextEx(g_fontBold, buf, { mX + mW - 110.0f, rY + 8.0f }, 13, 1.0f, C_DANGER);
        }

        if (dsQH.n == 0) {
            DrawTextEx(g_fontBold, "Hiện không có độc giả nào mượn sách quá hạn.", { mX + 30.0f, tY + 60.0f }, 15.0f, 1.0f, C_SUCCESS);
        }

        // Phan trang & Dieu huong o footer
        char pStr[64];
        snprintf(pStr, sizeof(pStr), "Trang %d / %d (Tổng cộng: %d lượt quá hạn)", stOV.overduePage + 1, totalPages, dsQH.n);
        DrawTextEx(g_fontBold, pStr, { mX + (mW - 280.0f) / 2.0f, mY + mH - 42.0f }, 14.0f, 1.0f, C_TEXT);

        bool prevDisabled = (stOV.overduePage <= 0);
        bool nextDisabled = (stOV.overduePage >= totalPages - 1);

        if (GuiButton({ mX + 24.0f, mY + mH - 48.0f, 110.0f, 34.0f }, "< Trước", C_PANEL_ALT, C_TEXT, 13, false, 0.35f, prevDisabled)) {
            if (stOV.overduePage > 0) stOV.overduePage--;
        }
        if (GuiButton({ mX + mW - 250.0f, mY + mH - 48.0f, 110.0f, 34.0f }, "Sau >", C_PANEL_ALT, C_TEXT, 13, false, 0.35f, nextDisabled)) {
            if (stOV.overduePage < totalPages - 1) stOV.overduePage++;
        }
        if (GuiButton({ mX + mW - 128.0f, mY + mH - 48.0f, 104.0f, 34.0f }, "Đóng", C_PRIMARY, C_TEXT, 13, true, 0.35f)) {
            stOV.showFullOverdueModal = false;
        }
    }
}

#endif // UI_TAB_OVERVIEW_H
