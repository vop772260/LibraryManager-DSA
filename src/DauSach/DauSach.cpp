#include "DauSach.h"
#include "../Library/SortUtil.h"

bool themDauSachCoThuTu(DanhSachDauSach& ds, DauSach* dauSachMoi) {
	if (ds.n >= MAX_DAUSACH || dauSachMoi == nullptr) return false;

	if (ds.n == 0) {
		ds.nodes[0] = dauSachMoi;
		ds.n++;
		huyChiMuc();
		return true;
	}

	int i = ds.n - 1;
	while (i >= 0 && soSanhTiengViet(ds.nodes[i]->tenSach, dauSachMoi->tenSach, true) > 0) {
		ds.nodes[i + 1] = ds.nodes[i];
		i--;
	}

	ds.nodes[i + 1] = dauSachMoi;
	ds.n++;
	huyChiMuc();
	return true;
}

static bool taoMaSach(const char* isbn, int soThuTu, char* maSach) {
	int doDai = snprintf(maSach, MAX_MASACH, "%s-%02d", isbn, soThuTu);
	return doDai > 0 && doDai < MAX_MASACH;
}

// Bang chi muc phu luu thu tu sap xep theo ISBN de tim kiem nhi phan O(log N)
static int bangChiMucISBN[MAX_DAUSACH];
static int soLuongChiMuc = 0;
static const DanhSachDauSach* danhSachDaTaoChiMuc = nullptr;
static bool daCoChiMucHopLe = false;

static int soSanhChiMucISBN(int a, int b) {
	return soSanhKhongPhanBietHoaThuong(danhSachDaTaoChiMuc->nodes[a]->ISBN, danhSachDaTaoChiMuc->nodes[b]->ISBN);
}

static int soSanhChiMucVoiKhoaISBN(int chiMuc, const char* khoaISBN) {
	return soSanhKhongPhanBietHoaThuong(danhSachDaTaoChiMuc->nodes[chiMuc]->ISBN, khoaISBN);
}

static void xayChiMuc(const DanhSachDauSach& dsDauSach) {
	for (int i = 0; i < dsDauSach.n; i++) bangChiMucISBN[i] = i;
	danhSachDaTaoChiMuc = &dsDauSach;
	if (dsDauSach.n > 1) {
		quickSort(bangChiMucISBN, 0, dsDauSach.n - 1, soSanhChiMucISBN);
	}
	soLuongChiMuc = dsDauSach.n;
	daCoChiMucHopLe = true;
}

void huyChiMuc() {
	daCoChiMucHopLe = false;
}

bool isbnDaTonTai(const DanhSachDauSach& ds, const char* isbn) {
	if (isbn == nullptr) return false;
	for (int i = 0; i < ds.n; i++)
		if (soSanhKhongPhanBietHoaThuong(ds.nodes[i]->ISBN, isbn) == 0) return true;
	return false;
}

NodeDanhMucSach* timDMSTheoMaSach(DanhSachDanhMucSach danhSachDanhMuc, const char* maSach) {
	if (maSach == nullptr) return nullptr;
	for (NodeDanhMucSach* nutHienTai = danhSachDanhMuc; nutHienTai != nullptr; nutHienTai = nutHienTai->pNext)
		if (soSanhKhongPhanBietHoaThuong(nutHienTai->data.maSach, maSach) == 0) return nutHienTai;
	return nullptr;
}

DauSach* timDauSachTheoISBN(const DanhSachDauSach& dsDauSach, const char* isbn) {
	if (isbn == nullptr) return nullptr;

	if (!daCoChiMucHopLe || danhSachDaTaoChiMuc != &dsDauSach || soLuongChiMuc != dsDauSach.n) {
		xayChiMuc(dsDauSach);
	}

	danhSachDaTaoChiMuc = &dsDauSach;
	int chiMucTimThay = binarySearch(bangChiMucISBN, dsDauSach.n, isbn, soSanhChiMucVoiKhoaISBN);
	if (chiMucTimThay != -1) {
		return dsDauSach.nodes[bangChiMucISBN[chiMucTimThay]];
	}
	return nullptr;
}

