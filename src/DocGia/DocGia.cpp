#include "DocGia.h"
#include "../Library/Config.h"
#include <cmath>
#include "../Library/StringUtil.h"
#include <cstring>

// 1. TÌM KIẾM ĐỘC GIẢ THEO MÃ THẺ TRÊN CÂY BST

NodeDocGia* timKiemDocGia(TreeDocGia root, int maThe) {
    if (root == nullptr) return nullptr;
    if (root->data.maThe == maThe) return root;

    if (maThe < root->data.maThe) {
        return timKiemDocGia(root->pLeft, maThe);
    } else {
        return timKiemDocGia(root->pRight, maThe);
    }
}


// 2. PHÁT SINH SỐ NGUYÊN THEO TRUNG VỊ TỪNG TẦNG TỪ TRÁI SANG PHẢI (LEVEL-ORDER)

// Cấu trúc lưu khoảng giá trị phục vụ sinh số theo trung vị từng tầng (BFS dùng Queue)
struct KhoangGiaTri {
    int low;
    int high;
};

int* sinhSoNguyenTuDong(int low, int high) {
    int tongSo = high - low + 1;
    if (tongSo <= 0) return nullptr;

    int* danhSachSo = new int[tongSo];
    KhoangGiaTri* queue = new KhoangGiaTri[tongSo];
    int front = 0;
    int rear = 0;
    int index = 0;

    // Đưa khoảng ban đầu vào hàng đợi
    queue[rear++] = {low, high};

    // Duyệt theo thứ tự tầng (Level-order / BFS) từ trái sang phải
    while (front < rear) {
        KhoangGiaTri curr = queue[front++];
        int mid = curr.low + (curr.high - curr.low) / 2;
        danhSachSo[index++] = mid;

        // Nhánh con bên trái (thêm vào trước để duyệt từ trái sang phải)
        if (curr.low <= mid - 1) {
            queue[rear++] = {curr.low, mid - 1};
        }
        // Nhánh con bên phải
        if (mid + 1 <= curr.high) {
            queue[rear++] = {mid + 1, curr.high};
        }
    }

    delete[] queue;
    return danhSachSo;
}

// 3. QUẢN LÝ MẢNG MÃ THẺ VÀ PHÁT SINH MÃ THẺ TỰ ĐỘNG THEO TRUNG VỊ

int dsMaTheTrungVi[MAX_DOCGIA] = {0};
int conTroMaThe = 0;
bool daKhoiTaoDsMaThe = false;

void khoiTaoDanhSachMaThe() {
    if (daKhoiTaoDsMaThe) return;
    int* ds = sinhSoNguyenTuDong(1, MAX_DOCGIA);
    if (ds != nullptr) {
        for (int i = 0; i < MAX_DOCGIA; ++i) {
            dsMaTheTrungVi[i] = ds[i];
        }
        delete[] ds;
    }
    conTroMaThe = 0;
    daKhoiTaoDsMaThe = true;
}

int taoMaTheTuDong(TreeDocGia root) {
    khoiTaoDanhSachMaThe();
    if (conTroMaThe >= MAX_DOCGIA) {
        return -1;
    }

    while (conTroMaThe < MAX_DOCGIA) {
        int candidate = dsMaTheTrungVi[conTroMaThe++];
        if (timKiemDocGia(root, candidate) == nullptr) {
            return candidate;
        }
    }

    return -1;
}

// -----------------------------------------------------------------------------
// THUẬT TOÁN SCAPEGOAT TREE (CÂN BẰNG TỰ ĐỘNG)
// -----------------------------------------------------------------------------

const float SCAPEGOAT_ALPHA = 0.70f;
static int g_scapegoatN = -1;
static int g_scapegoatQ = -1;

void khoiTaoScapegoat(TreeDocGia root) {
    g_scapegoatN = demSoDocGia(root);
    g_scapegoatQ = g_scapegoatN;
}

