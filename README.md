# Quản Lý Thư Viện (LibraryManager - DSA)

Chương trình Quản Lý Thư Viện ứng dụng cấu trúc dữ liệu và giải thuật (C++).

## Cấu trúc thư mục

```text
/
│
├── .gitignore
├── README.md
├── Makefile
├── assets/
│   └── fonts/
│       ├── Roboto-Bold.ttf
│       └── Roboto-Regular.ttf
├── data/
│   ├── dausach.txt
│   └── docgia.txt
├── src/
│   ├── main.cpp
│   ├── DauSach/
│   │   ├── DauSach.h
│   │   ├── DauSach.cpp
│   │   └── FileDauSach.cpp
│   ├── DocGia/
│   │   ├── DocGia.h
│   │   ├── DocGia.cpp
│   │   └── FileDocGia.cpp
│   ├── Library/
│   │   ├── Config.h
│   │   ├── DateTime.h
│   │   ├── StringUtil.h
│   │   └── Structs.h
│   ├── MuonTra/
│   │   ├── MuonTra.h
│   │   └── MuonTra.cpp
│   └── UI/
│       ├── UI.h
│       ├── UI.cpp
│       ├── UIConfig.h
│       ├── UIState.h
│       ├── UIWidgets.h
│       ├── UIDatePicker.h
│       ├── UITabs.h
│       ├── UITabOverview.h
│       ├── UITabDocGia.h
│       ├── UITabDauSach.h
│       └── UITabMuonTra.h
└── third_party/
    └── raylib/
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