DauSach* timDauSachTheoMaSach(const DanhSachDauSach& dsDauSach, const char* maSach, NodeDanhMucSach*& nodeDanhMucKetQua) {
	nodeDanhMucKetQua = nullptr;
	if (maSach == nullptr) return nullptr;

	const char* viTriDauGach = strrchr(maSach, '-');
	if (viTriDauGach != nullptr) {
		char isbn[MAX_ISBN];
		int doDaiIsbn = (int)(viTriDauGach - maSach);
		if (doDaiIsbn > 0 && doDaiIsbn < MAX_ISBN) {
			memcpy(isbn, maSach, doDaiIsbn);
			isbn[doDaiIsbn] = '\0';
			DauSach* dauSach = timDauSachTheoISBN(dsDauSach, isbn);
			if (dauSach != nullptr) {
				nodeDanhMucKetQua = timDMSTheoMaSach(dauSach->dms, maSach);
				if (nodeDanhMucKetQua != nullptr) return dauSach;
			}
		}
	}
	return nullptr;
}

bool layTenSachTheoMa(const DanhSachDauSach& dsDauSach, const char* maSach, char* chuoiTenSachKetQua, int maxLen) {
	NodeDanhMucSach* nutDMS = nullptr;
	DauSach* dauSach = timDauSachTheoMaSach(dsDauSach, maSach, nutDMS);
	if (dauSach == nullptr || maxLen <= 0) return false;
	saoChepChuoi(chuoiTenSachKetQua, dauSach->tenSach, maxLen);
	return true;
}

static int soSanhDauSachVoiTen(const DauSach* ds, const char* ten) {
	return soSanhTiengViet(ds->tenSach, ten, true);
}

DauSach* timDauSachTheoTen(const DanhSachDauSach& dsDauSach, const char* tenSach) {
	if (tenSach == nullptr) return nullptr;
	int chiMucTimThay = binarySearch(dsDauSach.nodes, dsDauSach.n, tenSach, soSanhDauSachVoiTen);
	return (chiMucTimThay != -1) ? dsDauSach.nodes[chiMucTimThay] : nullptr;
}

int timDauSachTheoTuKhoa(const DanhSachDauSach& ds, const char* tuKhoa, DauSach* ketQua[], int maxKetQua) {
	int dem = 0;
	for (int i = 0; i < ds.n && dem < maxKetQua; i++)
		if (chuaChuoiConKhongPhanBietHoaThuong(ds.nodes[i]->tenSach, tuKhoa))
			ketQua[dem++] = ds.nodes[i];
	return dem;
}

bool themDanhMucSach(DauSach* dauSach, int soLuong, const char* viTri, char* thongBaoLoi, int doDaiLoiToiDa) {
	khoiTaoThongBaoLoi(thongBaoLoi, doDaiLoiToiDa);

	if (dauSach == nullptr) {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Đầu sách không hợp lệ!");
		return false;
	}
	if (soLuong <= 0 || soLuong > 100) {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Số lượng bản sao phải là chữ số lớn hơn 0 và tối đa 100 (không chứa chữ)!");
		return false;
	}

	char viTriChuan[MAX_VITRI];
	saoChepChuoi(viTriChuan, (viTri && viTri[0] != '\0') ? viTri : "A-01", MAX_VITRI);
	xoaKhoangTrangThua(viTriChuan);
	loaiBoKyTuPhanTach(viTriChuan);

	NodeDanhMucSach* nutCuoiDMS = nullptr;
	int soThuTu = 0;
	for (NodeDanhMucSach* nutHienTai = dauSach->dms; nutHienTai != nullptr; nutHienTai = nutHienTai->pNext) {
		nutCuoiDMS = nutHienTai;
		soThuTu++;
	}

	NodeDanhMucSach* danhSachMoiDau = nullptr;
	NodeDanhMucSach* danhSachMoiCuoi = nullptr;
	for (int k = 0; k < soLuong; k++) {
		char maSach[MAX_MASACH];
		bool hopLe;
		do {
			soThuTu++;
			hopLe = taoMaSach(dauSach->ISBN, soThuTu, maSach);
		} while (hopLe && timDMSTheoMaSach(dauSach->dms, maSach) != nullptr);

		NodeDanhMucSach* nutMoi = nullptr;
		if (hopLe) nutMoi = taoNodeDanhMucSach(maSach, SACH_CHO_MUON, viTriChuan);
		if (nutMoi == nullptr) {
			giaiPhongDMS(danhSachMoiDau);
			ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Hệ thống không đủ bộ nhớ để tạo bản sao sách!");
			return false;
		}

		if (danhSachMoiDau == nullptr) danhSachMoiDau = nutMoi;
		else danhSachMoiCuoi->pNext = nutMoi;
		danhSachMoiCuoi = nutMoi;
	}

	if (nutCuoiDMS == nullptr) dauSach->dms = danhSachMoiDau;
	else nutCuoiDMS->pNext = danhSachMoiDau;
	return true;
}

