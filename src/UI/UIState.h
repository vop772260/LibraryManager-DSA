#pragma once
#ifndef UI_STATE_H
#define UI_STATE_H

#include "../Library/Config.h"

// ============================================================================
// File: UIState.h - Trang thai hoat dong (State) cua cac module giao dien
// ============================================================================

// Trang thai Tab Quan ly Doc Gia
struct StateDocGia {
    bool isAdding = false;          // Mo hang them moi
    int  editingMaThe = -1;         // Ma the dang sua (-1 neu khong sua)
    int  editingField = -1;
    int  selectedMaThe = -1;        // Ma the dong dang chon

    // Du lieu dem
    char editHo[MAX_HO] = "";
    char editTen[MAX_TEN] = "";
    int  editPhai = 0;              // 0: Nam, 1: Nu
    int  editTrangThai = 1;         // 0: Khoa, 1: Hoat dong

    int  sortMode = 0;              // 0: Ma the tang dan, 1: Ten + Ho tang dan
    bool sortDropdownOpen = false;  // Mo menu sap xep
    bool phaiDropdownOpen = false;      // Mo menu chon phai (Nam/Nu)
    bool trangThaiDropdownOpen = false; // Mo menu chon trang thai the

    // Bo loc da truong (Multi-field filter)
    char filterMaThe[MAX_MADOCGIA] = "";    // Loc theo ma the (toi da 5 chu so)
    char filterHo[MAX_HO] = "";         // Loc theo ho dem
    char filterTen[MAX_TEN] = "";       // Loc theo ten
    int  filterPhai = 0;                // 0: Tat ca, 1: Nam, 2: Nu
    bool filterPhaiOpen = false;
    int  filterTrangThai = 0;           // 0: Tat ca, 1: Hoat dong, 2: Bi khoa
    bool filterTrangThaiOpen = false;
    int  filterMuon = 0;                // 0: Tat ca, 1: Dang muon, 2: Khong muon
    bool filterMuonOpen = false;

    int  currentPage = 0;
    const int pageSize = 10;
    int  activeInputId = -1;
    int  contextTargetMaThe = -1;
    int  contextTargetField = -1;
    bool dirty = true;
    int  lastSortMode = -1;
};

// Trang thai Tab Quan ly Dau Sach
struct StateDauSach {
    bool isAdding = false;              // Mo hang them moi
    int  selectedIdx = -1;              // Dong dang chon
    char editingISBN[MAX_ISBN] = "";    // ISBN dang sua
    int  editingField = -1;
    int  viewMode = 0;                  // 0: Ten sach tang dan, 1: Theo the loai
    bool viewDropdownOpen = false;      // Mo menu che do xem
    char tuKhoaTim[MAX_TENSACH] = "";

    // Bo loc da truong (Multi-field filter)
    char filterISBN[MAX_ISBN] = "";         // Loc theo ISBN (toi da 17 ky tu)
    char filterTenSach[MAX_TENSACH] = "";   // Loc theo ten sach
    char filterTheLoai[MAX_THELOAI] = "";   // Loc theo the loai
    char filterTacGia[MAX_TACGIA] = "";     // Loc theo tac gia
    char filterNamXB[6] = "";               // Loc theo nam XB (4 chu so)
    char filterSoTrang[7] = "";             // Loc theo so trang (toi da 6 chu so)
    int  filterTinhTrang = 0;               // 0: Tat ca, 1: Con sach, 2: Het sach
    bool filterTinhTrangOpen = false;

    // Du lieu dem khi them moi
    char addISBN[MAX_ISBN] = "";
    char addTenSach[MAX_TENSACH] = "";
    char addSoTrang[7] = "";
    char addTacGia[MAX_TACGIA] = "";
    char addNamXB[6] = "";
    char addTheLoai[MAX_THELOAI] = "";
    char addSoLuong[5] = "0";
    char addViTri[MAX_VITRI] = "A-01";

    // Du lieu dem khi sua truc tiep dau sach
    char editTenSach[MAX_TENSACH] = "";
    char editTheLoai[MAX_THELOAI] = "";
    char editTacGia[MAX_TACGIA] = "";
    char editNamXB[6] = "";
    char editSoTrang[7] = "";

    bool showDMSModal = false;          // Modal xem chi tiet danh muc sach
    bool dmsModalOpenedThisFrame = false;
    bool dmsWaitingMouseRelease = false;
    float dmsModalCooldown = 0.0f;
    float dmsModalAnim = 0.0f;          // Tien trinh hoat hoa xuat hien modal DMS
    int  selectedDmsIdx = -1;           // Ban sao sach dang chon trong modal DMS
    char addDmsSoLuong[5] = "1";
    char addDmsViTri[MAX_VITRI] = "A-01";

    int  currentPage = 0;
    const int pageSize = 10;
    int  activeInputId = -1;
    int  contextTargetIdx = -1;
    int  contextTargetField = -1;
    int  contextMenuKind = 0;
    char contextTargetMaSach[MAX_MASACH] = "";
    bool dirty = true;
    int  lastViewMode = -1;
    int  dmsPage = 0;
    int  dmsPageSize = 10;
};

// Trang thai Tab Muon Tra Sach
struct StateMuonTra {
    char maThe[MAX_MADOCGIA] = "";
    int  checkedMaThe = -1;
    char maSachMuon[MAX_MASACH] = "";
    char ngayMuon[12] = "";
    char selectedMaSachTra[MAX_MASACH] = "";
    char ngayTra[12] = "";
    int  activeInputId = -1;
    int  suggestHoverIdx = -1;      // Chi muc dang hover trong danh sach goi y
};

// Trang thai Tab Tong Quan & Bao Cao
struct StateTongQuan {
    bool showFullOverdueModal = false;  // Man hinh rieng xem toan bo doc gia qua han
    bool overdueModalOpenedThisFrame = false;
    bool overdueWaitingMouseRelease = false;
    float overdueModalCooldown = 0.0f;
    float overdueModalAnim = 0.0f;      // Tien trinh hoat hoa xuat hien modal qua han
    int  overduePage = 0;
    int  overduePageSize = 10;
    bool dirty = true;
    int  tongDocGia = 0;
    int  theHoatDong = 0;
    int  theBiKhoa = 0;
    int  docGiaDangMuon = 0;
    int  tongSoSachDangMuon = 0;
    int  tongDauSach = 0;
    int  tongBanSao = 0;
    int  banSaoChoMuonDuoc = 0;
};

#endif // UI_STATE_H