static void trichNodeDocGiaLNR(NodeDocGia* root, NodeDocGia** list, int& count) {
    if (root == nullptr) return;
    trichNodeDocGiaLNR(root->pLeft, list, count);
    list[count++] = root;
    trichNodeDocGiaLNR(root->pRight, list, count);
}

static NodeDocGia* dungLaiCayCanBang(NodeDocGia** list, int low, int high) {
    if (low > high) return nullptr;
    int mid = low + (high - low) / 2;
    NodeDocGia* root = list[mid];
    root->pLeft = dungLaiCayCanBang(list, low, mid - 1);
    root->pRight = dungLaiCayCanBang(list, mid + 1, high);
    return root;
}

static void canBangCayCon(TreeDocGia* pRoot) {
    if (pRoot == nullptr || *pRoot == nullptr) return;
    int k = demSoDocGia(*pRoot);
    if (k <= 2) return;

    NodeDocGia** list = new (std::nothrow) NodeDocGia*[k];
    if (list == nullptr) return;

    int count = 0;
    trichNodeDocGiaLNR(*pRoot, list, count);
    *pRoot = dungLaiCayCanBang(list, 0, count - 1);
    delete[] list;
}

void canBangLaiCayDocGia(TreeDocGia& root) {
    canBangCayCon(&root);
    g_scapegoatN = demSoDocGia(root);
    g_scapegoatQ = g_scapegoatN;
}

static int tinhChieuSauToiDaChoPhep(int n) {
    if (n <= 1) return 1;
    return static_cast<int>(std::floor(std::log(n) / std::log(1.0f / SCAPEGOAT_ALPHA)));
}

// 4. THÊM NODE ĐỘC GIẢ VÀO CÂY BST (SCAPEGOAT TREE INSERT)

bool themDocGiaVaoCay(TreeDocGia* pRoot, NodeDocGia* p) {
    if (p == nullptr || pRoot == nullptr) return false;

    if (g_scapegoatN < 0) {
        khoiTaoScapegoat(*pRoot);
    }

    TreeDocGia* path[64];
    int depth = 0;

    TreeDocGia* curr = pRoot;
    while (*curr != nullptr) {
        if (depth < 64) {
            path[depth++] = curr;
        }
        if (p->data.maThe < (*curr)->data.maThe) {
            curr = &((*curr)->pLeft);
        } else if (p->data.maThe > (*curr)->data.maThe) {
            curr = &((*curr)->pRight);
        } else {
            return false;
        }
    }

    *curr = p;
    g_scapegoatN++;
    if (g_scapegoatN > g_scapegoatQ) {
        g_scapegoatQ = g_scapegoatN;
    }

    int hMax = tinhChieuSauToiDaChoPhep(g_scapegoatN);
    if (depth > hMax) {
        int sChild = 1;
        for (int i = depth - 1; i >= 0; --i) {
            TreeDocGia* pAncestor = path[i];
            int sParent = demSoDocGia(*pAncestor);
            if (static_cast<float>(sChild) > SCAPEGOAT_ALPHA * static_cast<float>(sParent)) {
                canBangCayCon(pAncestor);
                break;
            }
            sChild = sParent;
        }
    }

    return true;
}

// CHỨC NĂNG A: THÊM / XÓA / HIỆU CHỈNH ĐỘC GIẢ

// 1. Hàm thêm mới độc giả (dữ liệu được truyền vào qua tham số)