bool themDauSach(DanhSachDauSach& ds, const char* isbn, const char* tenSach, int soTrang, const char* tacGia, int namXuatBan, const char* theLoai, int soLuong, const char* viTri, char* thongBaoLoi, int doDaiLoiToiDa) {
	khoiTaoThongBaoLoi(thongBaoLoi, doDaiLoiToiDa);

	if (ds.n >= MAX_DAUSACH) {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Hệ thống đã đạt giới hạn tối đa đầu sách (10.000 đầu sách)!\nKhông thể thêm mới sách.");
		return false;
	}
	if (isbn == nullptr || isbn[0] == '\0') {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Mã ISBN không được để trống!");
		return false;
	}
	if (!laISBNHopLe(isbn)) {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Mã ISBN chỉ được chứa chữ cái, số và dấu gạch nối (-)!");
		return false;
	}
	if (tenSach == nullptr || tenSach[0] == '\0') {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Tên sách không được để trống!");
		return false;
	}
	if (theLoai == nullptr || theLoai[0] == '\0') {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Thể loại sách không được để trống!");
		return false;
	}
	if (tacGia == nullptr || tacGia[0] == '\0') {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Tên tác giả không được để trống!");
		return false;
	}
	if (soTrang <= 0) {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Số trang không hợp lệ! Số trang phải là số nguyên dương lớn hơn 0 (không chứa chữ).");
		return false;
	}
	int namHT = layNamHienTai();
	if (namXuatBan < 1000 || namXuatBan > namHT) {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Năm xuất bản không hợp lệ! Năm XB phải là số nguyên dương từ năm 1000 đến năm hiện tại.");
		return false;
	}

	char isbnChuan[MAX_ISBN], tenChuan[MAX_TENSACH], tacGiaChuan[MAX_TACGIA], theLoaiChuan[MAX_THELOAI], viTriChuan[MAX_VITRI];
	saoChepChuoi(isbnChuan, isbn, MAX_ISBN);
	saoChepChuoi(tenChuan, tenSach, MAX_TENSACH);
	saoChepChuoi(tacGiaChuan, tacGia, MAX_TACGIA);
	saoChepChuoi(theLoaiChuan, theLoai, MAX_THELOAI);
	saoChepChuoi(viTriChuan, (viTri && viTri[0] != '\0') ? viTri : "A-01", MAX_VITRI);

	chuanHoaMa(isbnChuan);
	xoaKhoangTrangThua(tenChuan);
	xoaKhoangTrangThua(tacGiaChuan);
	xoaKhoangTrangThua(theLoaiChuan);
	xoaKhoangTrangThua(viTriChuan);

	loaiBoKyTuPhanTach(tenChuan);
	loaiBoKyTuPhanTach(tacGiaChuan);
	loaiBoKyTuPhanTach(theLoaiChuan);
	loaiBoKyTuPhanTach(viTriChuan);

	if (isbnChuan[0] == '\0') {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Mã ISBN không được để trống!");
		return false;
	}
	if (tenChuan[0] == '\0') {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Tên sách không được để trống!");
		return false;
	}
	if (theLoaiChuan[0] == '\0') {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Thể loại sách không được để trống!");
		return false;
	}
	if (tacGiaChuan[0] == '\0') {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Tên tác giả không được để trống!");
		return false;
	}
	if (!laTenTacGiaHopLe(tacGiaChuan)) {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Tên tác giả không hợp lệ! Tác giả chỉ được chứa chữ cái, không được chứa chữ số hay ký tự đặc biệt.");
		return false;
	}
	if (isbnDaTonTai(ds, isbnChuan)) {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Mã ISBN này đã tồn tại trong danh sách đầu sách!\nMỗi đầu sách phải có mã ISBN duy nhất.");
		return false;
	}

	DauSach* dauSachMoi = taoDauSach(isbnChuan, tenChuan, soTrang, tacGiaChuan, namXuatBan, theLoaiChuan);
	if (dauSachMoi == nullptr) {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Hệ thống không đủ bộ nhớ để tạo đầu sách mới!");
		return false;
	}
	if (soLuong > 0 && !themDanhMucSach(dauSachMoi, soLuong, viTriChuan, thongBaoLoi, doDaiLoiToiDa)) {
		delete dauSachMoi;
		return false;
	}
	if (!themDauSachCoThuTu(ds, dauSachMoi)) {
		giaiPhongDMS(dauSachMoi->dms);
		delete dauSachMoi;
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Không thể thêm đầu sách vào danh sách!");
		return false;
	}
	huyChiMuc();
	return true;
}

