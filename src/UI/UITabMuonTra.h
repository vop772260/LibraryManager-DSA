#pragma once
#ifndef UI_TAB_MUONTRA_H
#define UI_TAB_MUONTRA_H

#include "raylib.h"
#include "UIConfig.h"
#include "UIWidgets.h"
#include "UIDatePicker.h"
#include "UIState.h"
#include "../DocGia/DocGia.h"
#include "../DauSach/DauSach.h"
#include "../MuonTra/MuonTra.h"

#include <cstdio>
#include <cstring>
#include <cstdlib>

// ============================================================================
// File: UITabMuonTra.h - Giao dien muon, tra va bao mat sach
// ============================================================================

// Overlay goi y ma the doc gia
inline void veGoiYDocGia(Rectangle vungMenuGoiY, float chieuCaoHangGoiY, const SuggestDocGia* danhSachGoiY, int soLuongGoiY, int chiMucDangChon) {
    Vector2 toaDoChuot = GetMousePosition();

    // Do bong overlay
    for (int s = 0; s < 3; ++s) {
        float doLanBong = (float)(3 - s) * 2.5f;
        float doLechBongY = (float)(s + 1) * 2.0f;
        unsigned char doTrongSuotBong = (unsigned char)(cheDoGiaoDienSang ? (8 + s * 6) : (12 + s * 8));
        DrawRectangleRounded(
            { vungMenuGoiY.x - doLanBong, vungMenuGoiY.y - doLanBong + doLechBongY, vungMenuGoiY.width + doLanBong * 2.0f, vungMenuGoiY.height + doLanBong * 2.0f },
            0.10f, 6, Color{ 0, 0, 0, doTrongSuotBong }
        );
    }

    Color bg = cheDoGiaoDienSang ? Color{ 255, 255, 255, 255 } : Color{ 30, 32, 48, 255 };
    DrawRectangleRounded(vungMenuGoiY, 0.10f, 6, bg);
    DrawRectangleRoundedLinesEx(vungMenuGoiY, 0.10f, 6, 1.2f, C_PANEL_BORDER);

    Font fontInDamGiaoDien = (fontInDam.texture.id > 0) ? fontInDam : fontMacDinh;
    Font fontThuongGiaoDien = (fontMacDinh.texture.id > 0) ? fontMacDinh : fontInDam;

    if (soLuongGoiY == 0) {
        DrawTextEx(fontThuongGiaoDien, "Không tìm thấy độc giả phù hợp.", { vungMenuGoiY.x + 14.0f, vungMenuGoiY.y + 11.0f }, 13.0f, 1.0f, C_MUTED);
        return;
    }

    for (int i = 0; i < soLuongGoiY; ++i) {
        Rectangle vungHangGoiY = { vungMenuGoiY.x + 4.0f, vungMenuGoiY.y + 4.0f + i * chieuCaoHangGoiY, vungMenuGoiY.width - 8.0f, chieuCaoHangGoiY - 2.0f };
        bool chuotTrenHangGoiY = CheckCollisionPointRec(toaDoChuot, vungHangGoiY);
        bool hangGoiYDangChon = (i == chiMucDangChon);

        if (hangGoiYDangChon) {
            DrawRectangleRounded(vungHangGoiY, 0.16f, 4, C_SELECTED_BG);
            DrawRectangleRoundedLinesEx(vungHangGoiY, 0.16f, 4, 1.0f, C_SELECTED_BORDER);
        } else if (chuotTrenHangGoiY) {
            Color mauNenHover = cheDoGiaoDienSang ? Color{ 241, 245, 249, 255 } : Color{ 38, 40, 58, 255 };
            DrawRectangleRounded(vungHangGoiY, 0.16f, 4, mauNenHover);
        }

        float yChu = vungHangGoiY.y + (vungHangGoiY.height - 14.0f) / 2.0f;

        // Ma the dang tag #1234
        char sMa[16];
        snprintf(sMa, sizeof(sMa), "#%d", danhSachGoiY[i].maThe);
        DrawTextEx(fontInDamGiaoDien, sMa, { vungHangGoiY.x + 10.0f, yChu }, 13.5f, 1.0f, C_PRIMARY);

        // Ho ten doc gia
        float doRongToiDaTen = vungMenuGoiY.width - 200.0f;
        char tenRutGon[64];
        catNganChuoiUTF8(danhSachGoiY[i].hoTen, tenRutGon, sizeof(tenRutGon), fontInDamGiaoDien, 13.0f, doRongToiDaTen);
        DrawTextEx(fontInDamGiaoDien, tenRutGon, { vungHangGoiY.x + 65.0f, yChu }, 13.0f, 1.0f, C_TEXT);

        // Huy hieu trang thai the & so sach muon
        bool theDangHoatDong = (danhSachGoiY[i].trangThai == THE_HOAT_DONG);
        char chuoiTrangThai[64];
        snprintf(chuoiTrangThai, sizeof(chuoiTrangThai), "%s (%d/3)", theDangHoatDong ? "Hoạt động" : "Bị khóa", danhSachGoiY[i].soSachMuon);

        float doRongHuyHieu = 106.0f;
        float chieuCaoHuyHieu = 22.0f;
        float xHuyHieu = vungHangGoiY.x + vungHangGoiY.width - doRongHuyHieu - 6.0f;
        float yHuyHieu = vungHangGoiY.y + (vungHangGoiY.height - chieuCaoHuyHieu) / 2.0f;
        Rectangle vungHuyHieu = { xHuyHieu, yHuyHieu, doRongHuyHieu, chieuCaoHuyHieu };
        GuiStatusPill(vungHuyHieu, chuoiTrangThai, theDangHoatDong ? PILL_SUCCESS : PILL_DANGER, 11.5f, true);
    }
}

