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

// ============================================================================
// File: UITabOverview.h - Giao dien tong quan hoat dong va bao cao thong ke
// ============================================================================

inline void renderTabOverview(TreeDocGia& rootDocGia, DanhSachDauSach& dsDauSach, StateOverview& stTQ, Rectangle panelRect, int screenW, int screenH) {
    GuiPanel(panelRect, "TỔNG QUAN HOẠT ĐỘNG THƯ VIỆN & BÁO CÁO");

    // Lay thoi gian thuc gom ngay va gio chi tiet den tung giay
    Date curDate = layNgayHienTai();
    std::time_t rawtime;
    std::time(&rawtime);
    struct tm* tInfo = std::localtime(&rawtime);
    char curDateTimeStr[64];
    std::strftime(curDateTimeStr, sizeof(curDateTimeStr), "%d/%m/%Y  |  %H:%M:%S", tInfo);

    char chuoiNgayGioHeThong[100];
    snprintf(chuoiNgayGioHeThong, sizeof(chuoiNgayGioHeThong), "Hôm nay: %s", curDateTimeStr);
    Vector2 kichThuocChuoiNgayGio = MeasureTextEx(g_fontBold, chuoiNgayGioHeThong, 13.5f, 1.0f);
    DrawTextEx(g_fontBold, chuoiNgayGioHeThong, { panelRect.x + panelRect.width - kichThuocChuoiNgayGio.x - 20.0f, panelRect.y + 15.0f }, 13.5f, 1.0f, C_TEXT);

    // Caching du lieu thong ke & danh sach qua han (State Caching / Dirty Flag) de toi uu 60 FPS
    static DanhSachQuaHan danhSachQuaHan;
    static DanhSachThongKeSach danhSachTopMuon;

    if (stTQ.dirty) {
        ThongKeDocGia tkDocGia;
        thongKeHeThongDocGia(rootDocGia, tkDocGia);
        stTQ.tongDocGia = tkDocGia.tongDocGia;
        stTQ.theHoatDong = tkDocGia.theHoatDong;
        stTQ.theBiKhoa = tkDocGia.theBiKhoa;
        stTQ.docGiaDangMuon = tkDocGia.docGiaDangMuon;
        stTQ.tongSoSachDangMuon = tkDocGia.tongSoSachDangMuon;

        ThongKeDauSach tkDauSach;
        thongKeKhoDauSach(dsDauSach, tkDauSach);
        stTQ.tongDauSach = tkDauSach.tongDauSach;
        stTQ.tongBanSao = tkDauSach.tongBanSao;
        stTQ.banSaoChoMuonDuoc = tkDauSach.banSaoChoMuonDuoc;

        danhSachQuaHan.n = 0;
        thuThapDocGiaQuaHan(rootDocGia, dsDauSach, curDate, danhSachQuaHan);
        sapXepDocGiaQuaHanGiamDan(danhSachQuaHan);

        danhSachTopMuon.n = 0;
        layTopLuotMuon(dsDauSach, danhSachTopMuon);

        stTQ.dirty = false;
    }

    int tongDocGia = stTQ.tongDocGia;
    int theHoatDong = stTQ.theHoatDong;
    int theBiKhoa = stTQ.theBiKhoa;
    int docGiaDangMuon = stTQ.docGiaDangMuon;
    int tongSoSachDangMuon = stTQ.tongSoSachDangMuon;
    int tongDauSach = stTQ.tongDauSach;
    int tongBanSao = stTQ.tongBanSao;
    int banSaoChoMuonDuoc = stTQ.banSaoChoMuonDuoc;

    // ================================================================
    // CAC THE THONG KE KPI (4 STAT CARDS) - Dynamic Widths
    // ================================================================
    float toaDoYTheThongKe = panelRect.y + 54.0f;
    float chieuCaoTheThongKe = 84.0f;
    float khoangCachThe = 16.0f;
    float tongKhoangCachThe = khoangCachThe * 3.0f + 40.0f;
    float chieuRongTheThongKe = (panelRect.width - tongKhoangCachThe) / 4.0f;
    float toaDoXTheThongKe[4];
    toaDoXTheThongKe[0] = panelRect.x + 20.0f;
    for (int k = 1; k < 4; ++k) toaDoXTheThongKe[k] = toaDoXTheThongKe[k - 1] + chieuRongTheThongKe + khoangCachThe;

    struct ThongTinTheThongKe {
        const char* tieuDe;
        Color mauNhan;
        char chuoiGiaTriChinh[32];
        char chuoiMoTaPhu[64];
    };

    ThongTinTheThongKe theThongKe[4];
    // The 1: Dau sach
    theThongKe[0].tieuDe = "KHO ĐẦU SÁCH";
    theThongKe[0].mauNhan = C_PRIMARY;
    snprintf(theThongKe[0].chuoiGiaTriChinh, sizeof(theThongKe[0].chuoiGiaTriChinh), "%d đầu sách", tongDauSach);
    snprintf(theThongKe[0].chuoiMoTaPhu, sizeof(theThongKe[0].chuoiMoTaPhu), "%d bản sao (%d sẵn sàng)", tongBanSao, banSaoChoMuonDuoc);

    // The 2: Doc gia
    theThongKe[1].tieuDe = "HỆ THỐNG ĐỘC GIẢ";
    theThongKe[1].mauNhan = C_SUCCESS;
    snprintf(theThongKe[1].chuoiGiaTriChinh, sizeof(theThongKe[1].chuoiGiaTriChinh), "%d độc giả", tongDocGia);
    snprintf(theThongKe[1].chuoiMoTaPhu, sizeof(theThongKe[1].chuoiMoTaPhu), "%d hoạt động | %d bị khóa", theHoatDong, theBiKhoa);

    // The 3: Dang muon
    theThongKe[2].tieuDe = "SÁCH ĐANG MƯỢN";
    theThongKe[2].mauNhan = C_WARNING;
    snprintf(theThongKe[2].chuoiGiaTriChinh, sizeof(theThongKe[2].chuoiGiaTriChinh), "%d cuốn", tongSoSachDangMuon);
    snprintf(theThongKe[2].chuoiMoTaPhu, sizeof(theThongKe[2].chuoiMoTaPhu), "%d độc giả đang giữ", docGiaDangMuon);

    // The 4: Qua han
    theThongKe[3].tieuDe = "CẢNH BÁO QUÁ HẠN";
    theThongKe[3].mauNhan = (danhSachQuaHan.n > 0) ? C_DANGER : C_SUCCESS;
    snprintf(theThongKe[3].chuoiGiaTriChinh, sizeof(theThongKe[3].chuoiGiaTriChinh), "%d lượt quá hạn", danhSachQuaHan.n);
    if (danhSachQuaHan.n > 0) {
        snprintf(theThongKe[3].chuoiMoTaPhu, sizeof(theThongKe[3].chuoiMoTaPhu), "Quá hạn > 7 ngày, cần thu hồi!");
    } else {
        snprintf(theThongKe[3].chuoiMoTaPhu, sizeof(theThongKe[3].chuoiMoTaPhu), "Không có sách quá hạn");
    }

    for (int k = 0; k < 4; ++k) {
        Rectangle vungThe = { toaDoXTheThongKe[k], toaDoYTheThongKe, chieuRongTheThongKe, chieuCaoTheThongKe };
        DrawRectangleRounded(vungThe, 0.12f, 6, C_PANEL_ALT);
        DrawRectangleRoundedLinesEx(vungThe, 0.12f, 6, 1.0f, C_PANEL_BORDER);
        // Dai mau ben trai
        DrawRectangleRounded({ vungThe.x + 3.0f, vungThe.y + 10.0f, 4.0f, vungThe.height - 20.0f }, 0.5f, 4, theThongKe[k].mauNhan);

        DrawTextEx(g_fontBold, theThongKe[k].tieuDe, { vungThe.x + 16.0f, vungThe.y + 10.0f }, 13.0f, 1.0f, theThongKe[k].mauNhan);
        DrawTextEx(g_fontBold, theThongKe[k].chuoiGiaTriChinh, { vungThe.x + 16.0f, vungThe.y + 27.0f }, 21.0f, 1.0f, C_TEXT);
        DrawTextEx(g_fontBold, theThongKe[k].chuoiMoTaPhu, { vungThe.x + 16.0f, vungThe.y + 57.0f }, 13.0f, 1.0f, (k == 3 && danhSachQuaHan.n > 0) ? C_DANGER : C_TEXT);
    }

    // ================================================================
    // KHUNG DUAL SPLIT DASHBOARD (Responsive)
    // Cot Trai (53%): Top 10 Sach Muon Nhieu Nhat
    // Cot Phai (47%): Sach Qua Han Can Thu Hoi
    // ================================================================
    float toaDoYKhungChiaDoi = toaDoYTheThongKe + chieuCaoTheThongKe + 12.0f;
    float chieuCaoKhungChiaDoi = panelRect.height - (toaDoYKhungChiaDoi - panelRect.y) - 14.0f;
    float khoangCachHaiKhung = 16.0f;
    float chieuRongKhungTrai = (panelRect.width - 40.0f - khoangCachHaiKhung) * 0.53f;
    float chieuRongKhungPhai = (panelRect.width - 40.0f - khoangCachHaiKhung) * 0.47f;
    Rectangle vungKhungTrai = { panelRect.x + 20.0f, toaDoYKhungChiaDoi, chieuRongKhungTrai, chieuCaoKhungChiaDoi };
    Rectangle vungKhungPhai = { vungKhungTrai.x + chieuRongKhungTrai + khoangCachHaiKhung, toaDoYKhungChiaDoi, chieuRongKhungPhai, chieuCaoKhungChiaDoi };

    // ----------------------------------------------------------------
    // COT TRAI: TOP 10 SACH MUON NHIEU NHAT
    // ----------------------------------------------------------------
    DrawRectangleRounded(vungKhungTrai, 0.04f, 6, C_PANEL_ALT);
    DrawRectangleRoundedLinesEx(vungKhungTrai, 0.04f, 6, 1.0f, C_PANEL_BORDER);

    DrawTextEx(g_fontBold, "TOP 10 ĐẦU SÁCH MƯỢN NHIỀU NHẤT", { vungKhungTrai.x + 16.0f, vungKhungTrai.y + 11.0f }, 15.0f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "Xếp theo tổng lượt mượn", { vungKhungTrai.x + 16.0f, vungKhungTrai.y + 31.0f }, 13.5f, 1.0f, C_MUTED);

    float toaDoYBangTopSach = vungKhungTrai.y + 54.0f;
    DrawRectangleRounded({ vungKhungTrai.x + 10.0f, toaDoYBangTopSach, vungKhungTrai.width - 20.0f, 28.0f }, 0.20f, 6, C_SIDEBAR);
    DrawTextEx(g_fontBold, "Hạng", { vungKhungTrai.x + 16.0f, toaDoYBangTopSach + 6.0f }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "ISBN", { vungKhungTrai.x + 56.0f, toaDoYBangTopSach + 6.0f }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "Tên Sách", { vungKhungTrai.x + 170.0f, toaDoYBangTopSach + 6.0f }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "Thể Loại", { vungKhungTrai.x + vungKhungTrai.width - 180.0f, toaDoYBangTopSach + 6.0f }, 13.5f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "Lượt Mượn", { vungKhungTrai.x + vungKhungTrai.width - 90.0f, toaDoYBangTopSach + 6.0f }, 13.5f, 1.0f, C_TEXT);

    bool coLuotMuon = (danhSachTopMuon.n > 0 && danhSachTopMuon.nodes[0].soLuotMuon > 0);
    int soLuongTopSach = coLuotMuon ? timMin(10, danhSachTopMuon.n) : 0;
    float doRongCotTenSachTop = (vungKhungTrai.width - 180.0f) - 170.0f - 10.0f;
    for (int i = 0; i < soLuongTopSach; ++i) {
        if (danhSachTopMuon.nodes[i].soLuotMuon <= 0) break;
        float toaDoYHang = toaDoYBangTopSach + 32.0f + i * 36.0f;
        Color bg = (i % 2 == 0) ? C_PANEL : C_PANEL_ALT;
        DrawRectangleRounded({ vungKhungTrai.x + 10.0f, toaDoYHang, vungKhungTrai.width - 20.0f, 33.0f }, 0.18f, 6, bg);

        char buf[32];
        snprintf(buf, sizeof(buf), "#%d", i + 1);
        Color topCol = C_MUTED;
        if (i == 0) topCol = Color{ 250, 204, 21, 255 };       // Hang 1 (Vang)
        else if (i == 1) topCol = g_lightTheme ? Color{ 71, 85, 105, 255 } : Color{ 203, 213, 225, 255 };  // Hang 2 (Bac)
        else if (i == 2) topCol = g_lightTheme ? Color{ 194, 65, 12, 255 } : Color{ 249, 115, 22, 255 };   // Hang 3 (Dong)
        DrawTextEx(g_fontBold, buf, { vungKhungTrai.x + 16.0f, toaDoYHang + 8.0f }, 14, 1.0f, topCol);

        DrawTextEx(g_fontBold, danhSachTopMuon.nodes[i].ISBN, { vungKhungTrai.x + 56.0f, toaDoYHang + 8.0f }, 13.0f, 1.0f, C_TEXT);

        char shortTen[64];
        catNganChuoiUTF8(danhSachTopMuon.nodes[i].tenSach, shortTen, sizeof(shortTen), g_fontBold, 13.5f, doRongCotTenSachTop);
        DrawTextEx(g_fontBold, shortTen, { vungKhungTrai.x + 170.0f, toaDoYHang + 8.0f }, 13.5f, 1.0f, C_TEXT);

        char shortTL[48];
        catNganChuoiUTF8(danhSachTopMuon.nodes[i].theLoai, shortTL, sizeof(shortTL), g_fontBold, 13.0f, 80.0f);
        DrawTextEx(g_fontBold, shortTL, { vungKhungTrai.x + vungKhungTrai.width - 180.0f, toaDoYHang + 8.0f }, 13.0f, 1.0f, g_lightTheme ? Color{ 51, 65, 85, 255 } : C_MUTED);

        snprintf(buf, sizeof(buf), "%d lượt", danhSachTopMuon.nodes[i].soLuotMuon);
        DrawTextEx(g_fontBold, buf, { vungKhungTrai.x + vungKhungTrai.width - 90.0f, toaDoYHang + 8.0f }, 13.5f, 1.0f, C_SUCCESS);
    }

    if (!coLuotMuon) {
        DrawTextEx(g_fontReg, "Thư viện hiện chưa phát sinh lượt mượn nào được ghi nhận.", { vungKhungTrai.x + 20.0f, toaDoYBangTopSach + 50.0f }, 14, 1.0f, C_MUTED);
    }

    // ----------------------------------------------------------------
    // COT PHAI: SACH QUA HAN CAN THU HOI
    // ----------------------------------------------------------------
    DrawRectangleRounded(vungKhungPhai, 0.04f, 6, C_PANEL_ALT);
    DrawRectangleRoundedLinesEx(vungKhungPhai, 0.04f, 6, 1.0f, C_PANEL_BORDER);

    DrawTextEx(g_fontBold, "SÁCH QUÁ HẠN CẦN THU HỒI", { vungKhungPhai.x + 14.0f, vungKhungPhai.y + 11.0f }, 15.0f, 1.0f, (danhSachQuaHan.n > 0) ? C_WARNING : C_TEXT);
    DrawTextEx(g_fontBold, "Giảm dần theo số ngày quá hạn", { vungKhungPhai.x + 14.0f, vungKhungPhai.y + 31.0f }, 13.5f, 1.0f, C_MUTED);

    // Nut xem tat ca o goc phai tren
    char btnAllTxt[48];
    snprintf(btnAllTxt, sizeof(btnAllTxt), "Xem Tất Cả (%d) >", danhSachQuaHan.n);
    Color btnAllBg = (danhSachQuaHan.n > 0) ? C_PRIMARY : C_PANEL;
    if (!stTQ.showFullOverdueModal) {
        if (GuiButton({ vungKhungPhai.x + vungKhungPhai.width - 146.0f, vungKhungPhai.y + 12.0f, 134.0f, 30.0f }, btnAllTxt, btnAllBg, C_TEXT, 12, true, 0.35f)) {
            stTQ.showFullOverdueModal = true;
            stTQ.overdueModalOpenedThisFrame = true;
            stTQ.overdueWaitingMouseRelease = true;
            stTQ.overdueModalCooldown = 0.20f;
            stTQ.overduePage = 0;
            g_modalInputLock = true;
            ConsumeMouseClick(MOUSE_BUTTON_LEFT);
        }
    }

    float toaDoYBangQuaHan = vungKhungPhai.y + 54.0f;
    DrawRectangleRounded({ vungKhungPhai.x + 10.0f, toaDoYBangQuaHan, vungKhungPhai.width - 20.0f, 28.0f }, 0.20f, 6, C_SIDEBAR);
    DrawTextEx(g_fontBold, "Mã Thẻ", { vungKhungPhai.x + 16.0f, toaDoYBangQuaHan + 6.0f }, 13.0f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "Họ Tên Độc Giả", { vungKhungPhai.x + 68.0f, toaDoYBangQuaHan + 6.0f }, 13.0f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "Mã Sách", { vungKhungPhai.x + vungKhungPhai.width - 245.0f, toaDoYBangQuaHan + 6.0f }, 13.0f, 1.0f, C_TEXT);
    DrawTextEx(g_fontBold, "Quá Hạn", { vungKhungPhai.x + vungKhungPhai.width - 90.0f, toaDoYBangQuaHan + 6.0f }, 13.0f, 1.0f, C_TEXT);

    int soLuongXemTruocQuaHan = timMin(9, danhSachQuaHan.n);
    float doRongCotTenDocGiaQuaHan = (vungKhungPhai.width - 245.0f) - 68.0f - 8.0f;
    for (int i = 0; i < soLuongXemTruocQuaHan; ++i) {
        float toaDoYHang = toaDoYBangQuaHan + 32.0f + i * 36.0f;
        Color bg = (i % 2 == 0) ? C_PANEL : C_PANEL_ALT;
        DrawRectangleRounded({ vungKhungPhai.x + 10.0f, toaDoYHang, vungKhungPhai.width - 20.0f, 33.0f }, 0.18f, 6, bg);

        char buf[32];
        snprintf(buf, sizeof(buf), "%d", danhSachQuaHan.nodes[i].maThe);
        DrawTextEx(g_fontBold, buf, { vungKhungPhai.x + 16.0f, toaDoYHang + 8.0f }, 13.5f, 1.0f, C_TEXT);

        char shortHT[64];
        catNganChuoiUTF8(danhSachQuaHan.nodes[i].hoTen, shortHT, sizeof(shortHT), g_fontBold, 13.0f, doRongCotTenDocGiaQuaHan);
        DrawTextEx(g_fontBold, shortHT, { vungKhungPhai.x + 68.0f, toaDoYHang + 8.0f }, 13.0f, 1.0f, C_TEXT);

        DrawTextEx(g_fontBold, danhSachQuaHan.nodes[i].maSach, { vungKhungPhai.x + vungKhungPhai.width - 245.0f, toaDoYHang + 8.0f }, 13.0f, 1.0f, C_TEXT);

        snprintf(buf, sizeof(buf), "%d ngày", danhSachQuaHan.nodes[i].soNgayQuaHan);
        DrawTextEx(g_fontBold, buf, { vungKhungPhai.x + vungKhungPhai.width - 90.0f, toaDoYHang + 8.0f }, 13.5f, 1.0f, C_DANGER);
    }

    if (danhSachQuaHan.n == 0) {
        DrawTextEx(g_fontBold, "Tuyệt vời!", { vungKhungPhai.x + 20.0f, toaDoYBangQuaHan + 45.0f }, 16, 1.0f, C_SUCCESS);
        DrawTextEx(g_fontBold, "Hiện không có độc giả nào mượn quá hạn.", { vungKhungPhai.x + 20.0f, toaDoYBangQuaHan + 75.0f }, 13.5f, 1.0f, C_TEXT);
    } else if (danhSachQuaHan.n > 9) {
        char moreStr[64];
        snprintf(moreStr, sizeof(moreStr), "+ Còn %d lượt quá hạn khác...", danhSachQuaHan.n - 9);
        DrawTextEx(g_fontBold, moreStr, { vungKhungPhai.x + 16.0f, toaDoYBangQuaHan + 32.0f + 9 * 36.0f + 6.0f }, 13.0f, 1.0f, C_TEXT);
    }

    // ====================================================================
    // MODAL DANH SACH DOC GIA MUON QUA HAN
    // ====================================================================
    if (stTQ.showFullOverdueModal) {
        if (stTQ.overdueWaitingMouseRelease) {
            if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                stTQ.overdueWaitingMouseRelease = false;
            }
        }
        bool allowInteraction = !stTQ.overdueModalOpenedThisFrame && !stTQ.overdueWaitingMouseRelease && (stTQ.overdueModalCooldown <= 0.0f);
        stTQ.overdueModalOpenedThisFrame = false;
        ModalInputScope modalInputScope(allowInteraction);

        float chieuRongModal = timMin(1560.0f, timMax(960.0f, (float)screenW - 80.0f));
        float chieuCaoModal = timMin(920.0f, timMax(540.0f, (float)screenH - 60.0f));
        float toaDoXModal = (screenW - chieuRongModal) / 2.0f;
        float toaDoYModal = (screenH - chieuCaoModal) / 2.0f;
        Rectangle vungModal = { toaDoXModal, toaDoYModal, chieuRongModal, chieuCaoModal };

        bool clickedClose = veKhungModalChuan(vungModal, screenW, screenH, C_DANGER, true);

        if (clickedClose || IsKeyPressed(KEY_ESCAPE)) {
            stTQ.showFullOverdueModal = false;
            stTQ.overdueModalCooldown = 0.0f;
            stTQ.overdueWaitingMouseRelease = false;
            ConsumeMouseClick(MOUSE_BUTTON_LEFT);
        }

        // Tieu de Modal
        DrawTextEx(g_fontBold, "DANH SÁCH ĐỘC GIẢ MƯỢN SÁCH QUÁ HẠN", { toaDoXModal + 24.0f, toaDoYModal + 18.0f }, 17.5f, 1.0f, C_TEXT);
        char qhSub[128];
        snprintf(qhSub, sizeof(qhSub), "Quy định mượn tối đa: 7 ngày   |   Tổng cộng: %d lượt mượn quá hạn", danhSachQuaHan.n);
        DrawTextEx(g_fontReg, qhSub, { toaDoXModal + 24.0f, toaDoYModal + 44.0f }, 13.0f, 1.0f, C_MUTED);

        DrawLine((int)toaDoXModal, (int)toaDoYModal + 66, (int)toaDoXModal + (int)chieuRongModal, (int)toaDoYModal + 66, C_PANEL_BORDER);

        // Bang du lieu
        float toaDoYBangModal = toaDoYModal + 76.0f;
        DrawRectangleRounded({ toaDoXModal + 18.0f, toaDoYBangModal, chieuRongModal - 36.0f, 32.0f }, 0.20f, 6, C_SIDEBAR);
        DrawTextEx(g_fontBold, "STT", { toaDoXModal + 28.0f, toaDoYBangModal + 7.0f }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(g_fontBold, "Mã Thẻ", { toaDoXModal + 78.0f, toaDoYBangModal + 7.0f }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(g_fontBold, "Họ & Tên Độc Giả", { toaDoXModal + 158.0f, toaDoYBangModal + 7.0f }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(g_fontBold, "Phái", { toaDoXModal + 345.0f, toaDoYBangModal + 7.0f }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(g_fontBold, "Mã Sách", { toaDoXModal + 395.0f, toaDoYBangModal + 7.0f }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(g_fontBold, "Tên Sách", { toaDoXModal + 540.0f, toaDoYBangModal + 7.0f }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(g_fontBold, "Ngày Mượn", { toaDoXModal + chieuRongModal - 220.0f, toaDoYBangModal + 7.0f }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(g_fontBold, "Quá Hạn", { toaDoXModal + chieuRongModal - 110.0f, toaDoYBangModal + 7.0f }, 13.5f, 1.0f, C_TEXT);

        // Tinh so luong hang hien thi theo chieu cao modal
        float availableRowsH = (chieuCaoModal - 64.0f) - (76.0f + 38.0f);
        stTQ.overduePageSize = timMin(25, timMax(6, (int)(availableRowsH / 38.0f)));

        int tongSoTrangQuaHan = (danhSachQuaHan.n == 0) ? 1 : ((danhSachQuaHan.n + stTQ.overduePageSize - 1) / stTQ.overduePageSize);
        if (stTQ.overduePage >= tongSoTrangQuaHan) stTQ.overduePage = tongSoTrangQuaHan - 1;
        if (stTQ.overduePage < 0) stTQ.overduePage = 0;

        // Phim Left / Right hoac PageUp / PageDown chuyen trang
        if (!g_contextMenu.open && (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_PAGE_UP))) {
            if (stTQ.overduePage > 0) stTQ.overduePage--;
        }
        if (!g_contextMenu.open && (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_PAGE_DOWN))) {
            if (stTQ.overduePage < tongSoTrangQuaHan - 1) stTQ.overduePage++;
        }

        int startIdx = stTQ.overduePage * stTQ.overduePageSize;
        int endIdx = timMin(startIdx + stTQ.overduePageSize, danhSachQuaHan.n);
        float doRongCotTenSachQuaHan = (chieuRongModal - 230.0f) - 540.0f - 10.0f;

        for (int i = startIdx; i < endIdx; ++i) {
            float toaDoYHang = toaDoYBangModal + 38.0f + (i - startIdx) * 38.0f;
            Color bg = ((i - startIdx) % 2 == 0) ? C_PANEL_ALT : C_PANEL;
            DrawRectangleRounded({ toaDoXModal + 18.0f, toaDoYHang, chieuRongModal - 36.0f, 35.0f }, 0.18f, 6, bg);

            char buf[32];
            snprintf(buf, sizeof(buf), "%d", i + 1);
            DrawTextEx(g_fontBold, buf, { toaDoXModal + 28.0f, toaDoYHang + 8.0f }, 13.5f, 1.0f, C_TEXT);

            snprintf(buf, sizeof(buf), "%d", danhSachQuaHan.nodes[i].maThe);
            DrawTextEx(g_fontBold, buf, { toaDoXModal + 78.0f, toaDoYHang + 8.0f }, 13.5f, 1.0f, C_PRIMARY);

            DrawTextEx(g_fontBold, danhSachQuaHan.nodes[i].hoTen, { toaDoXModal + 158.0f, toaDoYHang + 8.0f }, 13.5f, 1.0f, C_TEXT);
            DrawTextEx(g_fontBold, strcmp(danhSachQuaHan.nodes[i].phai, "Nu") == 0 ? "Nữ" : "Nam", { toaDoXModal + 345.0f, toaDoYHang + 8.0f }, 13.5f, 1.0f, C_TEXT);
            DrawTextEx(g_fontBold, danhSachQuaHan.nodes[i].maSach, { toaDoXModal + 395.0f, toaDoYHang + 8.0f }, 13.5f, 1.0f, C_TEXT);

            char shortTen[64];
            catNganChuoiUTF8(danhSachQuaHan.nodes[i].tenSach, shortTen, sizeof(shortTen), g_fontBold, 13.5f, doRongCotTenSachQuaHan);
            DrawTextEx(g_fontBold, shortTen, { toaDoXModal + 540.0f, toaDoYHang + 8.0f }, 13.5f, 1.0f, C_TEXT);

            dinhDangNgay(danhSachQuaHan.nodes[i].ngayMuon, buf, sizeof(buf));
            DrawTextEx(g_fontBold, buf, { toaDoXModal + chieuRongModal - 220.0f, toaDoYHang + 8.0f }, 13.5f, 1.0f, C_TEXT);

            snprintf(buf, sizeof(buf), "%d ngày", danhSachQuaHan.nodes[i].soNgayQuaHan);
            DrawTextEx(g_fontBold, buf, { toaDoXModal + chieuRongModal - 110.0f, toaDoYHang + 8.0f }, 13, 1.0f, C_DANGER);
        }

        if (danhSachQuaHan.n == 0) {
            DrawTextEx(g_fontBold, "Hiện không có độc giả nào mượn sách quá hạn.", { toaDoXModal + 30.0f, toaDoYBangModal + 60.0f }, 15.0f, 1.0f, C_SUCCESS);
        }

        // Duong ngan cach Footer
        DrawLine((int)toaDoXModal + 24, (int)(toaDoYModal + chieuCaoModal - 58.0f), (int)(toaDoXModal + chieuRongModal) - 24, (int)(toaDoYModal + chieuCaoModal - 58.0f), C_PANEL_BORDER);

        // Phan trang & Dieu huong o footer
        char pStr[64];
        snprintf(pStr, sizeof(pStr), "Trang %d / %d (Tổng cộng: %d lượt quá hạn)", stTQ.overduePage + 1, tongSoTrangQuaHan, danhSachQuaHan.n);
        DrawTextEx(g_fontBold, pStr, { toaDoXModal + (chieuRongModal - 280.0f) / 2.0f, toaDoYModal + chieuCaoModal - 40.0f }, 13.5f, 1.0f, C_MUTED);

        bool prevDisabled = (stTQ.overduePage <= 0);
        bool nextDisabled = (stTQ.overduePage >= tongSoTrangQuaHan - 1);

        if (GuiButton({ toaDoXModal + 24.0f, toaDoYModal + chieuCaoModal - 47.0f, 110.0f, 32.0f }, "< Trước", C_PANEL_ALT, C_TEXT, 13, false, 0.35f, prevDisabled)) {
            if (stTQ.overduePage > 0) stTQ.overduePage--;
        }
        if (GuiButton({ toaDoXModal + chieuRongModal - 250.0f, toaDoYModal + chieuCaoModal - 47.0f, 110.0f, 32.0f }, "Sau >", C_PANEL_ALT, C_TEXT, 13, false, 0.35f, nextDisabled)) {
            if (stTQ.overduePage < tongSoTrangQuaHan - 1) stTQ.overduePage++;
        }
        if (GuiDialogButton({ toaDoXModal + chieuRongModal - 128.0f, toaDoYModal + chieuCaoModal - 47.0f, 104.0f, 32.0f }, "Đóng (ESC)", C_PRIMARY, Color{ 255, 255, 255, 255 }, Color{ 0, 0, 0, 0 }, 13.0f, true, 0.35f) || IsKeyPressed(KEY_ESCAPE)) {
            stTQ.showFullOverdueModal = false;
            stTQ.overdueModalCooldown = 0.0f;
            stTQ.overdueWaitingMouseRelease = false;
            ConsumeMouseClick(MOUSE_BUTTON_LEFT);
        }
    }
}

#endif // UI_TAB_OVERVIEW_H