bool hieuChinhDauSach(DanhSachDauSach& ds, const char* isbn, const char* tenMoi, int soTrangMoi, const char* tacGiaMoi, int namXBMoi, const char* theLoaiMoi, char* thongBaoLoi, int doDaiLoiToiDa) {
	khoiTaoThongBaoLoi(thongBaoLoi, doDaiLoiToiDa);

	if (isbn == nullptr || isbn[0] == '\0') {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Mã ISBN không hợp lệ!");
		return false;
	}
	DauSach* dauSachCanSua = timDauSachTheoISBN(ds, isbn);
	if (dauSachCanSua == nullptr) {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Mã ISBN không tồn tại trong thư viện!");
		return false;
	}

	if (tenMoi == nullptr || tenMoi[0] == '\0') {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Tên sách không được để trống!");
		return false;
	}
	if (theLoaiMoi == nullptr || theLoaiMoi[0] == '\0') {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Thể loại sách không được để trống!");
		return false;
	}
	if (tacGiaMoi == nullptr || tacGiaMoi[0] == '\0') {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Tên tác giả không được để trống!");
		return false;
	}

	char tenChuan[MAX_TENSACH], tacGiaChuan[MAX_TACGIA], theLoaiChuan[MAX_THELOAI];
	saoChepChuoi(tenChuan, tenMoi, MAX_TENSACH);
	saoChepChuoi(tacGiaChuan, tacGiaMoi, MAX_TACGIA);
	saoChepChuoi(theLoaiChuan, theLoaiMoi, MAX_THELOAI);

	xoaKhoangTrangThua(tenChuan);
	xoaKhoangTrangThua(tacGiaChuan);
	xoaKhoangTrangThua(theLoaiChuan);

	loaiBoKyTuPhanTach(tenChuan);
	loaiBoKyTuPhanTach(tacGiaChuan);
	loaiBoKyTuPhanTach(theLoaiChuan);

	if (tenChuan[0] == '\0') {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Tên sách không được để trống!");
		return false;
	}
	if (theLoaiChuan[0] == '\0') {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Thể loại sách không được để trống!");
		return false;
	}
	if (tacGiaChuan[0] == '\0') {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Tên tác giả không được để trống!");
		return false;
	}
	if (!laTenTacGiaHopLe(tacGiaChuan)) {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Tên tác giả không hợp lệ! Tác giả chỉ được chứa chữ cái, không được chứa chữ số hay ký tự đặc biệt.");
		return false;
	}

	int namHT = layNamHienTai();
	if (namXBMoi < 1000 || namXBMoi > namHT) {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Năm xuất bản không hợp lệ! Năm XB phải là số nguyên dương từ năm 1000 đến năm hiện tại.");
		return false;
	}
	if (soTrangMoi <= 0) {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Số trang không hợp lệ! Số trang phải là số nguyên dương lớn hơn 0 (không chứa chữ).");
		return false;
	}

	saoChepChuoi(dauSachCanSua->tenSach, tenChuan, MAX_TENSACH);
	saoChepChuoi(dauSachCanSua->tacGia, tacGiaChuan, MAX_TACGIA);
	saoChepChuoi(dauSachCanSua->theLoai, theLoaiChuan, MAX_THELOAI);
	dauSachCanSua->soTrang = soTrangMoi;
	dauSachCanSua->namXuatBan = namXBMoi;

	// Tai chen phan tu vua sua ten vao dung vi tri de duy tri mang luon tang dan theo ten sach
	int viTriHienTai = -1;
	for (int i = 0; i < ds.n; ++i) {
		if (ds.nodes[i] == dauSachCanSua) {
			viTriHienTai = i;
			break;
		}
	}
	if (viTriHienTai != -1) {
		DauSach* nutDangXet = ds.nodes[viTriHienTai];
		// Neu ten moi nho hon phan tu dung truoc: doi cac phan tu lon hon sang phai
		while (viTriHienTai > 0 && soSanhTiengViet(ds.nodes[viTriHienTai - 1]->tenSach, nutDangXet->tenSach, true) > 0) {
			ds.nodes[viTriHienTai] = ds.nodes[viTriHienTai - 1];
			viTriHienTai--;
		}
		// Neu ten moi lon hon phan tu dung sau: doi cac phan tu nho hon sang trai
		while (viTriHienTai < ds.n - 1 && soSanhTiengViet(nutDangXet->tenSach, ds.nodes[viTriHienTai + 1]->tenSach, true) > 0) {
			ds.nodes[viTriHienTai] = ds.nodes[viTriHienTai + 1];
			viTriHienTai++;
		}
		ds.nodes[viTriHienTai] = nutDangXet;
	}
	huyChiMuc();
	return true;
}