// Overlay goi y ma sach
inline void veGoiYSach(Rectangle vungMenuGoiY, float chieuCaoHangGoiY, const SuggestSach* danhSachGoiY, int soLuongGoiY, int chiMucDangChon) {
    Vector2 toaDoChuot = GetMousePosition();

    // Do bong overlay
    for (int s = 0; s < 3; ++s) {
        float doLanBong = (float)(3 - s) * 2.5f;
        float doLechBongY = (float)(s + 1) * 2.0f;
        unsigned char doTrongSuotBong = (unsigned char)(cheDoGiaoDienSang ? (8 + s * 6) : (12 + s * 8));
        DrawRectangleRounded(
            { vungMenuGoiY.x - doLanBong, vungMenuGoiY.y - doLanBong + doLechBongY, vungMenuGoiY.width + doLanBong * 2.0f, vungMenuGoiY.height + doLanBong * 2.0f },
            0.10f, 6, Color{ 0, 0, 0, doTrongSuotBong }
        );
    }

    Color bg = cheDoGiaoDienSang ? Color{ 255, 255, 255, 255 } : Color{ 30, 32, 48, 255 };
    DrawRectangleRounded(vungMenuGoiY, 0.10f, 6, bg);
    DrawRectangleRoundedLinesEx(vungMenuGoiY, 0.10f, 6, 1.2f, C_PANEL_BORDER);

    Font fontInDamGiaoDien = (fontInDam.texture.id > 0) ? fontInDam : fontMacDinh;
    Font fontThuongGiaoDien = (fontMacDinh.texture.id > 0) ? fontMacDinh : fontInDam;

    if (soLuongGoiY == 0) {
        DrawTextEx(fontThuongGiaoDien, "Không có cuốn sách nào phù hợp sẵn sàng cho mượn.", { vungMenuGoiY.x + 14.0f, vungMenuGoiY.y + 11.0f }, 13.0f, 1.0f, C_MUTED);
        return;
    }

    for (int i = 0; i < soLuongGoiY; ++i) {
        Rectangle vungHangGoiY = { vungMenuGoiY.x + 4.0f, vungMenuGoiY.y + 4.0f + i * chieuCaoHangGoiY, vungMenuGoiY.width - 8.0f, chieuCaoHangGoiY - 2.0f };
        bool chuotTrenHangGoiY = CheckCollisionPointRec(toaDoChuot, vungHangGoiY);
        bool hangGoiYDangChon = (i == chiMucDangChon);

        if (hangGoiYDangChon) {
            DrawRectangleRounded(vungHangGoiY, 0.16f, 4, C_SELECTED_BG);
            DrawRectangleRoundedLinesEx(vungHangGoiY, 0.16f, 4, 1.0f, C_SELECTED_BORDER);
        } else if (chuotTrenHangGoiY) {
            Color mauNenHover = cheDoGiaoDienSang ? Color{ 241, 245, 249, 255 } : Color{ 38, 40, 58, 255 };
            DrawRectangleRounded(vungHangGoiY, 0.16f, 4, mauNenHover);
        }

        float yChu = vungHangGoiY.y + (vungHangGoiY.height - 14.0f) / 2.0f;

        // Ma sach (ban sao)
        DrawTextEx(fontInDamGiaoDien, danhSachGoiY[i].maSach, { vungHangGoiY.x + 10.0f, yChu }, 13.0f, 1.0f, C_PRIMARY);

        // Ten dau sach
        float doRongToiDaTen = vungMenuGoiY.width - 165.0f - 130.0f;
        char tenRutGon[MAX_TENSACH];
        catNganChuoiUTF8(danhSachGoiY[i].tenSach, tenRutGon, sizeof(tenRutGon), fontInDamGiaoDien, 13.0f, doRongToiDaTen);
        DrawTextEx(fontInDamGiaoDien, tenRutGon, { vungHangGoiY.x + 160.0f, yChu }, 13.0f, 1.0f, C_TEXT);

        // Vi tri dat sach tren gia
        char sViTri[64];
        snprintf(sViTri, sizeof(sViTri), "Vị trí: %s", danhSachGoiY[i].viTri);
        Vector2 vtSz = MeasureTextEx(fontThuongGiaoDien, sViTri, 12.0f, 1.0f);
        DrawTextEx(fontThuongGiaoDien, sViTri, { vungHangGoiY.x + vungHangGoiY.width - vtSz.x - 8.0f, yChu + 1.0f }, 12.0f, 1.0f, C_MUTED);
    }
}

static void thucHienXacNhanBoiThuong(ConfirmContextBoiThuongSach* ctx) {
    if (!ctx || !ctx->gocCayDocGia || !ctx->trangThaiMuonTra) return;
    char thongBaoLoi[MAX_THONGBAOLOI] = "";
    ctx->trangThaiMuonTra->selectedMaSachTra[0] = '\0';
    if (thucHienBoiThuongMatSach(*ctx->gocCayDocGia, ctx->maThe, ctx->maSach, thongBaoLoi, sizeof(thongBaoLoi))) {
        showPopup(POPUP_SUCCESS, "Thành Công", "Đã ghi nhận bồi thường sách mất thành công!\nQuyền mượn sách của độc giả đã được khôi phục.");
    } else {
        showPopup(POPUP_ERROR, "Lỗi", thongBaoLoi[0] != '\0' ? thongBaoLoi : "Không thể ghi nhận bồi thường sách!");
    }
}

static void thucHienXacNhanBaoMat(ConfirmContextBaoMatSach* ctx) {
    if (!ctx || !ctx->gocCayDocGia || !ctx->danhSachDauSach || !ctx->trangThaiMuonTra) return;
    char thongBaoLoi[MAX_THONGBAOLOI] = "";
    ctx->trangThaiMuonTra->selectedMaSachTra[0] = '\0';
    if (thucHienBaoMatSach(*ctx->gocCayDocGia, *ctx->danhSachDauSach, ctx->maThe, ctx->maSach, ctx->ngayMat, thongBaoLoi, sizeof(thongBaoLoi))) {
        showPopup(POPUP_SUCCESS, "Thành Công",
                  "Đã ghi nhận làm mất sách thành công!\nTrạng thái cuốn sách đã chuyển vĩnh viễn sang ĐÃ THANH LÝ.");
    } else {
        showPopup(POPUP_ERROR, "Lỗi", thongBaoLoi[0] != '\0' ? thongBaoLoi : "Không thể ghi nhận báo mất sách!");
    }
}

