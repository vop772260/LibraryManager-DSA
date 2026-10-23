#include "DauSach.h"   
 
bool themDauSachCoThuTu(DanhSachDauSach& ds, DauSach* pDS) {
	if (ds.n >= MAX_DAUSACH) return false;
 
	if (ds.n == 0) {
		ds.nodes[0] = pDS;
		ds.n++;
		return true;
	}
 
	int i = ds.n - 1;
	while (i >= 0 && strcmp(ds.nodes[i]->tenSach, pDS->tenSach) > 0) {
		ds.nodes[i + 1] = ds.nodes[i];
		i--;
	}
 
	ds.nodes[i + 1] = pDS;
	ds.n++;
	return true;
}
 
static bool taoMaSach(const char* isbn, int stt, char* maSach) {
	int len = snprintf(maSach, MAX_MASACH, "%s-%02d", isbn, stt);
	return len > 0 && len < MAX_MASACH;
}
 
static int chiMucISBN[MAX_DAUSACH];
static int soChiMuc = 0;
static const DanhSachDauSach* chiMucCuaDS = nullptr;
static const DanhSachDauSach* dsDangXay = nullptr;
static bool chiMucHopLe = false;
 
static int soSanhViTriTheoISBN(const void* a, const void* b) {
	return soSanhKhongPhanBietHoaThuong(dsDangXay->nodes[*(const int*)a]->ISBN,
										dsDangXay->nodes[*(const int*)b]->ISBN);
}
 
static void xayChiMuc(const DanhSachDauSach& ds) {
	for (int i = 0; i < ds.n; i++) chiMucISBN[i] = i;
	dsDangXay = &ds;
	qsort(chiMucISBN, ds.n, sizeof(int), soSanhViTriTheoISBN);
	soChiMuc = ds.n;
	chiMucCuaDS = &ds;
	chiMucHopLe = true;
}
 
static void huyChiMuc() {
	chiMucHopLe = false;
}
 
static bool isbnDaTonTai(const DanhSachDauSach& ds, const char* isbn) {
	for (int i = 0; i < ds.n; i++)
		if (soSanhKhongPhanBietHoaThuong(ds.nodes[i]->ISBN, isbn) == 0) return true;
	return false;
}
 
NodeDanhMucSach* timDMSTheoMaSach(NodeDanhMucSach* pHead, const char* maSach) {
	if (maSach == nullptr) return nullptr;
	for (NodeDanhMucSach* p = pHead; p != nullptr; p = p->pNext)
		if (soSanhKhongPhanBietHoaThuong(p->data.maSach, maSach) == 0) return p;
	return nullptr;
}
 
DauSach* timDauSachTheoISBN(const DanhSachDauSach& dsDauSach, const char* isbn) {
	if (isbn == nullptr) return nullptr;
 
	bool vuaXay = false;
	if (!chiMucHopLe || chiMucCuaDS != &dsDauSach || soChiMuc != dsDauSach.n) {
		xayChiMuc(dsDauSach);
		vuaXay = true;
	}
 
	int lo = 0, hi = dsDauSach.n - 1;
	while (lo <= hi) {
		int mid = lo + (hi - lo) / 2;
		DauSach* p = dsDauSach.nodes[chiMucISBN[mid]];
		int c = soSanhKhongPhanBietHoaThuong(p->ISBN, isbn);
		if (c == 0) return p;
		if (c < 0) lo = mid + 1;
		else hi = mid - 1;
	}
 
	if (vuaXay) return nullptr;
 
	for (int i = 0; i < dsDauSach.n; i++) {
		if (soSanhKhongPhanBietHoaThuong(dsDauSach.nodes[i]->ISBN, isbn) == 0) {
			huyChiMuc();
			return dsDauSach.nodes[i];
		}
	}
	return nullptr;
}
 