bool nhapVaoDocGia(TreeDocGia* pRoot, const char* ho, const char* ten, const char* phai, int* maTheOut, char* thongBaoLoi, int maxLen) {
    auto setErr = [&](const char* msg) {
        if (thongBaoLoi && maxLen > 0) saoChepChuoi(thongBaoLoi, msg, maxLen);
    };

    if (pRoot == nullptr) {
        setErr("Cây độc giả không hợp lệ!");
        return false;
    }

    if (ho == nullptr || ten == nullptr || phai == nullptr) {
        setErr("Dữ liệu độc giả không được để trống!");
        return false;
    }

    TheDocGia dg;
    dg.dsMuonTra = nullptr;

    // Tách họ và tên
    if (tachHoVaTen(ho, ten, dg.ho, MAX_HO, dg.ten, MAX_TEN) != TACH_TEN_OK) {
        setErr("Họ và tên độc giả không hợp lệ!");
        return false;
    }

    // Kiểm tra giới tính
    saoChepChuoi(dg.phai, phai, MAX_PHAI);
    xoaKhoangTrangDauCuoi(dg.phai);
    chuanHoaHoTen(dg.phai);

    if (strcmp(dg.phai, "Nam") != 0 && strcmp(dg.phai, "Nu") != 0) {
        setErr("Phái phải là 'Nam' hoặc 'Nu'!");
        return false;
    }

    int maThe = taoMaTheTuDong(*pRoot);
    if (maThe == -1) {
        setErr("Hệ thống đã hết mã thẻ khả dụng (con trỏ cấp mã thẻ đã đạt giới hạn tối đa 10.000)!");
        return false;
    }
    dg.maThe = maThe;

    // Trạng thái thẻ mặc định
    dg.trangThai = THE_HOAT_DONG;

    NodeDocGia* pNew = taoNodeDocGia(dg);
    if (pNew != nullptr && themDocGiaVaoCay(pRoot, pNew)) {
        if (maTheOut != nullptr) *maTheOut = maThe;
        return true;
    }
    if (pNew != nullptr) delete pNew;
    setErr("Không thể thêm độc giả vào cây BST!");
    return false;
}

// 2. Hàm phụ trợ tìm nút thế mạng cho thuật toán xóa nút có 2 con trên BST
void timNodeTheMang(NodeDocGia** p, NodeDocGia** q) {
    if ((*q)->pLeft != nullptr) {
        timNodeTheMang(p, &((*q)->pLeft));
    } else {
        (*p)->data = (*q)->data;
        *p = *q;
        *q = (*q)->pRight;
    }
}

// 3. Xóa độc giả theo Mã thẻ (Scapegoat Tree Delete)

static bool xoaDocGiaDeQuy(TreeDocGia* pRoot, int maThe) {
    if (*pRoot == nullptr) return false;

    if (maThe < (*pRoot)->data.maThe) {
        return xoaDocGiaDeQuy(&((*pRoot)->pLeft), maThe);
    } else if (maThe > (*pRoot)->data.maThe) {
        return xoaDocGiaDeQuy(&((*pRoot)->pRight), maThe);
    } else {
        NodeDocGia* pDel = *pRoot;
        for (NodeMuonTra* pMT = pDel->data.dsMuonTra; pMT != nullptr; pMT = pMT->pNext) {
            if (pMT->data.trangThai == MUON_DANG_MUON) {
                return false;
            }
        }

        if ((*pRoot)->pLeft == nullptr) {
            *pRoot = (*pRoot)->pRight;
        } else if ((*pRoot)->pRight == nullptr) {
            *pRoot = (*pRoot)->pLeft;
        } else {
            // Nút có 2 con: Tìm node thế mạng bên nhánh phải
            timNodeTheMang(&pDel, &((*pRoot)->pRight));
        }

        giaiPhongMuonTra(pDel->data.dsMuonTra);
        delete pDel;
        return true;
    }
}

bool xoaDocGiaTheoMa(TreeDocGia* pRoot, int maThe) {
    if (pRoot == nullptr || *pRoot == nullptr) return false;

    if (g_scapegoatN < 0) {
        khoiTaoScapegoat(*pRoot);
    }

    bool thanhCong = xoaDocGiaDeQuy(pRoot, maThe);
    if (thanhCong) {
        g_scapegoatN--;
        // Điều kiện tái cân bằng Scapegoat sau khi xóa: n < alpha * q
        if (g_scapegoatN < static_cast<int>(SCAPEGOAT_ALPHA * static_cast<float>(g_scapegoatQ))) {
            canBangLaiCayDocGia(*pRoot);
        }
    }
    return thanhCong;
}

// 4. Hiệu chỉnh thông tin độc giả (Không cho sửa Mã thẻ)

