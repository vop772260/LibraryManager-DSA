# Quản Lý Thư Viện (LibraryManager - DSA)

Chương trình Quản Lý Thư Viện ứng dụng cấu trúc dữ liệu và giải thuật (C++).

## Cấu trúc thư mục

```text
/
│
├── .gitignore
├── README.md
├── Makefile
│
├── data/
│   ├── dausach.txt
│   └── docgia.txt
│
└── src/
    ├── main.cpp
    │
    ├── Library/
    │   ├── Structs.h
    │   ├── Config.h
    │   └── DateTime.h
    │
    ├── DauSach/
    │   ├── DauSach.h
    │   ├── DauSach.cpp
    │   └── FileDauSach.cpp
    │
    ├── DocGia/
    │   ├── DocGia.h
    │   ├── DocGia.cpp
    │   └── FileDocGia.cpp
    │
    ├── MuonTra/
    │   ├── MuonTra.h
    │   └── MuonTra.cpp
    │
    └── UI/
        ├── UI.h
        └── UI.cpp
```

## Hướng dẫn biên dịch & chạy

### Biên dịch
```bash
make
```

### Chạy chương trình
```bash
./QuanLyThuVien
# hoặc
make run
```

### Dọn dẹp file build
```bash
make clean
```