DauSach* timDauSachTheoMaSach(const DanhSachDauSach& dsDauSach, const char* maSach, NodeDanhMucSach*& outDMS) {
	outDMS = nullptr;
	if (maSach == nullptr) return nullptr;
 
	const char* gach = strrchr(maSach, '-');
	if (gach == nullptr) return nullptr;
 
	char isbn[MAX_ISBN];
	int len = gach - maSach;
	if (len == 0 || len >= MAX_ISBN) return nullptr;
	memcpy(isbn, maSach, len);
	isbn[len] = '\0';
 
	DauSach* p = timDauSachTheoISBN(dsDauSach, isbn);
	if (p == nullptr) return nullptr;
 
	outDMS = timDMSTheoMaSach(p->dms, maSach);
	if (outDMS == nullptr) return nullptr;
	return p;
}
 
bool layTenSachTheoMa(const DanhSachDauSach& dsDauSach, const char* maSach, char* destTenSach, int maxLen) {
	NodeDanhMucSach* q = nullptr;
	DauSach* p = timDauSachTheoMaSach(dsDauSach, maSach, q);
	if (p == nullptr || maxLen <= 0) return false;
	saoChepChuoi(destTenSach, p->tenSach, maxLen);
	return true;
}
 
DauSach* timDauSachTheoTen(const DanhSachDauSach& dsDauSach, const char* tenSach) {
	if (tenSach == nullptr) return nullptr;
 
	int lo = 0, hi = dsDauSach.n - 1;
	while (lo <= hi) {
		int mid = lo + (hi - lo) / 2;
		int c = strcmp(dsDauSach.nodes[mid]->tenSach, tenSach);
		if (c == 0) return dsDauSach.nodes[mid];
		if (c < 0) lo = mid + 1;
		else hi = mid - 1;
	}
 
	for (int i = 0; i < dsDauSach.n; i++)
		if (strcmp(dsDauSach.nodes[i]->tenSach, tenSach) == 0) return dsDauSach.nodes[i];
	return nullptr;
}
 
int timDauSachTheoTuKhoa(const DanhSachDauSach& ds, const char* tuKhoa, DauSach* ketQua[], int maxKetQua) {
	int dem = 0;
	for (int i = 0; i < ds.n && dem < maxKetQua; i++)
		if (chuaChuoiConKhongPhanBietHoaThuong(ds.nodes[i]->tenSach, tuKhoa))
			ketQua[dem++] = ds.nodes[i];
	return dem;
}
 
bool themDanhMucSach(DauSach* p, int soLuong, const char* viTri) {
	if (p == nullptr || soLuong < 0) return false;
	if (soLuong == 0) return true;
 
	NodeDanhMucSach* tail = nullptr;
	int stt = 0;
	for (NodeDanhMucSach* q = p->dms; q != nullptr; q = q->pNext) {
		tail = q;
		stt++;
	}
 
	NodeDanhMucSach* dau = nullptr;
	NodeDanhMucSach* cuoi = nullptr;
	for (int k = 0; k < soLuong; k++) {
		char maSach[MAX_MASACH];
		bool hopLe;
		do {
			stt++;
			hopLe = taoMaSach(p->ISBN, stt, maSach);
		} while (hopLe && timDMSTheoMaSach(p->dms, maSach) != nullptr);
 
		NodeDanhMucSach* node = nullptr;
		if (hopLe) node = taoNodeDanhMucSach(maSach, SACH_CHO_MUON, viTri);
		if (node == nullptr) {
			giaiPhongDMS(dau);
			return false;
		}
 
		if (dau == nullptr) dau = node;
		else cuoi->pNext = node;
		cuoi = node;
	}
 
	if (tail == nullptr) p->dms = dau;
	else tail->pNext = dau;
	return true;
}
 