bool coTheXoaDauSach(const DanhSachDauSach& ds, const char* isbn, char* thongBaoLoi, int doDaiLoiToiDa) {
	khoiTaoThongBaoLoi(thongBaoLoi, doDaiLoiToiDa);

	if (isbn == nullptr || isbn[0] == '\0') {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Mã ISBN không hợp lệ!");
		return false;
	}

	DauSach* dauSach = timDauSachTheoISBN(ds, isbn);
	if (dauSach == nullptr) {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Không tìm thấy đầu sách!");
		return false;
	}

	if (dauSachCoSachDangMuon(dauSach)) {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Không thể xóa đầu sách này!\nNguyên nhân: Đang có cuốn sách thuộc đầu sách này được độc giả mượn.");
		return false;
	}

	return true;
}

bool xoaDauSach(DanhSachDauSach& ds, const char* isbn, char* thongBaoLoi, int doDaiLoiToiDa) {
	khoiTaoThongBaoLoi(thongBaoLoi, doDaiLoiToiDa);

	if (isbn == nullptr || isbn[0] == '\0') {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Mã ISBN không hợp lệ!");
		return false;
	}

	int viTriCanXoa = -1;
	for (int i = 0; i < ds.n && viTriCanXoa == -1; i++) {
		if (soSanhKhongPhanBietHoaThuong(ds.nodes[i]->ISBN, isbn) == 0) viTriCanXoa = i;
	}
	if (viTriCanXoa == -1) {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Không tìm thấy đầu sách cần xóa!");
		return false;
	}

	giaiPhongDMS(ds.nodes[viTriCanXoa]->dms);
	delete ds.nodes[viTriCanXoa];

	for (int j = viTriCanXoa; j < ds.n - 1; j++)
		ds.nodes[j] = ds.nodes[j + 1];
	ds.nodes[ds.n - 1] = nullptr;
	ds.n--;
	huyChiMuc();
	return true;
}

void khoiTaoTrangThaiKho(DanhSachDauSach& dsDauSach) {
	for (int i = 0; i < dsDauSach.n; ++i) {
		DauSach* dauSach = dsDauSach.nodes[i];
		if (dauSach == nullptr) continue;
		dauSach->soLuotMuon = 0;
		for (NodeDanhMucSach* nutDMS = dauSach->dms; nutDMS != nullptr; nutDMS = nutDMS->pNext) {
			if (nutDMS->data.trangThai != SACH_THANH_LY) {
				nutDMS->data.trangThai = SACH_CHO_MUON;
			}
		}
	}
}

