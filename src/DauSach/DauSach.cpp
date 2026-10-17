#include "DauSach.h"

#include <cstring>
#include "../Library/Config.h"
#include "../Library/Structs.h"   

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