inline void renderTabMuonTra(TreeDocGia& rootDocGia, DanhSachDauSach& dsDauSach, StateMuonTra& stateMuonTra, Rectangle panelRect) {
    GuiPanel(panelRect, "QUẢN LÝ MƯỢN TRẢ SÁCH (TỐI ĐA 3 CUỐN, HẠN 7 NGÀY)");

    if (stateMuonTra.ngayMuon[0] == '\0') {
        Date curToday = layNgayHienTai();
        dinhDangNgay(curToday, stateMuonTra.ngayMuon, sizeof(stateMuonTra.ngayMuon));
    }
    if (stateMuonTra.ngayTra[0] == '\0') {
        Date curToday = layNgayHienTai();
        dinhDangNgay(curToday, stateMuonTra.ngayTra, sizeof(stateMuonTra.ngayTra));
    }

    // ------------------------------------------------------------------------
    // O NHAP MA THE DOC GIA & XU LY GOI Y
    // ------------------------------------------------------------------------
    DrawTextEx(fontInDam, "Nhập Mã thẻ độc giả:", { panelRect.x + 24, panelRect.y + 55 }, 15, 1.0f, C_TEXT);
    Rectangle rectMaThe = { panelRect.x + 24, panelRect.y + 79, 200, 36 };

    const int MAX_SUGGEST_DG = 6;
    SuggestDocGia dsGoiYDocGia[MAX_SUGGEST_DG];
    int soGoiYDocGia = 0;
    if (stateMuonTra.activeInputId == 40 && !hopThoaiHienTrongKhungNay) {
        timGoiYDocGia(rootDocGia, stateMuonTra.maThe, dsGoiYDocGia, MAX_SUGGEST_DG, soGoiYDocGia);
    }

    float chieuRongMenuGoiYDocGia = 380.0f;
    float chieuCaoHangGoiYDocGia = 34.0f;
    float chieuCaoMenuGoiYDocGia = (soGoiYDocGia > 0 ? (float)soGoiYDocGia * chieuCaoHangGoiYDocGia + 8.0f : 38.0f);
    Rectangle vungMenuGoiYDocGia = { rectMaThe.x, rectMaThe.y + rectMaThe.height + 4.0f, chieuRongMenuGoiYDocGia, chieuCaoMenuGoiYDocGia };

    Vector2 toaDoChuot = GetMousePosition();

    // Bat su kien click chon goi y doc gia truoc khi GuiTextInput unfocus
    if (stateMuonTra.activeInputId == 40) {
        if (CheckCollisionPointRec(toaDoChuot, vungMenuGoiYDocGia)) {
            float toaDoYTuongDoi = toaDoChuot.y - (vungMenuGoiYDocGia.y + 4.0f);
            if (toaDoYTuongDoi >= 0) {
                int chiMucHover = (int)(toaDoYTuongDoi / chieuCaoHangGoiYDocGia);
                if (chiMucHover >= 0 && chiMucHover < soGoiYDocGia) {
                    stateMuonTra.suggestHoverIdx = chiMucHover;
                    if (!IsUIInputBlocked() && IsMouseClickAvailable(MOUSE_BUTTON_LEFT)) {
                        ConsumeMouseClick(MOUSE_BUTTON_LEFT);
                        snprintf(stateMuonTra.maThe, sizeof(stateMuonTra.maThe), "%d", dsGoiYDocGia[chiMucHover].maThe);
                        stateMuonTra.checkedMaThe = dsGoiYDocGia[chiMucHover].maThe;
                        stateMuonTra.selectedMaSachTra[0] = '\0';
                        stateMuonTra.activeInputId = -1;
                        stateMuonTra.suggestHoverIdx = -1;
                    }
                }
            }
        } else if (!IsUIInputBlocked() && !CheckCollisionPointRec(toaDoChuot, rectMaThe) && IsMouseClickAvailable(MOUSE_BUTTON_LEFT)) {
            // Click ra ngoai o nhap lieu -> an goi y
            ConsumeMouseClick(MOUSE_BUTTON_LEFT);
            stateMuonTra.activeInputId = -1;
            stateMuonTra.suggestHoverIdx = -1;
        }

        if (stateMuonTra.activeInputId == 40) {
            if (IsKeyPressed(KEY_ESCAPE)) {
                stateMuonTra.activeInputId = -1;
                stateMuonTra.suggestHoverIdx = -1;
            }
            if (IsKeyPressed(KEY_DOWN)) {
                stateMuonTra.suggestHoverIdx++;
                if (soGoiYDocGia > 0 && stateMuonTra.suggestHoverIdx >= soGoiYDocGia) stateMuonTra.suggestHoverIdx = 0;
            }
            if (IsKeyPressed(KEY_UP)) {
                stateMuonTra.suggestHoverIdx--;
                if (soGoiYDocGia > 0 && stateMuonTra.suggestHoverIdx < 0) stateMuonTra.suggestHoverIdx = soGoiYDocGia - 1;
            }
            if (IsEnterPressed() && stateMuonTra.suggestHoverIdx >= 0 && stateMuonTra.suggestHoverIdx < soGoiYDocGia) {
                snprintf(stateMuonTra.maThe, sizeof(stateMuonTra.maThe), "%d", dsGoiYDocGia[stateMuonTra.suggestHoverIdx].maThe);
                stateMuonTra.checkedMaThe = dsGoiYDocGia[stateMuonTra.suggestHoverIdx].maThe;
                stateMuonTra.selectedMaSachTra[0] = '\0';
                stateMuonTra.activeInputId = -1;
                stateMuonTra.suggestHoverIdx = -1;
            }
        }
    }

    GuiTextInput(rectMaThe, stateMuonTra.maThe, MAX_MADOCGIA, 40, stateMuonTra.activeInputId, "Nhập mã thẻ...", true);

    bool thucHienTraCuu = GuiButton({ panelRect.x + 235, panelRect.y + 79, 130, 36 }, "Tra Cứu Thẻ", C_PRIMARY, C_TEXT, 14, true, 0.35f);
    if (stateMuonTra.activeInputId == 40 && IsEnterPressed()) thucHienTraCuu = true;

    if (thucHienTraCuu) {
        stateMuonTra.selectedMaSachTra[0] = '\0';
        xoaKhoangTrangDauCuoi(stateMuonTra.maThe);

        if (stateMuonTra.maThe[0] == '\0') {
            showPopup(POPUP_ERROR, "Lỗi", "Mã thẻ độc giả không được để trống!");
            stateMuonTra.checkedMaThe = -1;
        } else if (strchr(stateMuonTra.maThe, ' ') != nullptr) {
            showPopup(POPUP_ERROR, "Lỗi", "Mã thẻ không được chứa khoảng trắng bên trong!");
            stateMuonTra.checkedMaThe = -1;
        } else if (strspn(stateMuonTra.maThe, "0123456789") != strlen(stateMuonTra.maThe)) {
            showPopup(POPUP_ERROR, "Lỗi", "Mã thẻ chỉ được chứa ký tự số (1..10000)!");
            stateMuonTra.checkedMaThe = -1;
        } else {
            int maThe = std::atoi(stateMuonTra.maThe);
            if (maThe <= 0 || maThe > MAX_DOCGIA) {
                showPopup(POPUP_ERROR, "Lỗi", "Mã thẻ độc giả không hợp lệ (phải từ 1 đến 10.000)!");
                stateMuonTra.checkedMaThe = -1;
            } else if (timDocGiaTheoMa(rootDocGia, maThe) == nullptr) {
                showPopup(POPUP_ERROR, "Lỗi", "Mã thẻ độc giả không tồn tại trên hệ thống!");
                stateMuonTra.checkedMaThe = -1;
            } else {
                stateMuonTra.checkedMaThe = maThe;
            }
        }
    }

    Rectangle vungMenuGoiYSach = { 0, 0, 0, 0 };
    const int MAX_SUGGEST_SACH = 6;
    SuggestSach dsGoiYSach[MAX_SUGGEST_SACH];
    int soGoiYSach = 0;
    float chieuCaoHangGoiYSach = 34.0f;

    TheDocGia* docGia = (stateMuonTra.checkedMaThe > 0) ? timDocGiaTheoMa(rootDocGia, stateMuonTra.checkedMaThe) : nullptr;

    // Thu thap cac ma sach dang muon hoac dang bao mat neu da co doc gia
    char dsMaDangMuon[10][MAX_MASACH];
    int soLuongSachDangMuon = 0;
    if (docGia != nullptr) {
        soLuongSachDangMuon = layDanhSachMaSachDangMuon(*docGia, dsMaDangMuon, 10);
    }

    // ========================================================================
    // DIEU HUONG BAN PHIM VA PHIM TAT CHO TAB MUON TRA
    // ========================================================================
    bool phimTatTraSach = false;
    bool phimTatBaoMat = false;

    if (!hopThoaiHienTrongKhungNay && stateMuonTra.activeInputId == -1) {
        bool ctrl = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);

        // Ctrl + F: Focus nhanh vao o nhap Ma the
        if (ctrl && IsKeyPressed(KEY_F)) {
            stateMuonTra.activeInputId = 40;
        }

        // Ctrl + N hoac Insert: Focus nhanh vao o nhap Ma sach muon
        if ((ctrl && IsKeyPressed(KEY_N)) || IsKeyPressed(KEY_INSERT)) {
            if (docGia != nullptr) stateMuonTra.activeInputId = 41;
            else stateMuonTra.activeInputId = 40;
        }

        // Phim Up / Down chon sach trong danh sach dang muon
        if (docGia != nullptr && soLuongSachDangMuon > 0) {
            int chiMucSachDangChon = -1;
            for (int k = 0; k < soLuongSachDangMuon; ++k) {
                if (strcmp(dsMaDangMuon[k], stateMuonTra.selectedMaSachTra) == 0) {
                    chiMucSachDangChon = k;
                    break;
                }
            }

            if (IsKeyPressed(KEY_DOWN) || IsKeyPressedRepeat(KEY_DOWN)) {
                if (chiMucSachDangChon == -1) chiMucSachDangChon = 0;
                else if (chiMucSachDangChon < soLuongSachDangMuon - 1) chiMucSachDangChon++;
                saoChepChuoi(stateMuonTra.selectedMaSachTra, dsMaDangMuon[chiMucSachDangChon], MAX_MASACH);
            }
            if (IsKeyPressed(KEY_UP) || IsKeyPressedRepeat(KEY_UP)) {
                if (chiMucSachDangChon == -1) chiMucSachDangChon = soLuongSachDangMuon - 1;
                else if (chiMucSachDangChon > 0) chiMucSachDangChon--;
                saoChepChuoi(stateMuonTra.selectedMaSachTra, dsMaDangMuon[chiMucSachDangChon], MAX_MASACH);
            }

            // Enter: Tra cuon sach dang chon
            if (IsEnterPressed() && stateMuonTra.selectedMaSachTra[0] != '\0') {
                phimTatTraSach = true;
            }

            // Delete: Bao mat cuon sach dang chon
            if (IsKeyPressed(KEY_DELETE) && stateMuonTra.selectedMaSachTra[0] != '\0') {
                phimTatBaoMat = true;
            }
        }
    }

    if (docGia != nullptr) {
        TheDocGia& docGiaHienTai = *docGia;
        float chieuCaoTheThongTin = (panelRect.height < 650.0f) ? 76.0f : 86.0f;
        Rectangle vungTheThongTin = { panelRect.x + 24, panelRect.y + 128.0f, panelRect.width - 48, chieuCaoTheThongTin };
        DrawRectangleRounded(vungTheThongTin, 0.1f, 6, C_PANEL_ALT);
        DrawRectangleRoundedLinesEx(vungTheThongTin, 0.1f, 6, 1.0f, C_PANEL_BORDER);

        char card[256];
        snprintf(card, sizeof(card), "Độc giả: %s %s   |   Mã thẻ: %d   |   Phái: %s",
                 docGiaHienTai.ho, docGiaHienTai.ten, docGiaHienTai.maThe, (strcmp(docGiaHienTai.phai, "Nu") == 0 ? "Nữ" : "Nam"));
        float coChuTheThongTin = (panelRect.width < 780.0f) ? 13.5f : 14.5f;
        DrawTextEx(fontInDam, card, { vungTheThongTin.x + 18, vungTheThongTin.y + 11 }, coChuTheThongTin, 1.0f, C_TEXT);
        Vector2 kichThuocChuThe = MeasureTextEx(fontInDam, card, coChuTheThongTin, 1.0f);
        if (vungTheThongTin.x + 18 + kichThuocChuThe.x + 115.0f < vungTheThongTin.x + vungTheThongTin.width) {
            Rectangle vungHuyHieuTrangThai = { vungTheThongTin.x + 18 + kichThuocChuThe.x + 12.0f, vungTheThongTin.y + 8.0f, 98.0f, 22.0f };
            GuiStatusPill(vungHuyHieuTrangThai, docGiaHienTai.trangThai == THE_HOAT_DONG ? "HOẠT ĐỘNG" : "BỊ KHÓA",
                          docGiaHienTai.trangThai == THE_HOAT_DONG ? PILL_SUCCESS : PILL_DANGER, 11.5f, true);
        }

        int soSach = demSachDangMuonDocGia(docGiaHienTai);
        snprintf(card, sizeof(card), "• Số sách đang mượn: %d / 3 cuốn", soSach);
        DrawTextEx(fontInDam, card, { vungTheThongTin.x + 18, vungTheThongTin.y + (chieuCaoTheThongTin < 80.0f ? 33.0f : 38.0f) }, 13.5f, 1.0f, C_TEXT);

        Date curDate = layNgayHienTai();
        char lyDo[150];
        bool duDieuKien = kiemTraDieuKienMuon(docGiaHienTai, curDate, lyDo, sizeof(lyDo));
        if (!duDieuKien) {
            DrawTextEx(fontInDam, lyDo, { vungTheThongTin.x + 18, vungTheThongTin.y + (chieuCaoTheThongTin < 80.0f ? 53.0f : 60.0f) }, 13.5f, 1.0f, C_DANGER);
        } else {
            int soLuongSachConDuocMuon = 3 - soSach;
            char duDieuKienStr[128];
            if (soLuongSachConDuocMuon == 3) {
                snprintf(duDieuKienStr, sizeof(duDieuKienStr), "• Độc giả đủ điều kiện — Còn nguyên hạn mức 3 cuốn sách.");
            } else {
                snprintf(duDieuKienStr, sizeof(duDieuKienStr), "• Độc giả đủ điều kiện — Còn được phép mượn thêm %d cuốn.", soLuongSachConDuocMuon);
            }
            DrawTextEx(fontInDam, duDieuKienStr, { vungTheThongTin.x + 18, vungTheThongTin.y + (chieuCaoTheThongTin < 80.0f ? 53.0f : 60.0f) }, 13.5f, 1.0f, C_SUCCESS);
        }

        // Bang liet ke sach dang muon
        float chieuRongBang = panelRect.width - 48.0f;
        float doRongCot_STT = 40.0f;
        float doRongCot_MaSach = 135.0f;
        float doRongCot_NgayMuon = 100.0f;
        float doRongCot_SoNgayGiu = 105.0f;
        float doRongCot_TinhTrang = 115.0f;
        float tongDoRongCotCoDinhMT = doRongCot_STT + doRongCot_MaSach + doRongCot_NgayMuon + doRongCot_SoNgayGiu + doRongCot_TinhTrang;
        float doRongCot_TenSach = timMax(120.0f, chieuRongBang - tongDoRongCotCoDinhMT);

        float xCot_STT = panelRect.x + 24.0f + 10.0f;
        float xCot_MaSach = panelRect.x + 24.0f + doRongCot_STT;
        float xCot_TenSach = xCot_MaSach + doRongCot_MaSach;
        float xCot_NgayMuon = xCot_TenSach + doRongCot_TenSach;
        float xCot_SoNgayGiu = xCot_NgayMuon + doRongCot_NgayMuon;
        float xCot_TinhTrang = xCot_SoNgayGiu + doRongCot_SoNgayGiu;

        DrawTextEx(fontInDam, "DANH SÁCH SÁCH ĐỘC GIẢ ĐANG MƯỢN (CHỌN 1 CUỐN ĐỂ TRẢ HOẶC BÁO MẤT):", { panelRect.x + 24, panelRect.y + 214 }, 13.5f, 1.0f, C_WARNING);

        int yBangSachDangMuon = (int)panelRect.y + 236;
        DrawRectangleRounded({ panelRect.x + 24.0f, (float)yBangSachDangMuon, panelRect.width - 48.0f, 28.0f }, 0.25f, 6, C_SIDEBAR);
        DrawTextEx(fontInDam, "STT", { xCot_STT, (float)yBangSachDangMuon + 6 }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(fontInDam, "Mã Sách", { xCot_MaSach, (float)yBangSachDangMuon + 6 }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(fontInDam, "Tên Sách", { xCot_TenSach, (float)yBangSachDangMuon + 6 }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(fontInDam, "Ngày Mượn", { xCot_NgayMuon, (float)yBangSachDangMuon + 6 }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(fontInDam, "Số Ngày Giữ", { xCot_SoNgayGiu, (float)yBangSachDangMuon + 6 }, 13.5f, 1.0f, C_TEXT);
        DrawTextEx(fontInDam, "Tình Trạng", { xCot_TinhTrang, (float)yBangSachDangMuon + 6 }, 13.5f, 1.0f, C_TEXT);

        MuonTra dsMuonHienTai[10];
        int soLuongHienThi = layDanhSachMuonHienTai(docGiaHienTai, dsMuonHienTai, 10);
        for (int rowIdx = 0; rowIdx < soLuongHienThi; ++rowIdx) {
            const MuonTra& p = dsMuonHienTai[rowIdx];
            int yHang = yBangSachDangMuon + 32 + rowIdx * 30;
            Rectangle vungHang = { panelRect.x + 24, (float)yHang, panelRect.width - 48, 28.0f };
            bool dongDangChon = (strcmp(stateMuonTra.selectedMaSachTra, p.maSach) == 0);
            bool chuotTrenMenuGoiY = (stateMuonTra.activeInputId == 40 && CheckCollisionPointRec(toaDoChuot, vungMenuGoiYDocGia)) ||
                                     (stateMuonTra.activeInputId == 41 && CheckCollisionPointRec(toaDoChuot, vungMenuGoiYSach));
            bool chuotTrenHang = !IsUIInputBlocked() && CheckCollisionPointRec(toaDoChuot, vungHang) && !hopThoaiHienTrongKhungNay && !chuotTrenMenuGoiY;

            Color bg = dongDangChon ? C_SELECTED_BG : (rowIdx % 2 ? C_PANEL_ALT : C_PANEL);
            if (chuotTrenHang && !dongDangChon) {
                bg = GetRowHoverBg(bg);
            }

            if (chuotTrenHang && IsMouseClickAvailable(MOUSE_BUTTON_LEFT)) {
                ConsumeMouseClick(MOUSE_BUTTON_LEFT);
                saoChepChuoi(stateMuonTra.selectedMaSachTra, p.maSach, MAX_MASACH);
            }

            DrawRectangleRounded(vungHang, 0.25f, 6, bg);
            if (dongDangChon) {
                DrawRectangleRoundedLinesEx(vungHang, 0.25f, 6, 1.0f, C_SELECTED_BORDER);
            }

            char num[16];
            snprintf(num, sizeof(num), "%d", rowIdx + 1);
            DrawTextEx(fontInDam, num, { xCot_STT, (float)yHang + 5 }, 13.5f, 1.0f, C_TEXT);
            DrawTextEx(fontInDam, p.maSach, { xCot_MaSach, (float)yHang + 5 }, 13.5f, 1.0f, (p.trangThai == MUON_LAM_MAT) ? C_DANGER : C_TEXT);

            char tenSach[MAX_TENSACH] = "";
            layTenSachTheoMa(dsDauSach, p.maSach, tenSach, sizeof(tenSach));
            float doRongToiDaTenSach = doRongCot_TenSach - 12.0f;
            char tenSachRutGon[MAX_TENSACH];
            catNganChuoiUTF8(tenSach, tenSachRutGon, sizeof(tenSachRutGon), fontInDam, 13.5f, doRongToiDaTenSach);
            DrawTextEx(fontInDam, tenSachRutGon, { xCot_TenSach, (float)yHang + 5 }, 13.5f, 1.0f, C_TEXT);

            char strNgayMuon[20];
            dinhDangNgay(p.ngayMuon, strNgayMuon, sizeof(strNgayMuon));
            DrawTextEx(fontInDam, strNgayMuon, { xCot_NgayMuon, (float)yHang + 5 }, 13.5f, 1.0f, C_TEXT);

            if (p.trangThai == MUON_LAM_MAT) {
                DrawTextEx(fontInDam, "Đã báo mất", { xCot_SoNgayGiu, (float)yHang + 5 }, 13.5f, 1.0f, C_DANGER);
                Rectangle vungHuyHieuTrangThai = { xCot_TinhTrang, (float)yHang + 3.0f, timMin(doRongCot_TinhTrang - 6.0f, 110.0f), 22.0f };
                GuiStatusPill(vungHuyHieuTrangThai, "MẤT (ĐỀN BÙ)", PILL_DANGER, 11.5f, true);
            } else {
                int soNgayDaGiu = khoangCachNgay(p.ngayMuon, curDate);
                int soNgayQuaHan = tinhSoNgayQuaHan(p.ngayMuon, curDate);
                snprintf(num, sizeof(num), "%d ngày", soNgayDaGiu);
                DrawTextEx(fontInDam, num, { xCot_SoNgayGiu, (float)yHang + 5 }, 13.5f, 1.0f, C_TEXT);

                Rectangle vungHuyHieuTrangThai = { xCot_TinhTrang, (float)yHang + 3.0f, timMin(doRongCot_TinhTrang - 6.0f, 110.0f), 22.0f };
                if (soNgayQuaHan > 0) {
                    char strQuaHan[32];
                    snprintf(strQuaHan, sizeof(strQuaHan), "Quá hạn %d ngày", soNgayQuaHan);
                    GuiStatusPill(vungHuyHieuTrangThai, strQuaHan, PILL_DANGER, 11.5f, true);
                } else {
                    GuiStatusPill(vungHuyHieuTrangThai, "Trong hạn", PILL_SUCCESS, 11.5f, true);
                }
            }
        }

        if (soLuongHienThi == 0) {
            DrawTextEx(fontInDam, "Độc giả hiện không mượn cuốn sách nào.", { xCot_STT, (float)yBangSachDangMuon + 38 }, 14, 1.0f, C_TEXT);
        }

        // 2 Khung thao tac ben duoi
        float yDayBang = (float)yBangSachDangMuon + 32.0f + timMax(1, soLuongHienThi) * 30.0f + 16.0f;
        float yThaoTacMuonTra = timMax(yDayBang, panelRect.y + panelRect.height - 150.0f);
        DrawLine((int)panelRect.x + 24, (int)yThaoTacMuonTra - 8, (int)panelRect.x + (int)panelRect.width - 24, (int)yThaoTacMuonTra - 8, C_PANEL_BORDER);

        float nuaRongThaoTac = (panelRect.width - 48.0f - 24.0f) / 2.0f;
        float xKhungMuon = panelRect.x + 24.0f;
        float xKhungTra = xKhungMuon + nuaRongThaoTac + 24.0f;

        // Khung Muon Sach (Trai)
        DrawTextEx(fontInDam, "THAO TÁC MƯỢN SÁCH MỚI:", { xKhungMuon, yThaoTacMuonTra + 8 }, 14, 1.0f, C_PRIMARY);
        DrawTextEx(fontInDam, (nuaRongThaoTac < 360.0f) ? "Mã sách:" : "Mã sách (ISBN-XX):", { xKhungMuon, yThaoTacMuonTra + 32 }, 13.0f, 1.0f, C_TEXT);
        float doRongONhapMaSach = timMax(150.0f, nuaRongThaoTac * 0.48f);
        Rectangle vungNhapMaSach = { xKhungMuon, yThaoTacMuonTra + 52, doRongONhapMaSach, 34 };

        if (stateMuonTra.activeInputId == 41 && !hopThoaiHienTrongKhungNay) {
            timGoiYSach(dsDauSach, stateMuonTra.maSachMuon, dsGoiYSach, MAX_SUGGEST_SACH, soGoiYSach);
        }

        float chieuRongMenuGoiYSach = timMax(doRongONhapMaSach, 480.0f);
        chieuCaoHangGoiYSach = 34.0f;
        float chieuCaoMenuGoiYSach = (soGoiYSach > 0 ? (float)soGoiYSach * chieuCaoHangGoiYSach + 8.0f : 38.0f);
        float toaDoYMenuGoiYSach = vungNhapMaSach.y - chieuCaoMenuGoiYSach - 4.0f;
        vungMenuGoiYSach = { vungNhapMaSach.x, toaDoYMenuGoiYSach, chieuRongMenuGoiYSach, chieuCaoMenuGoiYSach };

        if (stateMuonTra.activeInputId == 41) {
            if (CheckCollisionPointRec(toaDoChuot, vungMenuGoiYSach)) {
                float toaDoYTuongDoi = toaDoChuot.y - (vungMenuGoiYSach.y + 4.0f);
                if (toaDoYTuongDoi >= 0) {
                    int chiMucHover = (int)(toaDoYTuongDoi / chieuCaoHangGoiYSach);
                    if (chiMucHover >= 0 && chiMucHover < soGoiYSach) {
                        stateMuonTra.suggestHoverIdx = chiMucHover;
                        if (!IsUIInputBlocked() && IsMouseClickAvailable(MOUSE_BUTTON_LEFT)) {
                            ConsumeMouseClick(MOUSE_BUTTON_LEFT);
                            saoChepChuoi(stateMuonTra.maSachMuon, dsGoiYSach[chiMucHover].maSach, MAX_MASACH);
                            stateMuonTra.activeInputId = -1;
                            stateMuonTra.suggestHoverIdx = -1;
                        }
                    }
                }
            } else if (!IsUIInputBlocked() && !CheckCollisionPointRec(toaDoChuot, vungNhapMaSach) && IsMouseClickAvailable(MOUSE_BUTTON_LEFT)) {
                ConsumeMouseClick(MOUSE_BUTTON_LEFT);
                stateMuonTra.activeInputId = -1;
                stateMuonTra.suggestHoverIdx = -1;
            }

            if (stateMuonTra.activeInputId == 41) {
                if (IsKeyPressed(KEY_ESCAPE)) {
                    stateMuonTra.activeInputId = -1;
                    stateMuonTra.suggestHoverIdx = -1;
                }
                if (IsKeyPressed(KEY_DOWN)) {
                    stateMuonTra.suggestHoverIdx++;
                    if (soGoiYSach > 0 && stateMuonTra.suggestHoverIdx >= soGoiYSach) stateMuonTra.suggestHoverIdx = 0;
                }
                if (IsKeyPressed(KEY_UP)) {
                    stateMuonTra.suggestHoverIdx--;
                    if (soGoiYSach > 0 && stateMuonTra.suggestHoverIdx < 0) stateMuonTra.suggestHoverIdx = soGoiYSach - 1;
                }
                if (IsEnterPressed() && stateMuonTra.suggestHoverIdx >= 0 && stateMuonTra.suggestHoverIdx < soGoiYSach) {
                    saoChepChuoi(stateMuonTra.maSachMuon, dsGoiYSach[stateMuonTra.suggestHoverIdx].maSach, MAX_MASACH);
                    stateMuonTra.activeInputId = -1;
                    stateMuonTra.suggestHoverIdx = -1;
                }
            }
        }

        GuiTextInput(vungNhapMaSach, stateMuonTra.maSachMuon, MAX_MASACH, 41, stateMuonTra.activeInputId, "Nhập mã sách...");

        DrawTextEx(fontInDam, (nuaRongThaoTac < 360.0f) ? "Ngày mượn:" : "Ngày mượn (DD/MM/YYYY):", { xKhungMuon + doRongONhapMaSach + 12, yThaoTacMuonTra + 32 }, 13.0f, 1.0f, C_TEXT);
        float doRongONhapNgayMuon = timMax(120.0f, nuaRongThaoTac - doRongONhapMaSach - 12);
        float doRongNutLich = 42.0f;
        float doRongTruongNgayMuon = doRongONhapNgayMuon - doRongNutLich - 6.0f;
        GuiTextInput({ xKhungMuon + doRongONhapMaSach + 12, yThaoTacMuonTra + 52, doRongTruongNgayMuon, 34 }, stateMuonTra.ngayMuon, (int)sizeof(stateMuonTra.ngayMuon), 42, stateMuonTra.activeInputId, "DD/MM/YYYY");
        Rectangle vungNutLichMuon = { xKhungMuon + doRongONhapMaSach + 12 + doRongTruongNgayMuon + 6.0f, yThaoTacMuonTra + 52, doRongNutLich, 34.0f };
        if (GuiButton(vungNutLichMuon, "Lịch", C_PANEL_ALT, C_PRIMARY, 13.5f, true, 0.35f)) {
            OpenDatePicker(stateMuonTra.ngayMuon, vungNutLichMuon);
        }

        bool thucHienMuon = GuiButton({ xKhungMuon, yThaoTacMuonTra + 96, timMin(220.0f, nuaRongThaoTac), 36 }, "Xác Nhận Mượn Sách", C_PRIMARY, C_TEXT, 14, true, 0.35f, !duDieuKien);
        if ((stateMuonTra.activeInputId == 41 || stateMuonTra.activeInputId == 42) && IsEnterPressed() && duDieuKien) thucHienMuon = true;
        if (thucHienMuon && duDieuKien) {
            xoaKhoangTrangDauCuoi(stateMuonTra.maSachMuon);
            loaiBoKyTuPhanTach(stateMuonTra.maSachMuon);

            if (stateMuonTra.maSachMuon[0] == '\0') {
                showPopup(POPUP_ERROR, "Lỗi", "Vui lòng nhập hoặc chọn mã cuốn sách cần mượn (ví dụ: 978-604-01-01)!");
            } else {
                Date dMuon;
                if (!docNgayTuChuoi(stateMuonTra.ngayMuon, dMuon)) {
                    showPopup(POPUP_ERROR, "Lỗi", "Định dạng ngày mượn không hợp lệ (DD/MM/YYYY)!");
                } else {
                    char thongBaoLoi[MAX_THONGBAOLOI] = "";
                    if (thucHienMuonSach(rootDocGia, dsDauSach, stateMuonTra.checkedMaThe, stateMuonTra.maSachMuon, dMuon, thongBaoLoi, sizeof(thongBaoLoi))) {
                        showPopup(POPUP_SUCCESS, "Thành Công",
                                  "Đã ghi nhận mượn sách thành công!\nQuy định: Thời gian mượn tối đa là 7 ngày.");
                        stateMuonTra.maSachMuon[0] = '\0';
                    } else {
                        showPopup(POPUP_ERROR, "Lỗi", thongBaoLoi[0] != '\0' ? thongBaoLoi : "Không thể ghi nhận mượn sách!");
                    }
                }
            }
        }

        // Khung Tra / Bao Mat Sach (Phai)
        bool laSachDaBaoMat = (stateMuonTra.selectedMaSachTra[0] != '\0' && laSachBaoMat(docGiaHienTai, stateMuonTra.selectedMaSachTra));

        if (laSachDaBaoMat) {
            DrawTextEx(fontInDam, "XỬ LÝ SÁCH BÁO MẤT (BỒI THƯỜNG / ĐỀN SÁCH):", { xKhungTra, yThaoTacMuonTra + 8 }, 14, 1.0f, C_DANGER);
            char chuoiSachDaChon[128];
            snprintf(chuoiSachDaChon, sizeof(chuoiSachDaChon), "Sách đã chọn: %s (ĐÃ BÁO MẤT)", stateMuonTra.selectedMaSachTra);
            DrawTextEx(fontInDam, chuoiSachDaChon, { xKhungTra, yThaoTacMuonTra + 32 }, 13, 1.0f, C_DANGER);
            DrawTextEx(fontInDam, "Vui lòng thu tiền bồi hoàn từ độc giả và nhấn xác nhận để mở khóa thẻ.", { xKhungTra, yThaoTacMuonTra + 58 }, 13.0f, 1.0f, C_TEXT);

            bool thucHienBoiThuong = GuiButton({ xKhungTra, yThaoTacMuonTra + 96, timMin(240.0f, nuaRongThaoTac), 36 }, "Xác Nhận Đã Bồi Thường", C_SUCCESS, C_TEXT, 14, true, 0.35f);
            if (phimTatTraSach) thucHienBoiThuong = true;
            if (thucHienBoiThuong) {
                char maSachCopy[MAX_MASACH];
                saoChepChuoi(maSachCopy, stateMuonTra.selectedMaSachTra, sizeof(maSachCopy));
                int maTheDocGia = stateMuonTra.checkedMaThe;
                char tenSach[MAX_TENSACH] = "";
                layTenSachTheoMa(dsDauSach, maSachCopy, tenSach, sizeof(tenSach));
                char msg[512];
                snprintf(msg, sizeof(msg),
                         "Xác nhận độc giả đã BỒI THƯỜNG / ĐỀN BÙ đầy đủ cuốn sách sau?\n"
                         "• Mã sách: %s\n"
                         "• Tên sách: %s\n"
                         "• Độc giả: %s %s (Mã thẻ: %d)\n\n"
                         "Sau khi xác nhận, tình trạng phạt nợ sách mất sẽ được xóa và quyền mượn sách của độc giả sẽ được khôi phục.",
                         maSachCopy, tenSach, docGia->ho, docGia->ten, maTheDocGia);

                showConfirmBoiThuongSach(&rootDocGia, &stateMuonTra, maTheDocGia, maSachCopy, "Xác Nhận Bồi Thường", msg, "Xác Nhận", "Hủy Bỏ");
            }
        } else {
            DrawTextEx(fontInDam, "THAO TÁC TRẢ / BÁO MẤT SÁCH ĐÃ CHỌN:", { xKhungTra, yThaoTacMuonTra + 8 }, 14, 1.0f, C_WARNING);
            char chuoiSachDaChon[128];
            snprintf(chuoiSachDaChon, sizeof(chuoiSachDaChon), "Sách đã chọn: %s", stateMuonTra.selectedMaSachTra[0] != '\0' ? stateMuonTra.selectedMaSachTra : "(Chưa chọn cuốn nào)");
            DrawTextEx(fontInDam, chuoiSachDaChon, { xKhungTra, yThaoTacMuonTra + 32 }, 13, 1.0f, stateMuonTra.selectedMaSachTra[0] != '\0' ? C_TEXT : C_MUTED);

            DrawTextEx(fontInDam, "Ngày trả / báo mất:", { xKhungTra, yThaoTacMuonTra + 58 }, 13.5f, 1.0f, C_TEXT);
            float doRongTruongNgayTra = 115.0f;
            GuiTextInput({ xKhungTra + 135.0f, yThaoTacMuonTra + 52, doRongTruongNgayTra, 32 }, stateMuonTra.ngayTra, (int)sizeof(stateMuonTra.ngayTra), 43, stateMuonTra.activeInputId, "DD/MM/YYYY");
            Rectangle vungNutLichTra = { xKhungTra + 135.0f + doRongTruongNgayTra + 6.0f, yThaoTacMuonTra + 52, doRongNutLich, 32.0f };
            if (GuiButton(vungNutLichTra, "Lịch", C_PANEL_ALT, C_PRIMARY, 13.5f, true, 0.35f)) {
                OpenDatePicker(stateMuonTra.ngayTra, vungNutLichTra);
            }

            float doRongNutTra = timMin(130.0f, (nuaRongThaoTac - 12.0f) * 0.46f);
            float doRongNutBaoMat = timMin(150.0f, (nuaRongThaoTac - 12.0f) * 0.54f);
            bool thucHienTra = GuiButton({ xKhungTra, yThaoTacMuonTra + 96, doRongNutTra, 36 }, "Trả Sách", C_SUCCESS, C_TEXT, 14, true, 0.35f);
            if (stateMuonTra.activeInputId == 43 && IsEnterPressed()) thucHienTra = true;
            if (phimTatTraSach) thucHienTra = true;
            if (thucHienTra) {
                Date dTra;
                if (stateMuonTra.selectedMaSachTra[0] == '\0') {
                    showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng click chọn 1 cuốn sách trong bảng trên để trả!");
                } else if (!docNgayTuChuoi(stateMuonTra.ngayTra, dTra)) {
                    showPopup(POPUP_ERROR, "Lỗi", "Định dạng ngày trả không hợp lệ (DD/MM/YYYY)!");
                } else {
                    int soNgayQuaHan = 0;
                    char thongBaoLoi[MAX_THONGBAOLOI] = "";
                    if (thucHienTraSach(rootDocGia, dsDauSach, stateMuonTra.checkedMaThe, stateMuonTra.selectedMaSachTra, dTra, soNgayQuaHan, thongBaoLoi, sizeof(thongBaoLoi))) {
                        if (soNgayQuaHan > 0) {
                            char msg[MAX_THONGBAOLOI];
                            snprintf(msg, sizeof(msg), "Trả sách thành công nhưng bị QUÁ HẠN %d ngày!\nVui lòng nhắc nhở độc giả.", soNgayQuaHan);
                            showPopup(POPUP_WARNING, "Cảnh Báo", msg);
                        } else {
                            showPopup(POPUP_SUCCESS, "Thành Công", "Độc giả đã trả sách đúng hạn thành công!");
                        }
                        stateMuonTra.selectedMaSachTra[0] = '\0';
                    } else {
                        showPopup(POPUP_ERROR, "Lỗi", thongBaoLoi[0] != '\0' ? thongBaoLoi : "Không thể thực hiện trả sách!");
                    }
                }
            }

            bool thucHienBaoMat = GuiButton({ xKhungTra + doRongNutTra + 12.0f, yThaoTacMuonTra + 96, doRongNutBaoMat, 36 }, "Báo Mất Sách", C_DANGER, C_TEXT, 14, true, 0.35f);
            if (phimTatBaoMat) thucHienBaoMat = true;
            if (thucHienBaoMat) {
                Date dMat;
                if (stateMuonTra.selectedMaSachTra[0] == '\0') {
                    showPopup(POPUP_WARNING, "Cảnh Báo", "Vui lòng click chọn 1 cuốn sách trong bảng trên để báo mất!");
                } else if (!docNgayTuChuoi(stateMuonTra.ngayTra, dMat)) {
                    showPopup(POPUP_ERROR, "Lỗi", "Định dạng ngày báo mất không hợp lệ (DD/MM/YYYY)!");
                } else {
                    char tenSach[MAX_TENSACH] = "";
                    layTenSachTheoMa(dsDauSach, stateMuonTra.selectedMaSachTra, tenSach, sizeof(tenSach));
                    char maSachCopy[MAX_MASACH];
                    saoChepChuoi(maSachCopy, stateMuonTra.selectedMaSachTra, sizeof(maSachCopy));
                    int maTheDocGia = stateMuonTra.checkedMaThe;

                    char msg[512];
                    snprintf(msg, sizeof(msg),
                             "Bạn có chắc chắn muốn ghi nhận BÁO MẤT cuốn sách sau?\n"
                             "• Mã sách: %s\n"
                             "• Tên sách: %s\n"
                             "• Độc giả mượn: %s %s (Mã thẻ: %d)\n"
                             "• Ngày báo mất: %02d/%02d/%04d",
                             maSachCopy, tenSach, docGia->ho, docGia->ten, maTheDocGia,
                             dMat.ngay, dMat.thang, dMat.nam);

                    showConfirmBaoMatSach(&rootDocGia, &dsDauSach, &stateMuonTra, maTheDocGia, maSachCopy, dMat, "Cảnh Báo", msg, "Xác Nhận", "Hủy Bỏ");
                }
            }
        }
    } else if (stateMuonTra.checkedMaThe > 0) {
        showPopup(POPUP_ERROR, "Lỗi", "Mã thẻ độc giả không tồn tại trên hệ thống!");
        stateMuonTra.checkedMaThe = -1;
    } else {
        // Khung huong dan quy trinh khi chua tra cuu the doc gia
        float yKhungHuongDan = panelRect.y + 130.0f;
        float chieuCaoKhungHuongDan = timMax(240.0f, panelRect.height - 150.0f);
        Rectangle vungKhungHuongDan = { panelRect.x + 24.0f, yKhungHuongDan, panelRect.width - 48.0f, chieuCaoKhungHuongDan };
        DrawRectangleRounded(vungKhungHuongDan, 0.06f, 6, C_PANEL_ALT);
        DrawRectangleRoundedLinesEx(vungKhungHuongDan, 0.06f, 6, 1.0f, C_PANEL_BORDER);

        DrawTextEx(fontInDam, "QUY TRÌNH QUẢN LÝ MƯỢN & TRẢ SÁCH THƯ VIỆN", { vungKhungHuongDan.x + 24.0f, vungKhungHuongDan.y + 20.0f }, 16.0f, 1.0f, C_PRIMARY);
        DrawTextEx(fontMacDinh, "Vui lòng tra cứu Mã thẻ độc giả ở trên để bắt đầu giao dịch mượn, trả hoặc báo mất sách.", { vungKhungHuongDan.x + 24.0f, vungKhungHuongDan.y + 45.0f }, 13.5f, 1.0f, C_MUTED);
        DrawLine((int)vungKhungHuongDan.x + 20, (int)vungKhungHuongDan.y + 70, (int)(vungKhungHuongDan.x + vungKhungHuongDan.width - 20), (int)vungKhungHuongDan.y + 70, C_PANEL_BORDER);

        float yMucHuongDan = vungKhungHuongDan.y + 86.0f;
        const char* tieuDeCacBuoc[4] = {
            "1. Tra cứu thẻ độc giả:",
            "2. Quy định mượn sách:",
            "3. Thao tác trả & báo mất:",
            "4. Phím tắt thao tác nhanh:"
        };
        const char* moTaCacBuoc[4] = {
            "Gõ mã thẻ (1..10000) hoặc gõ họ tên độc giả để xem danh sách gợi ý tự động, sau đó bấm 'Tra Cứu Thẻ' (hoặc Enter).",
            "Mỗi độc giả được mượn tối đa 3 cuốn sách cùng lúc. Thời hạn mượn là 7 ngày. Quá hạn sẽ bị chặn quyền mượn mới.",
            "Chọn cuốn sách trong bảng danh sách đang mượn để Trả sách (tính quá hạn tự động) hoặc Báo mất sách (để thanh lý và đền bù).",
            "Phím F1: Bảng phím tắt toàn hệ thống; Ctrl+F: Nhảy vào ô mã thẻ; Enter: Tra cứu/Xác nhận; ESC: Đóng gợi ý/Hủy bỏ."
        };

        for (int s = 0; s < 4 && yMucHuongDan + 36.0f < vungKhungHuongDan.y + vungKhungHuongDan.height; ++s) {
            DrawTextEx(fontInDam, tieuDeCacBuoc[s], { vungKhungHuongDan.x + 24.0f, yMucHuongDan }, 14.0f, 1.0f, C_TEXT);
            DrawTextEx(fontMacDinh, moTaCacBuoc[s], { vungKhungHuongDan.x + 24.0f, yMucHuongDan + 20.0f }, 13.0f, 1.0f, C_MUTED);
            yMucHuongDan += 48.0f;
        }
    }

    // ========================================================================
    // VE MENU GOI Y (Hien thi tren cung)
    // ========================================================================
    if (stateMuonTra.activeInputId == 40 && !hopThoaiHienTrongKhungNay) {
        veGoiYDocGia(vungMenuGoiYDocGia, chieuCaoHangGoiYDocGia, dsGoiYDocGia, soGoiYDocGia, stateMuonTra.suggestHoverIdx);
    }
    if (stateMuonTra.activeInputId == 41 && !hopThoaiHienTrongKhungNay) {
        veGoiYSach(vungMenuGoiYSach, chieuCaoHangGoiYSach, dsGoiYSach, soGoiYSach, stateMuonTra.suggestHoverIdx);
    }
}

#endif // UI_TAB_MUONTRA_H