bool tangLuotMuon(DanhSachDauSach& dsDauSach, const char* maSach) {
	NodeDanhMucSach* nutDMS = nullptr;
	DauSach* dauSach = timDauSachTheoMaSach(dsDauSach, maSach, nutDMS);
	if (dauSach == nullptr) return false;
	dauSach->soLuotMuon++;
	return true;
}

int layTrangDanhMucSach(const DauSach* dauSach, int trang, int kichThuocTrang, DanhMucSach mangKetQua[], int& tongSoLuong) {
	tongSoLuong = 0;
	if (dauSach == nullptr || kichThuocTrang <= 0 || mangKetQua == nullptr) return 0;

	for (NodeDanhMucSach* q = dauSach->dms; q != nullptr; q = q->pNext) {
		tongSoLuong++;
	}

	int tongSoTrang = (tongSoLuong + kichThuocTrang - 1) / kichThuocTrang;
	if (tongSoTrang <= 0) tongSoTrang = 1;
	if (trang >= tongSoTrang) trang = tongSoTrang - 1;
	if (trang < 0) trang = 0;

	int skip = trang * kichThuocTrang;
	int curIdx = 0;
	int count = 0;

	for (NodeDanhMucSach* q = dauSach->dms; q != nullptr; q = q->pNext) {
		if (curIdx >= skip && count < kichThuocTrang) {
			mangKetQua[count++] = q->data;
		}
		curIdx++;
	}
	return count;
}

bool timCuonSachTrongDauSach(const DauSach* dauSach, const char* maSach, DanhMucSach& ketQua) {
	if (dauSach == nullptr || maSach == nullptr) return false;
	NodeDanhMucSach* nut = timDMSTheoMaSach(dauSach->dms, maSach);
	if (nut == nullptr) return false;
	ketQua = nut->data;
	return true;
}

bool dauSachCoSachDangMuon(const DauSach* dauSach) {
	if (dauSach == nullptr) return false;
	for (NodeDanhMucSach* nutHienTai = dauSach->dms; nutHienTai != nullptr; nutHienTai = nutHienTai->pNext) {
		if (nutHienTai->data.trangThai == SACH_DA_MUON) return true;
	}
	return false;
}

bool muonSachTheoMa(DanhSachDauSach& ds, const char* maSach) {
	NodeDanhMucSach* nutDMS = nullptr;
	DauSach* dauSach = timDauSachTheoMaSach(ds, maSach, nutDMS);
	if (dauSach == nullptr || nutDMS->data.trangThai != SACH_CHO_MUON) return false;
	nutDMS->data.trangThai = SACH_DA_MUON;
	dauSach->soLuotMuon++;
	return true;
}

bool traSachTheoMa(DanhSachDauSach& ds, const char* maSach) {
	NodeDanhMucSach* nutDMS = nullptr;
	DauSach* dauSach = timDauSachTheoMaSach(ds, maSach, nutDMS);
	if (dauSach == nullptr || nutDMS->data.trangThai != SACH_DA_MUON) return false;
	nutDMS->data.trangThai = SACH_CHO_MUON;
	return true;
}

bool thanhLySachTheoMa(DanhSachDauSach& ds, const char* maSach, char* thongBaoLoi, int doDaiLoiToiDa) {
	khoiTaoThongBaoLoi(thongBaoLoi, doDaiLoiToiDa);

	NodeDanhMucSach* nutDMS = nullptr;
	DauSach* dauSach = timDauSachTheoMaSach(ds, maSach, nutDMS);
	if (dauSach == nullptr || nutDMS == nullptr) {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Mã sách không tồn tại trong thư viện!");
		return false;
	}
	if (nutDMS->data.trangThai == SACH_DA_MUON) {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Không thể thanh lý cuốn sách đang được độc giả mượn!");
		return false;
	}
	if (nutDMS->data.trangThai == SACH_THANH_LY) {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Cuốn sách này đã được thanh lý từ trước!");
		return false;
	}
	if (nutDMS->data.trangThai != SACH_CHO_MUON) {
		ganThongBaoLoi(thongBaoLoi, doDaiLoiToiDa, "Chỉ cho phép thanh lý sách khi sách đang ở trong kho (sẵn sàng cho mượn)!");
		return false;
	}
	nutDMS->data.trangThai = SACH_THANH_LY;
	return true;
}