bool hieuChinhDocGia(TreeDocGia root, int maThe, const char* ho, const char* ten, const char* phai, int trangThai) {
    NodeDocGia* pNode = timKiemDocGia(root, maThe);
    if (pNode == nullptr) {
        return false; // Không tìm thấy độc giả
    }

  
    char tempPhai[MAX_PHAI];
    tempPhai[0] = '\0';
    if (phai != nullptr) {
        saoChepChuoi(tempPhai, phai, MAX_PHAI);
        xoaKhoangTrangDauCuoi(tempPhai);
        if (strlen(tempPhai) > 0) {
            chuanHoaHoTen(tempPhai);
            if (strcmp(tempPhai, "Nam") != 0 && strcmp(tempPhai, "Nu") != 0) {
                return false; // Phái chỉ được nhận 'Nam' hoặc 'Nu'
            }
        }
    }

    TheDocGia& dg = pNode->data;

    // Cập nhật họ và tên
    if (ho != nullptr || ten != nullptr) {
        char tempHo[MAX_HO], tempTen[MAX_TEN];
        const char* inHo = (ho != nullptr && ho[0] != '\0') ? ho : dg.ho;
        const char* inTen = (ten != nullptr && ten[0] != '\0') ? ten : dg.ten;
        if (tachHoVaTen(inHo, inTen, tempHo, MAX_HO, tempTen, MAX_TEN) != TACH_TEN_OK) {
            return false;
        }
        saoChepChuoi(dg.ho, tempHo, MAX_HO);
        saoChepChuoi(dg.ten, tempTen, MAX_TEN);
    }

   
    if (strlen(tempPhai) > 0) {
        saoChepChuoi(dg.phai, tempPhai, MAX_PHAI);
    }

   
    if (trangThai == 1) dg.trangThai = THE_HOAT_DONG;
    else if (trangThai == 0) dg.trangThai = THE_KHOA;

    return true;
}

// CHỨC NĂNG B: LẤY DANH SÁCH ĐỘC GIẢ (Chuyển sang mảng tạm & Sắp xếp)


static void thuThapNodeSangMang(TreeDocGia root, DanhSachDocGiaTam* dsTam) {
    if (root == nullptr) return;
    thuThapNodeSangMang(root->pLeft, dsTam);
    if (dsTam->n < MAX_DOCGIA) {
        dsTam->nodes[dsTam->n++] = &(root->data);
    }
    thuThapNodeSangMang(root->pRight, dsTam);
}

void chuyenCaySangDanhSachTam(TreeDocGia root, DanhSachDocGiaTam* dsTam) {
    if (dsTam == nullptr) return;
    dsTam->n = 0;
    thuThapNodeSangMang(root, dsTam);
}

int demSoDocGia(TreeDocGia root) {
    if (root == nullptr) return 0;
    return 1 + demSoDocGia(root->pLeft) + demSoDocGia(root->pRight);
}


void sapXepDanhSachTamTheoTenHo(DanhSachDocGiaTam* dsTam) {
    if (dsTam == nullptr || dsTam->n <= 1) return;

    for (int i = 0; i < dsTam->n - 1; ++i) {
        int minIdx = i;
        for (int j = i + 1; j < dsTam->n; ++j) {
            // 1. So sánh Tên trước
            int cmpTen = soSanhKhongPhanBietHoaThuong(dsTam->nodes[j]->ten, dsTam->nodes[minIdx]->ten);
            if (cmpTen < 0) {
                minIdx = j;
            } else if (cmpTen == 0) {
                // 2. Nếu Tên bằng nhau thì so sánh Họ
                int cmpHo = soSanhKhongPhanBietHoaThuong(dsTam->nodes[j]->ho, dsTam->nodes[minIdx]->ho);
                if (cmpHo < 0) {
                    minIdx = j;
                }
            }
        }
        if (minIdx != i) {
            TheDocGia* temp = dsTam->nodes[i];
            dsTam->nodes[i] = dsTam->nodes[minIdx];
            dsTam->nodes[minIdx] = temp;
        }
    }
}
