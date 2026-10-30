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

inline void renderTabOverview(TreeDocGia& rootDocGia, DanhSachDauSach& dsDauSach, StateTongQuan& stateTongQuan, Rectangle panelRect, int screenW, int screenH) {
    GuiPanel(panelRect, "TỔNG QUAN HOẠT ĐỘNG THƯ VIỆN & BÁO CÁO");

    // Lay thoi gian thuc gom ngay va gio chi tiet den tung giay
    Date curDate = layNgayHienTai();
    std::time_t rawtime;
    std::time(&rawtime);
    struct tm* tInfo = std::localtime(&rawtime);
    char curDateTimeStr[64];
    std::strftime(curDateTimeStr, sizeof(curDateTimeStr), "%d/%m/%Y  |  %H:%M:%S", tInfo);

    char strNgayGio[100];
    snprintf(strNgayGio, sizeof(strNgayGio), "Hôm nay: %s", curDateTimeStr);
    Vector2 szNgayGio = MeasureTextEx(fontInDam, strNgayGio, 13.5f, 1.0f);
    DrawTextEx(fontInDam, strNgayGio, { panelRect.x + panelRect.width - szNgayGio.x - 20.0f, panelRect.y + 15.0f }, 13.5f, 1.0f, C_TEXT);

    // Cache du lieu thong ke va danh sach qua han
    static DanhSachQuaHan danhSachQuaHan;
    static DanhSachThongKeSach danhSachTopMuon;

    if (stateTongQuan.dirty) {
        ThongKeDocGia tkDocGia;
        thongKeHeThongDocGia(rootDocGia, tkDocGia);
        stateTongQuan.tongDocGia = tkDocGia.tongDocGia;
        stateTongQuan.theHoatDong = tkDocGia.theHoatDong;
        stateTongQuan.theBiKhoa = tkDocGia.theBiKhoa;
        stateTongQuan.docGiaDangMuon = tkDocGia.docGiaDangMuon;
        stateTongQuan.tongSoSachDangMuon = tkDocGia.tongSoSachDangMuon;

        ThongKeDauSach tkDauSach;
        thongKeKhoDauSach(dsDauSach, tkDauSach);
        stateTongQuan.tongDauSach = tkDauSach.tongDauSach;
        stateTongQuan.tongBanSao = tkDauSach.tongBanSao;
        stateTongQuan.banSaoChoMuonDuoc = tkDauSach.banSaoChoMuonDuoc;

        danhSachQuaHan.n = 0;
        thuThapDocGiaQuaHan(rootDocGia, dsDauSach, curDate, danhSachQuaHan);
        sapXepDocGiaQuaHanGiamDan(danhSachQuaHan);

        danhSachTopMuon.n = 0;
        layTopLuotMuon(dsDauSach, danhSachTopMuon);

        stateTongQuan.dirty = false;
    }

    int tongDocGia = stateTongQuan.tongDocGia;
    int theHoatDong = stateTongQuan.theHoatDong;
    int theBiKhoa = stateTongQuan.theBiKhoa;
    int docGiaDangMuon = stateTongQuan.docGiaDangMuon;
    int tongSoSachDangMuon = stateTongQuan.tongSoSachDangMuon;
    int tongDauSach = stateTongQuan.tongDauSach;
    int tongBanSao = stateTongQuan.tongBanSao;
    int banSaoChoMuonDuoc = stateTongQuan.banSaoChoMuonDuoc;

    // ================================================================
    // CAC THE THONG KE KPI (4 THE THONG KE DO RONG CO GIAN)
    // ================================================================
    float yTheThongKe = panelRect.y + 54.0f;
    float chieuCaoTheThongKe = 84.0f;
    float khoangCachTheThongKe = 16.0f;
    float tongKhoangCachThe = khoangCachTheThongKe * 3.0f + 40.0f;
    float chieuRongTheThongKe = (panelRect.width - tongKhoangCachThe) / 4.0f;
    float xTheThongKe[4];
    xTheThongKe[0] = panelRect.x + 20.0f;
    for (int k = 1; k < 4; ++k) xTheThongKe[k] = xTheThongKe[k - 1] + chieuRongTheThongKe + khoangCachTheThongKe;

    struct CardThongKe {
        const char* tieuDe;
        Color mauNhan;
        char chuoiGiaTriChinh[32];
        char chuoiMoTaPhu[64];
    };

    CardThongKe cards[4];
    // The 1: Dau sach
    cards[0].tieuDe = (chieuRongTheThongKe < 185.0f) ? "ĐẦU SÁCH" : "KHO ĐẦU SÁCH";
    cards[0].mauNhan = C_PRIMARY;
    snprintf(cards[0].chuoiGiaTriChinh, sizeof(cards[0].chuoiGiaTriChinh), "%d đầu sách", tongDauSach);
    snprintf(cards[0].chuoiMoTaPhu, sizeof(cards[0].chuoiMoTaPhu), (chieuRongTheThongKe < 185.0f) ? "%d bản (%d có sẵn)" : "%d bản sao (%d sẵn sàng)", tongBanSao, banSaoChoMuonDuoc);

    // The 2: Doc gia
    cards[1].tieuDe = (chieuRongTheThongKe < 185.0f) ? "ĐỘC GIẢ" : "HỆ THỐNG ĐỘC GIẢ";
    cards[1].mauNhan = C_SUCCESS;
    snprintf(cards[1].chuoiGiaTriChinh, sizeof(cards[1].chuoiGiaTriChinh), "%d độc giả", tongDocGia);
    snprintf(cards[1].chuoiMoTaPhu, sizeof(cards[1].chuoiMoTaPhu), (chieuRongTheThongKe < 185.0f) ? "%d HĐ | %d khóa" : "%d hoạt động | %d bị khóa", theHoatDong, theBiKhoa);

    // The 3: Dang muon
    cards[2].tieuDe = "SÁCH ĐANG MƯỢN";
    cards[2].mauNhan = C_WARNING;
    snprintf(cards[2].chuoiGiaTriChinh, sizeof(cards[2].chuoiGiaTriChinh), "%d cuốn", tongSoSachDangMuon);
    snprintf(cards[2].chuoiMoTaPhu, sizeof(cards[2].chuoiMoTaPhu), (chieuRongTheThongKe < 185.0f) ? "%d người đang giữ" : "%d độc giả đang giữ", docGiaDangMuon);

    // The 4: Qua han
    cards[3].tieuDe = (chieuRongTheThongKe < 185.0f) ? "QUÁ HẠN" : "CẢNH BÁO QUÁ HẠN";
    cards[3].mauNhan = (danhSachQuaHan.n > 0) ? C_DANGER : C_SUCCESS;
    snprintf(cards[3].chuoiGiaTriChinh, sizeof(cards[3].chuoiGiaTriChinh), "%d lượt quá hạn", danhSachQuaHan.n);
    if (danhSachQuaHan.n > 0) {
        snprintf(cards[3].chuoiMoTaPhu, sizeof(cards[3].chuoiMoTaPhu), (chieuRongTheThongKe < 185.0f) ? "Cần thu hồi ngay!" : "Quá hạn > 7 ngày, cần thu hồi!");
    } else {
        snprintf(cards[3].chuoiMoTaPhu, sizeof(cards[3].chuoiMoTaPhu), "Không có quá hạn");
    }

    float coChuGiaTri = (chieuRongTheThongKe < 185.0f) ? 18.0f : 21.0f;
    float coChuMoTa = (chieuRongTheThongKe < 185.0f) ? 11.5f : 13.0f;

    for (int k = 0; k < 4; ++k) {
        Rectangle vungTheThongKe = { xTheThongKe[k], yTheThongKe, chieuRongTheThongKe, chieuCaoTheThongKe };
        DrawRectangleRounded(vungTheThongKe, 0.12f, 6, C_PANEL_ALT);
        DrawRectangleRoundedLinesEx(vungTheThongKe, 0.12f, 6, 1.0f, C_PANEL_BORDER);
        // Vien 1px tren dinh the thong ke
        Color mauVienDiemNhan = cards[k].mauNhan;
        if (k == 3 && danhSachQuaHan.n > 0 && !cheDoGiamChuyenDong) {
            float breath = 0.70f + 0.30f * sinf((float)GetTime() * 3.5f);
            mauVienDiemNhan = ColorAlpha(mauVienDiemNhan, breath);
        }
        DrawRectangleRounded({ vungTheThongKe.x + 8.0f, vungTheThongKe.y + 1.0f, vungTheThongKe.width - 16.0f, 1.5f }, 0.5f, 2, mauVienDiemNhan);

        DrawTextEx(fontInDam, cards[k].tieuDe, { vungTheThongKe.x + 16.0f, vungTheThongKe.y + 10.0f }, 13.0f, 1.0f, cards[k].mauNhan);
        DrawTextEx(fontInDam, cards[k].chuoiGiaTriChinh, { vungTheThongKe.x + 16.0f, vungTheThongKe.y + 27.0f }, coChuGiaTri, 1.0f, C_TEXT);
        DrawTextEx(fontInDam, cards[k].chuoiMoTaPhu, { vungTheThongKe.x + 16.0f, vungTheThongKe.y + 57.0f }, coChuMoTa, 1.0f, (k == 3 && danhSachQuaHan.n > 0) ? C_DANGER : C_MUTED);
    }

    // ================================================================
    // KHUNG BANG DOI (DUAL SPLIT DASHBOARD - CO GIAN THEO MAN HINH)
    // Cot Trai (53%): Top 10 Sach Muon Nhieu Nhat
    // Cot Phai (47%): Sach Qua Han Can Thu Hoi
    // ================================================================
    float yPhanChiaKhung = yTheThongKe + chieuCaoTheThongKe + 12.0f;
    float chieuCaoKhungDuoi = panelRect.height - (yPhanChiaKhung - panelRect.y) - 14.0f;
    float khoangCachHaiKhung = 16.0f;
    float chieuRongKhungTrai = (panelRect.width - 40.0f - khoangCachHaiKhung) * 0.53f;
    float chieuRongKhungPhai = (panelRect.width - 40.0f - khoangCachHaiKhung) * 0.47f;
    Rectangle khungTrai = { panelRect.x + 20.0f, yPhanChiaKhung, chieuRongKhungTrai, chieuCaoKhungDuoi };
    Rectangle khungPhai = { khungTrai.x + chieuRongKhungTrai + khoangCachHaiKhung, yPhanChiaKhung, chieuRongKhungPhai, chieuCaoKhungDuoi };

    // ----------------------------------------------------------------
    // COT TRAI: TOP 10 SACH MUON NHIEU NHAT
    // ----------------------------------------------------------------
    DrawRectangleRounded(khungTrai, 0.04f, 6, C_PANEL_ALT);
    DrawRectangleRoundedLinesEx(khungTrai, 0.04f, 6, 1.0f, C_PANEL_BORDER);

    DrawTextEx(fontInDam, (khungTrai.width < 420.0f) ? "TOP 10 SÁCH MƯỢN" : "TOP 10 ĐẦU SÁCH MƯỢN NHIỀU NHẤT", { khungTrai.x + 16.0f, khungTrai.y + 11.0f }, 15.0f, 1.0f, C_TEXT);
    DrawTextEx(fontInDam, "Xếp theo tổng lượt mượn", { khungTrai.x + 16.0f, khungTrai.y + 31.0f }, 13.0f, 1.0f, C_MUTED);

    bool hienThiCotISBN = (khungTrai.width >= 420.0f);
    bool hienThiCotTheLoai = (khungTrai.width >= 540.0f);

    float doRongCot_TopHang = 44.0f;
    float doRongCot_TopISBN = hienThiCotISBN ? 116.0f : 0.0f;
    float doRongCot_TopLuotMuon = 85.0f;
    float doRongCot_TopTheLoai = hienThiCotTheLoai ? 90.0f : 0.0f;

    float xCot_TopHang = khungTrai.x + 16.0f;
    float xCot_TopISBN = xCot_TopHang + doRongCot_TopHang;
    float xCot_TopTenSach = xCot_TopISBN + doRongCot_TopISBN;
    float xCot_TopLuotMuon = khungTrai.x + khungTrai.width - 10.0f - doRongCot_TopLuotMuon;
    float xCot_TopTheLoai = hienThiCotTheLoai ? (xCot_TopLuotMuon - doRongCot_TopTheLoai) : xCot_TopLuotMuon;
    float doRongCot_TopTenSach = timMax(90.0f, xCot_TopTheLoai - xCot_TopTenSach - 10.0f);

    float yBangSachMuonNhieu = khungTrai.y + 54.0f;
    DrawRectangleRounded({ khungTrai.x + 10.0f, yBangSachMuonNhieu, khungTrai.width - 20.0f, 28.0f }, 0.20f, 6, C_SIDEBAR);
    DrawTextEx(fontInDam, "Hạng", { xCot_TopHang, yBangSachMuonNhieu + 6.0f }, 13.5f, 1.0f, C_TEXT);
    if (hienThiCotISBN) {
        DrawTextEx(fontInDam, "ISBN", { xCot_TopISBN, yBangSachMuonNhieu + 6.0f }, 13.5f, 1.0f, C_TEXT);
    }
    DrawTextEx(fontInDam, "Tên Sách", { xCot_TopTenSach, yBangSachMuonNhieu + 6.0f }, 13.5f, 1.0f, C_TEXT);
    if (hienThiCotTheLoai) {
        DrawTextEx(fontInDam, "Thể Loại", { xCot_TopTheLoai, yBangSachMuonNhieu + 6.0f }, 13.5f, 1.0f, C_TEXT);
    }
    DrawTextEx(fontInDam, "Lượt Mượn", { xCot_TopLuotMuon, yBangSachMuonNhieu + 6.0f }, 13.5f, 1.0f, C_TEXT);

    bool coLuotMuon = (danhSachTopMuon.n > 0 && danhSachTopMuon.nodes[0].soLuotMuon > 0);
    int soLuongTopSach = coLuotMuon ? timMin(10, danhSachTopMuon.n) : 0;
    for (int i = 0; i < soLuongTopSach; ++i) {
        if (danhSachTopMuon.nodes[i].soLuotMuon <= 0) break;
        float yHang = yBangSachMuonNhieu + 32.0f + i * 36.0f;
        Rectangle vungHang = { khungTrai.x + 10.0f, yHang, khungTrai.width - 20.0f, 33.0f };
        bool chuotTrenHang = !IsUIInputBlocked() && CheckCollisionPointRec(GetMousePosition(), vungHang);
        Color bg = (i % 2 == 0) ? C_PANEL : C_PANEL_ALT;
        if (chuotTrenHang) bg = GetRowHoverBg(bg);
        DrawRectangleRounded(vungHang, 0.18f, 6, bg);

        char buf[32];
        snprintf(buf, sizeof(buf), "#%d", i + 1);
        Color topCol = C_MUTED;
        if (i == 0) topCol = Color{ 250, 204, 21, 255 };       // Hang 1 (Vang)
        else if (i == 1) topCol = cheDoGiaoDienSang ? Color{ 71, 85, 105, 255 } : Color{ 203, 213, 225, 255 };  // Hang 2 (Bac)
        else if (i == 2) topCol = cheDoGiaoDienSang ? Color{ 194, 65, 12, 255 } : Color{ 249, 115, 22, 255 };   // Hang 3 (Dong)
        DrawTextEx(fontInDam, buf, { xCot_TopHang, yHang + 8.0f }, 14, 1.0f, topCol);

        if (hienThiCotISBN) {
            DrawTextEx(fontInDam, danhSachTopMuon.nodes[i].ISBN, { xCot_TopISBN, yHang + 8.0f }, 13.0f, 1.0f, C_TEXT);
        }

        char shortTen[64];
        catNganChuoiUTF8(danhSachTopMuon.nodes[i].tenSach, shortTen, sizeof(shortTen), fontInDam, 13.5f, doRongCot_TopTenSach);
        DrawTextEx(fontInDam, shortTen, { xCot_TopTenSach, yHang + 8.0f }, 13.5f, 1.0f, C_TEXT);

        if (hienThiCotTheLoai) {
            char shortTL[48];
            catNganChuoiUTF8(danhSachTopMuon.nodes[i].theLoai, shortTL, sizeof(shortTL), fontInDam, 13.0f, doRongCot_TopTheLoai - 8.0f);
            DrawTextEx(fontInDam, shortTL, { xCot_TopTheLoai + 4.0f, yHang + 8.0f }, 13.0f, 1.0f, C_TEXT);
        }

        snprintf(buf, sizeof(buf), "%d lượt", danhSachTopMuon.nodes[i].soLuotMuon);
        DrawTextEx(fontInDam, buf, { xCot_TopLuotMuon, yHang + 8.0f }, 13.5f, 1.0f, C_SUCCESS);
    }

    if (!coLuotMuon) {
        Rectangle theTrongSach = { khungTrai.x + 16.0f, yBangSachMuonNhieu + 38.0f, khungTrai.width - 32.0f, 76.0f };
        DrawRectangleRounded(theTrongSach, 0.12f, 6, C_PANEL);
        DrawRectangleRoundedLinesEx(theTrongSach, 0.12f, 6, 1.0f, C_PANEL_BORDER);
        DrawTextEx(fontInDam, "Chưa có lượt mượn nào được ghi nhận.", { theTrongSach.x + 16.0f, theTrongSach.y + 16.0f }, 14.0f, 1.0f, C_TEXT);
        DrawTextEx(fontMacDinh, "Top 10 đầu sách có nhiều lượt mượn nhất sẽ tự động thống kê tại đây.", { theTrongSach.x + 16.0f, theTrongSach.y + 40.0f }, 13.0f, 1.0f, C_MUTED);
    }

    // ----------------------------------------------------------------
    // COT PHAI: SACH QUA HAN CAN THU HOI
    // ----------------------------------------------------------------
    DrawRectangleRounded(khungPhai, 0.04f, 6, C_PANEL_ALT);
    DrawRectangleRoundedLinesEx(khungPhai, 0.04f, 6, 1.0f, C_PANEL_BORDER);

    bool tieuDePhaiThuGon = (khungPhai.width < 360.0f);
    DrawTextEx(fontInDam, tieuDePhaiThuGon ? "SÁCH QUÁ HẠN" : "SÁCH QUÁ HẠN CẦN THU HỒI", { khungPhai.x + 14.0f, khungPhai.y + 11.0f }, tieuDePhaiThuGon ? 14.0f : 15.0f, 1.0f, (danhSachQuaHan.n > 0) ? C_WARNING : C_TEXT);
    DrawTextEx(fontInDam, tieuDePhaiThuGon ? "Xếp theo số ngày" : "Giảm dần theo số ngày quá hạn", { khungPhai.x + 14.0f, khungPhai.y + 31.0f }, 13.0f, 1.0f, C_MUTED);

    // Nut xem tat ca o goc phai tren
    char chuoiNutXemTatCa[48];
    snprintf(chuoiNutXemTatCa, sizeof(chuoiNutXemTatCa), tieuDePhaiThuGon ? "Tất Cả (%d) >" : "Xem Tất Cả (%d) >", danhSachQuaHan.n);
    float chieuRongNutXemTatCa = tieuDePhaiThuGon ? 104.0f : 134.0f;
    Color mauNenNutXemTatCa = (danhSachQuaHan.n > 0) ? C_PRIMARY : C_PANEL;
    if (!stateTongQuan.showFullOverdueModal) {
        if (GuiButton({ khungPhai.x + khungPhai.width - chieuRongNutXemTatCa - 10.0f, khungPhai.y + 12.0f, chieuRongNutXemTatCa, 30.0f }, chuoiNutXemTatCa, mauNenNutXemTatCa, C_TEXT, 12, true, 0.35f)) {
            stateTongQuan.showFullOverdueModal = true;
            stateTongQuan.overdueModalOpenedThisFrame = true;
            stateTongQuan.overdueWaitingMouseRelease = true;
            stateTongQuan.overdueModalCooldown = 0.20f;
            stateTongQuan.overdueModalAnim = 0.0f;
            stateTongQuan.overduePage = 0;
            khoaNhapLieuModal = true;
            ConsumeMouseClick(MOUSE_BUTTON_LEFT);
        }
    }

    bool hienThiCotMaSach = (khungPhai.width >= 390.0f);
    float doRongCot_QhMaThe = 52.0f;
    float doRongCot_QhQuaHan = 80.0f;
    float doRongCot_QhMaSach = hienThiCotMaSach ? 115.0f : 0.0f;

    float xCot_QhMaThe = khungPhai.x + 16.0f;
    float xCot_QhTen = xCot_QhMaThe + doRongCot_QhMaThe;
    float xCot_QhQuaHan = khungPhai.x + khungPhai.width - 10.0f - doRongCot_QhQuaHan;
    float xCot_QhMaSach = hienThiCotMaSach ? (xCot_QhQuaHan - doRongCot_QhMaSach) : xCot_QhQuaHan;
    float doRongCotTenQuaHan = timMax(80.0f, xCot_QhMaSach - xCot_QhTen - 8.0f);

    float yBangDocGiaQuaHan = khungPhai.y + 54.0f;
    DrawRectangleRounded({ khungPhai.x + 10.0f, yBangDocGiaQuaHan, khungPhai.width - 20.0f, 28.0f }, 0.20f, 6, C_SIDEBAR);
    DrawTextEx(fontInDam, "Mã Thẻ", { xCot_QhMaThe, yBangDocGiaQuaHan + 6.0f }, 13.0f, 1.0f, C_TEXT);
    DrawTextEx(fontInDam, "Họ Tên Độc Giả", { xCot_QhTen, yBangDocGiaQuaHan + 6.0f }, 13.0f, 1.0f, C_TEXT);
    if (hienThiCotMaSach) {
        DrawTextEx(fontInDam, "Mã Sách", { xCot_QhMaSach, yBangDocGiaQuaHan + 6.0f }, 13.0f, 1.0f, C_TEXT);
    }
    DrawTextEx(fontInDam, "Quá Hạn", { xCot_QhQuaHan, yBangDocGiaQuaHan + 6.0f }, 13.0f, 1.0f, C_TEXT);

    int soLuongXemTruocQuaHan = timMin(9, danhSachQuaHan.n);
    for (int i = 0; i < soLuongXemTruocQuaHan; ++i) {
        float yHang = yBangDocGiaQuaHan + 32.0f + i * 36.0f;
        Rectangle vungHang = { khungPhai.x + 10.0f, yHang, khungPhai.width - 20.0f, 33.0f };
        bool chuotTrenHang = !IsUIInputBlocked() && CheckCollisionPointRec(GetMousePosition(), vungHang);
        Color bg = (i % 2 == 0) ? C_PANEL : C_PANEL_ALT;
        if (chuotTrenHang) bg = GetRowHoverBg(bg);
        DrawRectangleRounded(vungHang, 0.18f, 6, bg);

        char buf[32];
        snprintf(buf, sizeof(buf), "%d", danhSachQuaHan.nodes[i].maThe);
        DrawTextEx(fontInDam, buf, { xCot_QhMaThe, yHang + 8.0f }, 13.5f, 1.0f, C_TEXT);

        char shortHT[64];
        catNganChuoiUTF8(danhSachQuaHan.nodes[i].hoTen, shortHT, sizeof(shortHT), fontInDam, 13.0f, doRongCotTenQuaHan);
        DrawTextEx(fontInDam, shortHT, { xCot_QhTen, yHang + 8.0f }, 13.0f, 1.0f, C_TEXT);

        if (hienThiCotMaSach) {
            DrawTextEx(fontInDam, danhSachQuaHan.nodes[i].maSach, { xCot_QhMaSach, yHang + 8.0f }, 13.0f, 1.0f, C_TEXT);
        }

        snprintf(buf, sizeof(buf), "%d ngày", danhSachQuaHan.nodes[i].soNgayQuaHan);
        Rectangle vungHuyHieuQuaHan = { xCot_QhQuaHan, yHang + 4.0f, timMin(doRongCot_QhQuaHan - 4.0f, 76.0f), 24.0f };
        GuiStatusPill(vungHuyHieuQuaHan, buf, PILL_DANGER, 12.0f, false);
    }

    if (danhSachQuaHan.n == 0) {
        float yTheKhongQuaHan = yBangDocGiaQuaHan + 36.0f;
        float chieuRongTheKhongQuaHan = khungPhai.width - 20.0f;
        float chieuCaoTheKhongQuaHan = timMin(132.0f, khungPhai.height - 105.0f);
        Rectangle vungTheKhongQuaHan = { khungPhai.x + 10.0f, yTheKhongQuaHan, chieuRongTheKhongQuaHan, chieuCaoTheKhongQuaHan };
        DrawRectangleRounded(vungTheKhongQuaHan, 0.08f, 6, C_PANEL);
        DrawRectangleRoundedLinesEx(vungTheKhongQuaHan, 0.08f, 6, 1.0f, C_PANEL_BORDER);

        // Bieu tuong dau tich xanh thanh cong
        float banKinhHinhTron = 17.0f;
        Vector2 tamHinhTron = { vungTheKhongQuaHan.x + 30.0f, vungTheKhongQuaHan.y + 34.0f };
        DrawCircleV(tamHinhTron, banKinhHinhTron, ColorAlpha(C_SUCCESS, 0.15f));
        DrawCircleLines((int)tamHinhTron.x, (int)tamHinhTron.y, banKinhHinhTron, C_SUCCESS);
        DrawLineEx({ tamHinhTron.x - 6.0f, tamHinhTron.y }, { tamHinhTron.x - 1.5f, tamHinhTron.y + 5.5f }, 2.5f, C_SUCCESS);
        DrawLineEx({ tamHinhTron.x - 1.5f, tamHinhTron.y + 5.5f }, { tamHinhTron.x + 7.5f, tamHinhTron.y - 4.5f }, 2.5f, C_SUCCESS);

        DrawTextEx(fontInDam, "Không Có Sách Quá Hạn", { vungTheKhongQuaHan.x + 58.0f, vungTheKhongQuaHan.y + 17.0f }, 15.0f, 1.0f, C_SUCCESS);
        DrawTextEx(fontInDam, "Toàn bộ sách đang mượn đều còn trong hạn 7 ngày", { vungTheKhongQuaHan.x + 58.0f, vungTheKhongQuaHan.y + 38.0f }, 12.5f, 1.0f, C_MUTED);

        DrawLine((int)vungTheKhongQuaHan.x + 16, (int)vungTheKhongQuaHan.y + 64, (int)vungTheKhongQuaHan.x + (int)chieuRongTheKhongQuaHan - 16, (int)vungTheKhongQuaHan.y + 64, C_PANEL_BORDER);

        const char* ghiChu1 = "Hiện tại không có bất kỳ độc giả nào giữ sách quá hạn.";
        const char* ghiChu2 = "Tình trạng mượn trả trong thư viện đang rất tốt và đúng quy định.";
        DrawTextEx(fontMacDinh, ghiChu1, { vungTheKhongQuaHan.x + 18.0f, vungTheKhongQuaHan.y + 76.0f }, 13.0f, 1.0f, C_TEXT);
        if (chieuCaoTheKhongQuaHan >= 120.0f) {
            DrawTextEx(fontMacDinh, ghiChu2, { vungTheKhongQuaHan.x + 18.0f, vungTheKhongQuaHan.y + 100.0f }, 12.5f, 1.0f, C_MUTED);
        }
    } else if (danhSachQuaHan.n > 9) {
        char chuoiConLai[64];
        snprintf(chuoiConLai, sizeof(chuoiConLai), "+ Còn %d lượt quá hạn khác...", danhSachQuaHan.n - 9);
        DrawTextEx(fontInDam, chuoiConLai, { khungPhai.x + 16.0f, yBangDocGiaQuaHan + 32.0f + 9 * 36.0f + 6.0f }, 13.0f, 1.0f, C_TEXT);
    }

    // ====================================================================
    // MODAL DANH SACH DOC GIA MUON QUA HAN
    // ====================================================================
    if (stateTongQuan.showFullOverdueModal) {
        float dt = GetFrameTime();
        if (dt <= 0.0f || dt > 0.1f) dt = 0.016f;
        stateTongQuan.overdueModalAnim = cheDoGiamChuyenDong ? 1.0f : timMin(1.0f, stateTongQuan.overdueModalAnim + dt * 14.0f);
        float ease = 1.0f - (1.0f - stateTongQuan.overdueModalAnim) * (1.0f - stateTongQuan.overdueModalAnim);

        if (stateTongQuan.overdueWaitingMouseRelease) {
            if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                stateTongQuan.overdueWaitingMouseRelease = false;
            }
        }
        bool allowInteraction = !stateTongQuan.overdueModalOpenedThisFrame && !stateTongQuan.overdueWaitingMouseRelease && (stateTongQuan.overdueModalAnim >= 0.5f);
        stateTongQuan.overdueModalOpenedThisFrame = false;
        ModalInputScope modalInputScope(allowInteraction);

        float chieuRongModal = timMin(1560.0f, timMax(720.0f, (float)screenW - 48.0f));
        float chieuCaoModal = timMin(920.0f, timMax(480.0f, (float)screenH - 40.0f));
        float xModal = (screenW - chieuRongModal) / 2.0f;
        float doLechY = cheDoGiamChuyenDong ? 0.0f : (1.0f - ease) * -10.0f;
        float yModal = (screenH - chieuCaoModal) / 2.0f + doLechY;
        Rectangle vungModal = { xModal, yModal, chieuRongModal, chieuCaoModal };

        bool daBamNutDongModal = veKhungModal(vungModal, screenW, screenH, C_DANGER, true, ease);

        if (daBamNutDongModal || IsKeyPressed(KEY_ESCAPE)) {
            stateTongQuan.showFullOverdueModal = false;
            stateTongQuan.overdueModalCooldown = 0.0f;
            stateTongQuan.overdueWaitingMouseRelease = false;
            stateTongQuan.overdueModalAnim = 0.0f;
            ConsumeMouseClick(MOUSE_BUTTON_LEFT);
        }

        // Tieu de Modal
        DrawTextEx(fontInDam, "DANH SÁCH ĐỘC GIẢ MƯỢN SÁCH QUÁ HẠN", { xModal + 24.0f, yModal + 18.0f }, 17.5f, 1.0f, C_TEXT);
        char chuoiPhuQuaHan[128];
        snprintf(chuoiPhuQuaHan, sizeof(chuoiPhuQuaHan), "Quy định mượn tối đa: 7 ngày   |   Tổng cộng: %d lượt mượn quá hạn", danhSachQuaHan.n);
        DrawTextEx(fontMacDinh, chuoiPhuQuaHan, { xModal + 24.0f, yModal + 44.0f }, 13.0f, 1.0f, C_MUTED);

        DrawLine((int)xModal, (int)yModal + 66, (int)xModal + (int)chieuRongModal, (int)yModal + 66, C_PANEL_BORDER);

        // Bang du lieu qua han
        float doRongCotModal_STT = 40.0f;
        float doRongCotModal_MaThe = 64.0f;
        float doRongCotModal_HoTen = 155.0f;
        float doRongCotModal_Phai = 45.0f;
        float doRongCotModal_MaSach = 130.0f;
        float doRongCotModal_NgayMuon = 95.0f;
        float doRongCotModal_QuaHan = 85.0f;
        float tongDoRongCacCotCoDinh = doRongCotModal_STT + doRongCotModal_MaThe + doRongCotModal_HoTen + doRongCotModal_Phai + doRongCotModal_MaSach + doRongCotModal_NgayMuon + doRongCotModal_QuaHan;
        float doRongCotModal_TenSach = timMax(110.0f, (chieuRongModal - 36.0f) - tongDoRongCacCotCoDinh);

        float xCotModal_STT = xModal + 28.0f;
        float xCotModal_MaThe = xCotModal_STT + doRongCotModal_STT;
        float xCotModal_HoTen = xCotModal_MaThe + doRongCotModal_MaThe;
        float xCotModal_Phai = xCotModal_HoTen + doRongCotModal_HoTen;
        float xCotModal_MaSach = xCotModal_Phai + doRongCotModal_Phai;
        float xCotModal_TenSach = xCotModal_MaSach + doRongCotModal_MaSach;
        float xCotModal_NgayMuon = xCotModal_TenSach + doRongCotModal_TenSach;
        float xCotModal_QuaHan = xCotModal_NgayMuon + doRongCotModal_NgayMuon;

        float yBangModal = yModal + 76.0f;
        DrawRectangleRounded({ xModal + 18.0f, yBangModal, chieuRongModal - 36.0f, 32.0f }, 0.20f, 6, C_SIDEBAR);
        DrawTextEx(fontInDam, "STT", { xCotModal_STT, yBangModal + 7.0f }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(fontInDam, "Mã Thẻ", { xCotModal_MaThe, yBangModal + 7.0f }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(fontInDam, "Họ & Tên Độc GiẢ", { xCotModal_HoTen, yBangModal + 7.0f }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(fontInDam, "Phái", { xCotModal_Phai, yBangModal + 7.0f }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(fontInDam, "Mã Sách", { xCotModal_MaSach, yBangModal + 7.0f }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(fontInDam, "Tên Sách", { xCotModal_TenSach, yBangModal + 7.0f }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(fontInDam, "Ngày Mượn", { xCotModal_NgayMuon, yBangModal + 7.0f }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(fontInDam, "Quá Hạn", { xCotModal_QuaHan, yBangModal + 7.0f }, 13.5f, 1.0f, C_TEXT);

        // Tinh so luong hang hien thi theo chieu cao modal
        float chieuCaoKhaDungChoCacHang = (chieuCaoModal - 64.0f) - (76.0f + 38.0f);
        stateTongQuan.overduePageSize = timMin(25, timMax(6, (int)(chieuCaoKhaDungChoCacHang / 38.0f)));

        int tongSoTrangQuaHan = (danhSachQuaHan.n == 0) ? 1 : ((danhSachQuaHan.n + stateTongQuan.overduePageSize - 1) / stateTongQuan.overduePageSize);
        if (stateTongQuan.overduePage >= tongSoTrangQuaHan) stateTongQuan.overduePage = tongSoTrangQuaHan - 1;
        if (stateTongQuan.overduePage < 0) stateTongQuan.overduePage = 0;

        // Phim Left / Right hoac PageUp / PageDown chuyen trang
        if (!menuNguCanh.open && (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_PAGE_UP))) {
            if (stateTongQuan.overduePage > 0) stateTongQuan.overduePage--;
        }
        if (!menuNguCanh.open && (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_PAGE_DOWN))) {
            if (stateTongQuan.overduePage < tongSoTrangQuaHan - 1) stateTongQuan.overduePage++;
        }

        int chiSoBatDau = stateTongQuan.overduePage * stateTongQuan.overduePageSize;
        int chiSoKetThuc = timMin(chiSoBatDau + stateTongQuan.overduePageSize, danhSachQuaHan.n);

        for (int i = chiSoBatDau; i < chiSoKetThuc; ++i) {
            float yHang = yBangModal + 38.0f + (i - chiSoBatDau) * 38.0f;
            Rectangle vungHang = { xModal + 18.0f, yHang, chieuRongModal - 36.0f, 35.0f };
            bool chuotTrenHang = !IsUIInputBlocked() && CheckCollisionPointRec(GetMousePosition(), vungHang);
            Color bg = ((i - chiSoBatDau) % 2 == 0) ? C_PANEL_ALT : C_PANEL;
            if (chuotTrenHang) bg = GetRowHoverBg(bg);
            DrawRectangleRounded(vungHang, 0.18f, 6, bg);

            char buf[32];
            snprintf(buf, sizeof(buf), "%d", i + 1);
            DrawTextEx(fontInDam, buf, { xCotModal_STT, yHang + 8.0f }, 13.5f, 1.0f, C_TEXT);

            snprintf(buf, sizeof(buf), "%d", danhSachQuaHan.nodes[i].maThe);
            DrawTextEx(fontInDam, buf, { xCotModal_MaThe, yHang + 8.0f }, 13.5f, 1.0f, C_PRIMARY);

            char shortHT[64];
            catNganChuoiUTF8(danhSachQuaHan.nodes[i].hoTen, shortHT, sizeof(shortHT), fontInDam, 13.5f, doRongCotModal_HoTen - 8.0f);
            DrawTextEx(fontInDam, shortHT, { xCotModal_HoTen, yHang + 8.0f }, 13.5f, 1.0f, C_TEXT);

            DrawTextEx(fontInDam, strcmp(danhSachQuaHan.nodes[i].phai, "Nu") == 0 ? "Nữ" : "Nam", { xCotModal_Phai, yHang + 8.0f }, 13.5f, 1.0f, C_TEXT);
            DrawTextEx(fontInDam, danhSachQuaHan.nodes[i].maSach, { xCotModal_MaSach, yHang + 8.0f }, 13.5f, 1.0f, C_TEXT);

            char shortTen[64];
            catNganChuoiUTF8(danhSachQuaHan.nodes[i].tenSach, shortTen, sizeof(shortTen), fontInDam, 13.5f, doRongCotModal_TenSach - 8.0f);
            DrawTextEx(fontInDam, shortTen, { xCotModal_TenSach, yHang + 8.0f }, 13.5f, 1.0f, C_TEXT);

            dinhDangNgay(danhSachQuaHan.nodes[i].ngayMuon, buf, sizeof(buf));
            DrawTextEx(fontInDam, buf, { xCotModal_NgayMuon, yHang + 8.0f }, 13.5f, 1.0f, C_TEXT);

            snprintf(buf, sizeof(buf), "%d ngày", danhSachQuaHan.nodes[i].soNgayQuaHan);
            Rectangle vungHuyHieuModalQuaHan = { xCotModal_QuaHan, (float)yHang + 5.0f, timMin(doRongCotModal_QuaHan - 6.0f, 78.0f), 24.0f };
            GuiStatusPill(vungHuyHieuModalQuaHan, buf, PILL_DANGER, 12.0f, false);
        }

        if (danhSachQuaHan.n == 0) {
            DrawTextEx(fontInDam, "Hiện không có độc giả nào mượn sách quá hạn.", { xModal + 30.0f, yBangModal + 60.0f }, 15.0f, 1.0f, C_SUCCESS);
        }

        // Duong ngan cach Footer
        DrawLine((int)xModal + 24, (int)(yModal + chieuCaoModal - 58.0f), (int)(xModal + chieuRongModal) - 24, (int)(yModal + chieuCaoModal - 58.0f), C_PANEL_BORDER);

        // Phan trang & Dieu huong o footer
        char chuoiTrangHienTai[64];
        snprintf(chuoiTrangHienTai, sizeof(chuoiTrangHienTai), "Trang %d / %d (Tổng cộng: %d lượt quá hạn)", stateTongQuan.overduePage + 1, tongSoTrangQuaHan, danhSachQuaHan.n);
        DrawTextEx(fontInDam, chuoiTrangHienTai, { xModal + (chieuRongModal - 280.0f) / 2.0f, yModal + chieuCaoModal - 40.0f }, 13.5f, 1.0f, C_MUTED);

        bool voHieuHoaNutTruoc = (stateTongQuan.overduePage <= 0);
        bool voHieuHoaNutSau = (stateTongQuan.overduePage >= tongSoTrangQuaHan - 1);

        if (GuiButton({ xModal + 24.0f, yModal + chieuCaoModal - 47.0f, 110.0f, 32.0f }, "< Trước", C_PANEL_ALT, C_TEXT, 13, false, 0.35f, voHieuHoaNutTruoc)) {
            if (stateTongQuan.overduePage > 0) stateTongQuan.overduePage--;
        }
        if (GuiButton({ xModal + chieuRongModal - 250.0f, yModal + chieuCaoModal - 47.0f, 110.0f, 32.0f }, "Sau >", C_PANEL_ALT, C_TEXT, 13, false, 0.35f, voHieuHoaNutSau)) {
            if (stateTongQuan.overduePage < tongSoTrangQuaHan - 1) stateTongQuan.overduePage++;
        }
        if (GuiDialogButton({ xModal + chieuRongModal - 128.0f, yModal + chieuCaoModal - 47.0f, 104.0f, 32.0f }, "Đóng (ESC)", C_PRIMARY, Color{ 255, 255, 255, 255 }, Color{ 0, 0, 0, 0 }, 13.0f, true, 0.35f) || IsKeyPressed(KEY_ESCAPE)) {
            stateTongQuan.showFullOverdueModal = false;
            stateTongQuan.overdueModalCooldown = 0.0f;
            stateTongQuan.overdueWaitingMouseRelease = false;
            ConsumeMouseClick(MOUSE_BUTTON_LEFT);
        }
    }
}

#endif // UI_TAB_OVERVIEW_H