bool themDauSach(DanhSachDauSach& ds, const char* isbn, const char* tenSach, int soTrang, const char* tacGia, int namXuatBan, const char* theLoai, int soLuong, const char* viTri) {
	if (ds.n >= MAX_DAUSACH) return false;
	if (strlen(isbn) >= MAX_ISBN || strlen(tenSach) >= MAX_TENSACH ||
		strlen(tacGia) >= MAX_TACGIA || strlen(theLoai) >= MAX_THELOAI ||
		strlen(viTri) >= MAX_VITRI) return false;
	if (soTrang <= 0 || namXuatBan <= 0 || namXuatBan > layNamHienTai() || soLuong < 0) return false;
 
	char bIsbn[MAX_ISBN], bTen[MAX_TENSACH], bTacGia[MAX_TACGIA], bTheLoai[MAX_THELOAI], bViTri[MAX_VITRI];
	saoChepChuoi(bIsbn, isbn, MAX_ISBN);
	saoChepChuoi(bTen, tenSach, MAX_TENSACH);
	saoChepChuoi(bTacGia, tacGia, MAX_TACGIA);
	saoChepChuoi(bTheLoai, theLoai, MAX_THELOAI);
	saoChepChuoi(bViTri, viTri, MAX_VITRI);
	chuanHoaMa(bIsbn);
	xoaKhoangTrangThua(bTen);
	xoaKhoangTrangThua(bTacGia);
	xoaKhoangTrangThua(bTheLoai);
	xoaKhoangTrangThua(bViTri);
 
	if (bIsbn[0] == '\0' || bTen[0] == '\0' || bTheLoai[0] == '\0' || bTacGia[0] == '\0') return false;
	if (!laTenTacGiaHopLe(bTacGia)) return false;
	if (isbnDaTonTai(ds, bIsbn)) return false;
 
	DauSach* p = taoDauSach(bIsbn, bTen, soTrang, bTacGia, namXuatBan, bTheLoai);
	if (p == nullptr) return false;
	if (soLuong > 0 && !themDanhMucSach(p, soLuong, bViTri)) {
		delete p;
		return false;
	}
	if (!themDauSachCoThuTu(ds, p)) {
		giaiPhongDMS(p->dms);
		delete p;
		return false;
	}
	huyChiMuc();
	return true;
}
 
bool hieuChinhDauSach(DanhSachDauSach& ds, const char* isbn, const char* tenMoi, int soTrangMoi, const char* tacGiaMoi, int namXBMoi, const char* theLoaiMoi) {
	if (isbn == nullptr || tenMoi == nullptr || tacGiaMoi == nullptr || theLoaiMoi == nullptr) return false;
	if (soTrangMoi <= 0 || namXBMoi <= 0 || namXBMoi > layNamHienTai()) return false;

	DauSach* p = timDauSachTheoISBN(ds, isbn);
	if (p == nullptr) return false;

	char bTen[MAX_TENSACH], bTacGia[MAX_TACGIA], bTheLoai[MAX_THELOAI];
	saoChepChuoi(bTen, tenMoi, MAX_TENSACH);
	saoChepChuoi(bTacGia, tacGiaMoi, MAX_TACGIA);
	saoChepChuoi(bTheLoai, theLoaiMoi, MAX_THELOAI);
	xoaKhoangTrangThua(bTen);
	xoaKhoangTrangThua(bTacGia);
	xoaKhoangTrangThua(bTheLoai);

	if (bTen[0] == '\0' || bTheLoai[0] == '\0' || bTacGia[0] == '\0') return false;
	if (!laTenTacGiaHopLe(bTacGia)) return false;

	saoChepChuoi(p->tenSach, bTen, MAX_TENSACH);
	saoChepChuoi(p->tacGia, bTacGia, MAX_TACGIA);
	saoChepChuoi(p->theLoai, bTheLoai, MAX_THELOAI);
	p->soTrang = soTrangMoi;
	p->namXuatBan = namXBMoi;

	// Sắp xếp lại danh sách theo tên sách
	for (int i = 1; i < ds.n; ++i) {
		DauSach* key = ds.nodes[i];
		int j = i - 1;
		while (j >= 0 && strcmp(ds.nodes[j]->tenSach, key->tenSach) > 0) {
			ds.nodes[j + 1] = ds.nodes[j];
			j--;
		}
		ds.nodes[j + 1] = key;
	}
	huyChiMuc();
	return true;
}
 
