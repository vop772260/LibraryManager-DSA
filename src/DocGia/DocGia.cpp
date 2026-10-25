#include "DocGia.h"
#include "../Library/Config.h"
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
// THUẬT TOÁN SCAPEGOAT TREE (CÂY DÊ THẾ TỘI)
// -----------------------------------------------------------------------------

// Hai biến quản lý số lượng node theo chuẩn Scapegoat Tree
int nDocGia = 0; // Số node hiện có
int qDocGia = 0; // Số node mốc tối đa kể từ lần cân bằng toàn bộ gần nhất

// Duyệt LNR đưa cây sang mảng con trỏ
void caySangMang(TreeDocGia root, NodeDocGia* arr[], int& n) {
    if (root == nullptr) return;
    caySangMang(root->pLeft, arr, n);
    arr[n++] = root;
    caySangMang(root->pRight, arr, n);
}

// Dựng lại cây BST cân bằng từ mảng con trỏ
NodeDocGia* mangSangCay(NodeDocGia* arr[], int low, int high) {
    if (low > high) return nullptr;
    int mid = (low + high) / 2;
    NodeDocGia* root = arr[mid];
    root->pLeft = mangSangCay(arr, low, mid - 1);
    root->pRight = mangSangCay(arr, mid + 1, high);
    return root;
}

// Cân bằng lại cây (hoặc cây con)
void canBangCay(TreeDocGia& root) {
    if (root == nullptr) return;
    NodeDocGia* arr[MAX_DOCGIA];
    int n = 0;
    caySangMang(root, arr, n);
    root = mangSangCay(arr, 0, n - 1);
}

// Chiều cao tối đa cho phép theo số lượng q (với alpha = 2/3: hMax ~ floor(log_{1.5}(q)))
int tinhChieuCaoToiDa(int q) {
    if (q <= 1) return 1;
    int log2q = 0;
    for (int t = q; t > 1; t >>= 1) log2q++;
    return (log2q * 17) / 10 + 2;
}

// Chèn đệ quy vào BST và tìm nút Dê thế tội khi độ sâu vượt ngưỡng
// depth: độ sâu tính từ gốc (gốc có depth = 0)
// insDepth: độ sâu thực tế nơi nút mới được chèn
// daCanBang: cờ chặn, đảm bảo chỉ cân bằng đúng 1 nút dê thế tội đầu tiên
static bool chenScapegoatDeQuy(TreeDocGia& root, NodeDocGia* p, int depth, int hMax, int& insDepth, bool& daCanBang) {
    if (root == nullptr) {
        root = p;
        insDepth = depth;
        return true;
    }

    bool ok = false;
    if (p->data.maThe < root->data.maThe) {
        ok = chenScapegoatDeQuy(root->pLeft, p, depth + 1, hMax, insDepth, daCanBang);
    } else if (p->data.maThe > root->data.maThe) {
        ok = chenScapegoatDeQuy(root->pRight, p, depth + 1, hMax, insDepth, daCanBang);
    } else {
        return false; // Trùng mã thẻ
    }

    if (!ok) return false;

    // Khi quay lui: Nếu độ sâu chèn vượt hMax và chưa có tổ tiên nào nhận làm Dê thế tội
    if (insDepth > hMax && !daCanBang) {
        int sLeft = demSoDocGia(root->pLeft);
        int sRight = demSoDocGia(root->pRight);
        int sTotal = sLeft + sRight + 1;
        // Tiêu chuẩn mất cân bằng tỉ lệ 2/3: 3 * con > 2 * tổng
        if (3 * sLeft > 2 * sTotal || 3 * sRight > 2 * sTotal) {
            canBangCay(root);
            daCanBang = true; // Đã cân bằng xong cây con tại Dê thế tội
        }
    }

    return true;
}

// 4. THÊM NODE ĐỘC GIẢ VÀO CÂY BST (SCAPEGOAT TREE INSERT)
bool themDocGiaVaoCay(TreeDocGia* pRoot, NodeDocGia* p) {
    if (pRoot == nullptr || p == nullptr) return false;

    if (qDocGia <= 0 && *pRoot != nullptr) {
        nDocGia = demSoDocGia(*pRoot);
        qDocGia = nDocGia;
    }

    int hMax = tinhChieuCaoToiDa(qDocGia + 1);
    int insDepth = 0;
    bool daCanBang = false;

    if (!chenScapegoatDeQuy(*pRoot, p, 0, hMax, insDepth, daCanBang)) {
        return false;
    }

    nDocGia++;
    if (nDocGia > qDocGia) {
        qDocGia = nDocGia;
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
    if (pRoot == nullptr || *pRoot == nullptr) return false;

    if (maThe < (*pRoot)->data.maThe) {
        return xoaDocGiaDeQuy(&((*pRoot)->pLeft), maThe);
    } else if (maThe > (*pRoot)->data.maThe) {
        return xoaDocGiaDeQuy(&((*pRoot)->pRight), maThe);
    } else {
        NodeDocGia* pDel = *pRoot;
        for (NodeMuonTra* pMT = pDel->data.dsMuonTra; pMT != nullptr; pMT = pMT->pNext) {
            if (pMT->data.trangThai == MUON_DANG_MUON) {
                return false; // Còn sách đang mượn, không cho xóa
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

    if (qDocGia <= 0) {
        nDocGia = demSoDocGia(*pRoot);
        qDocGia = nDocGia;
    }

    bool ok = xoaDocGiaDeQuy(pRoot, maThe);
    if (ok) {
        nDocGia--;
        // Chuẩn Scapegoat Tree: nếu n < 2/3 * q thì cân bằng lại toàn bộ cây
        if (3 * nDocGia < 2 * qDocGia) {
            canBangCay(*pRoot);
            qDocGia = nDocGia;
        }
    }

    return ok;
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