static int soSanhTheLoaiTenSach(const DauSach* a, const DauSach* b) {
	int ketQuaTheLoai = soSanhTiengViet(a->theLoai, b->theLoai, true);
	if (ketQuaTheLoai != 0) return ketQuaTheLoai;
	return soSanhTiengViet(a->tenSach, b->tenSach, true);
}

void sapXepTheoTheLoai(const DanhSachDauSach& ds, DauSach* danhSachXuat[]) {
	if (ds.n <= 0) return;
	for (int i = 0; i < ds.n; ++i) {
		danhSachXuat[i] = ds.nodes[i];
	}
	if (ds.n <= 1) return;

	quickSort(danhSachXuat, 0, ds.n - 1, soSanhTheLoaiTenSach);
}

void layTopLuotMuon(const DanhSachDauSach& ds, DanhSachThongKeSach& danhSachThongKe) {
	DauSach* danhSachTop[TOP_SACH_MUON];
	int soLuongTop = 0;
	for (int i = 0; i < ds.n; i++) {
		int j = soLuongTop;
		if (soLuongTop < TOP_SACH_MUON) soLuongTop++;
		else if (ds.nodes[i]->soLuotMuon <= danhSachTop[TOP_SACH_MUON - 1]->soLuotMuon) continue;
		else j = TOP_SACH_MUON - 1;

		while (j > 0 && danhSachTop[j - 1]->soLuotMuon < ds.nodes[i]->soLuotMuon) {
			danhSachTop[j] = danhSachTop[j - 1];
			j--;
		}
		danhSachTop[j] = ds.nodes[i];
	}

	danhSachThongKe.n = soLuongTop;
	for (int i = 0; i < soLuongTop; i++) {
		saoChepChuoi(danhSachThongKe.nodes[i].ISBN, danhSachTop[i]->ISBN, MAX_ISBN);
		saoChepChuoi(danhSachThongKe.nodes[i].tenSach, danhSachTop[i]->tenSach, MAX_TENSACH);
		saoChepChuoi(danhSachThongKe.nodes[i].tacGia, danhSachTop[i]->tacGia, MAX_TACGIA);
		saoChepChuoi(danhSachThongKe.nodes[i].theLoai, danhSachTop[i]->theLoai, MAX_THELOAI);
		danhSachThongKe.nodes[i].soLuotMuon = danhSachTop[i]->soLuotMuon;
	}
}

void timGoiYSach(const DanhSachDauSach& dsDauSach, const char* tuKhoa, SuggestSach* danhSachGoiY, int soLuongToiDa, int& soLuongTimDuoc) {
	soLuongTimDuoc = 0;
	if (soLuongToiDa <= 0 || danhSachGoiY == nullptr) return;

	for (int i = 0; i < dsDauSach.n && soLuongTimDuoc < soLuongToiDa; ++i) {
		DauSach* dauSach = dsDauSach.nodes[i];
		if (dauSach == nullptr) continue;

		for (NodeDanhMucSach* nutDMS = dauSach->dms; nutDMS != nullptr && soLuongTimDuoc < soLuongToiDa; nutDMS = nutDMS->pNext) {
			if (nutDMS->data.trangThai != SACH_CHO_MUON) continue;

			bool khopTuKhoa = false;
			if (tuKhoa == nullptr || tuKhoa[0] == '\0') {
				khopTuKhoa = true;
			} else {
				if (chuaChuoiConKhongPhanBietHoaThuong(nutDMS->data.maSach, tuKhoa) ||
					chuaChuoiConKhongPhanBietHoaThuong(dauSach->tenSach, tuKhoa)) {
					khopTuKhoa = true;
				}
			}

			if (khopTuKhoa) {
				saoChepChuoi(danhSachGoiY[soLuongTimDuoc].maSach, nutDMS->data.maSach, MAX_MASACH);
				saoChepChuoi(danhSachGoiY[soLuongTimDuoc].tenSach, dauSach->tenSach, MAX_TENSACH);
				saoChepChuoi(danhSachGoiY[soLuongTimDuoc].viTri, nutDMS->data.viTri, MAX_VITRI);
				soLuongTimDuoc++;
			}
		}
	}
}