bool xoaDauSach(DanhSachDauSach& ds, const char* isbn) {
	int idx = -1;
	for (int i = 0; i < ds.n && idx == -1; i++)
		if (soSanhKhongPhanBietHoaThuong(ds.nodes[i]->ISBN, isbn) == 0) idx = i;
	if (idx == -1) return false;
 
	for (NodeDanhMucSach* q = ds.nodes[idx]->dms; q != nullptr; q = q->pNext)
		if (q->data.trangThai == SACH_DA_MUON) return false;
 
	giaiPhongDMS(ds.nodes[idx]->dms);
	delete ds.nodes[idx];
 
	for (int j = idx; j < ds.n - 1; j++)
		ds.nodes[j] = ds.nodes[j + 1];
	ds.nodes[ds.n - 1] = nullptr;
	ds.n--;
	huyChiMuc();
	return true;
}
 
NodeDanhMucSach* laySachCoTheMuon(const DauSach* p) {
	for (NodeDanhMucSach* q = p->dms; q != nullptr; q = q->pNext)
		if (q->data.trangThai == SACH_CHO_MUON) return q;
	return nullptr;
}
 
bool muonSachTheoMa(DanhSachDauSach& ds, const char* maSach) {
	NodeDanhMucSach* q = nullptr;
	DauSach* p = timDauSachTheoMaSach(ds, maSach, q);
	if (p == nullptr || q->data.trangThai != SACH_CHO_MUON) return false;
	q->data.trangThai = SACH_DA_MUON;
	p->soLuotMuon++;
	return true;
}
 
bool traSachTheoMa(DanhSachDauSach& ds, const char* maSach) {
	NodeDanhMucSach* q = nullptr;
	DauSach* p = timDauSachTheoMaSach(ds, maSach, q);
	if (p == nullptr || q->data.trangThai != SACH_DA_MUON) return false;
	q->data.trangThai = SACH_CHO_MUON;
	return true;
}
 
bool thanhLySachTheoMa(DanhSachDauSach& ds, const char* maSach) {
	NodeDanhMucSach* q = nullptr;
	DauSach* p = timDauSachTheoMaSach(ds, maSach, q);
	if (p == nullptr || q->data.trangThai == SACH_THANH_LY) return false;
	q->data.trangThai = SACH_THANH_LY;
	return true;
}
 
void sapXepTheoTheLoai(const DanhSachDauSach& ds, DauSach* out[]) {
	for (int k = 0; k < ds.n; k++) {
		DauSach* key = ds.nodes[k];
		int j = k - 1;
		while (j >= 0) {
			int c = strcmp(out[j]->theLoai, key->theLoai);
			if (c == 0) c = strcmp(out[j]->tenSach, key->tenSach);
			if (c <= 0) break;
			out[j + 1] = out[j];
			j--;
		}
		out[j + 1] = key;
	}
}
 
void layTopLuotMuon(const DanhSachDauSach& ds, DanhSachThongKeSach& out) {
	DauSach* top[TOP_SACH_MUON];
	int soLuong = 0;
	for (int i = 0; i < ds.n; i++) {
		int j = soLuong;
		if (soLuong < TOP_SACH_MUON) soLuong++;
		else if (ds.nodes[i]->soLuotMuon <= top[TOP_SACH_MUON - 1]->soLuotMuon) continue;
		else j = TOP_SACH_MUON - 1;
 
		while (j > 0 && top[j - 1]->soLuotMuon < ds.nodes[i]->soLuotMuon) {
			top[j] = top[j - 1];
			j--;
		}
		top[j] = ds.nodes[i];
	}
 
	out.n = soLuong;
	for (int i = 0; i < soLuong; i++) {
		saoChepChuoi(out.nodes[i].ISBN, top[i]->ISBN, MAX_ISBN);
		saoChepChuoi(out.nodes[i].tenSach, top[i]->tenSach, MAX_TENSACH);
		saoChepChuoi(out.nodes[i].tacGia, top[i]->tacGia, MAX_TACGIA);
		saoChepChuoi(out.nodes[i].theLoai, top[i]->theLoai, MAX_THELOAI);
		out.nodes[i].soLuotMuon = top[i]->soLuotMuon;
	}
}
