# LibraryManager-DSA


## Overview

**LibraryManager-DSA** is a desktop application developed for the Data Structures & Algorithms (DSA) course. Instead of relying on a traditional console interface or heavy database frameworks, this project combines classic in-memory data structures with a responsive, custom-built graphical user interface using **Raylib** and flat-file persistence.

## Key Features

- **Book & Catalog Management (`DauSach`)**
  - Add, update, delete, and search book titles and individual book copies.
  - Organize and display book inventories with fast lookup and sorting capabilities.
- **Reader Management (`DocGia`)**
  - Register, edit, remove, and manage library reader cards.
  - Sort and filter readers efficiently by card ID or full name.
- **Borrow & Return Workflows (`MuonTra`)**
  - Issue and return books with real-time status validation.
  - Track overdue records and enforce borrowing limits automatically.
- **Custom Graphical User Interface (`UI`)**
  - Smooth, mouse- and keyboard-friendly interface powered by Raylib.
  - Includes custom fonts, application icons, interactive modals, and double-click support.
- **Persistent Storage**
  - Automatically saves and loads library data (books, readers, and transaction states) using local text files inside the `data/` directory.


## Project Structure


```text
LibraryManager-DSA/
├── assets/fonts/       # Custom typography assets for the GUI
├── data/               # Local persistence files (e.g., dausach.txt, docgia.txt)
├── resources/          # Application icons and visual resources
├── src/                # Core C++ source code (DSA logic, workflows, UI)
├── third_party/        # External dependencies (Raylib submodule)
├── .gitmodules         # Git submodule configuration
├── Makefile            # Build automation script
└── README.md           # Project documentation
```