void thongKeKhoDauSach(const DanhSachDauSach& dsDauSach, ThongKeDauSach& ketQua) {
	ketQua = ThongKeDauSach();
	ketQua.tongDauSach = dsDauSach.n;
	for (int i = 0; i < dsDauSach.n; ++i) {
		if (dsDauSach.nodes[i] == nullptr) continue;
		for (NodeDanhMucSach* pDMS = dsDauSach.nodes[i]->dms; pDMS != nullptr; pDMS = pDMS->pNext) {
			ketQua.tongBanSao++;
			if (pDMS->data.trangThai == SACH_CHO_MUON) {
				ketQua.banSaoChoMuonDuoc++;
			}
		}
	}
}

int laySoLuongDauSach(const DanhSachDauSach& dsDauSach) {
	return dsDauSach.n;
}

int layDanhSachDauSach(const DanhSachDauSach& dsDauSach, DauSach* danhSachXuat[]) {
	if (danhSachXuat == nullptr) return 0;
	for (int i = 0; i < dsDauSach.n; ++i) {
		danhSachXuat[i] = dsDauSach.nodes[i];
	}
	return dsDauSach.n;
}

DauSach* layDauSachTheoChiSo(const DanhSachDauSach& dsDauSach, int viTri) {
	if (viTri < 0 || viTri >= dsDauSach.n) return nullptr;
	return dsDauSach.nodes[viTri];
}

bool boLocDangKichHoat(const BoLocDauSach& boLoc) {
	return (boLoc.filterISBN[0] != '\0' || boLoc.filterTenSach[0] != '\0' ||
	        boLoc.filterTheLoai[0] != '\0' || boLoc.filterTacGia[0] != '\0' ||
	        boLoc.filterNamXB[0] != '\0' || boLoc.filterSoTrang[0] != '\0' ||
	        boLoc.filterTinhTrang != 0);
}

int locDanhSachDauSach(DauSach* const danhSachGoc[], int soLuongGoc,
                       const BoLocDauSach& boLoc,
                       DauSach* danhSachKetQua[], int soLuongToiDa) {
	if (danhSachGoc == nullptr || danhSachKetQua == nullptr || soLuongToiDa <= 0) return 0;
	int ketQua = 0;
	for (int i = 0; i < soLuongGoc && ketQua < soLuongToiDa; ++i) {
		DauSach* ds = danhSachGoc[i];
		if (ds == nullptr) continue;
		if (boLoc.filterISBN[0] != '\0') {
			if (!chuaChuoiConKhongPhanBietHoaThuong(ds->ISBN, boLoc.filterISBN)) continue;
		}
		if (boLoc.filterTenSach[0] != '\0') {
			if (!chuaChuoiConKhongPhanBietHoaThuong(ds->tenSach, boLoc.filterTenSach)) continue;
		}
		if (boLoc.filterTheLoai[0] != '\0') {
			if (!chuaChuoiConKhongPhanBietHoaThuong(ds->theLoai, boLoc.filterTheLoai)) continue;
		}
		if (boLoc.filterTacGia[0] != '\0') {
			if (!chuaChuoiConKhongPhanBietHoaThuong(ds->tacGia, boLoc.filterTacGia)) continue;
		}
		if (boLoc.filterNamXB[0] != '\0') {
			char sNam[16];
			snprintf(sNam, sizeof(sNam), "%d", ds->namXuatBan);
			if (!chuaChuoiConKhongPhanBietHoaThuong(sNam, boLoc.filterNamXB)) continue;
		}
		if (boLoc.filterSoTrang[0] != '\0') {
			char sTrang[16];
			snprintf(sTrang, sizeof(sTrang), "%d", ds->soTrang);
			if (!chuaChuoiConKhongPhanBietHoaThuong(sTrang, boLoc.filterSoTrang)) continue;
		}
		if (boLoc.filterTinhTrang != 0) {
			int soCuonChoMuonDuoc = demSoLuongChoMuonDuoc(ds);
			if (boLoc.filterTinhTrang == 1 && soCuonChoMuonDuoc <= 0) continue;
			if (boLoc.filterTinhTrang == 2 && soCuonChoMuonDuoc > 0) continue;
		}
		danhSachKetQua[ketQua++] = ds;
	}
	return ketQua;
}
