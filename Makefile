CXX ?= g++
RAYLIB_DIR = third_party/raylib
RAYLIB_SRC = $(RAYLIB_DIR)/src
RAYLIB_LIB = $(RAYLIB_SRC)/libraylib.a

ifeq ($(origin CC),default)
    ifeq ($(findstring g++,$(CXX)),g++)
        CC = $(subst g++,gcc,$(CXX))
    else ifeq ($(findstring clang++,$(CXX)),clang++)
        CC = $(subst clang++,clang,$(CXX))
    else
        CC = gcc
    endif
endif

ifeq ($(origin AR),default)
    ifeq ($(findstring g++,$(CXX)),g++)
        AR = $(subst g++,ar,$(CXX))
    else ifeq ($(findstring clang++,$(CXX)),clang++)
        AR = llvm-ar
    else
        AR = ar
    endif
endif

ifeq ($(findstring g++,$(CXX)),g++)
    LD = $(subst g++,ld,$(CXX))
else
    LD = ld
endif

TARGET_MACHINE := $(shell $(CXX) -dumpmachine 2>/dev/null)

ifndef TARGET_OS
    ifneq ($(findstring mingw,$(TARGET_MACHINE))$(findstring cygwin,$(TARGET_MACHINE))$(findstring msys,$(TARGET_MACHINE))$(findstring windows,$(TARGET_MACHINE)),)
        TARGET_OS = WINDOWS
    else ifneq ($(findstring darwin,$(TARGET_MACHINE))$(findstring apple,$(TARGET_MACHINE)),)
        TARGET_OS = OSX
    else ifneq ($(findstring bsd,$(TARGET_MACHINE)),)
        TARGET_OS = BSD
    else ifneq ($(findstring linux,$(TARGET_MACHINE)),)
        TARGET_OS = LINUX
    else
        ifeq ($(OS),Windows_NT)
            TARGET_OS = WINDOWS
        else
            TARGET_OS = LINUX
        endif
    endif
endif

ifeq ($(TARGET_OS),WINDOWS)
    EXT = .exe
    LDLIBS = -L$(RAYLIB_SRC) -lraylib -lopengl32 -lgdi32 -lwinmm -luser32 -static -Wl,--stack,16777216 -mwindows
else ifeq ($(TARGET_OS),OSX)
    EXT =
    LDLIBS = -L$(RAYLIB_SRC) -lraylib -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo
else
    EXT =
    LDLIBS = -L$(RAYLIB_SRC) -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
endif

CXXFLAGS = -std=c++17 -Wall -Wextra -Isrc -I$(RAYLIB_SRC)

SRCS = $(wildcard src/*.cpp) $(wildcard src/*/*.cpp)
OBJS = $(SRCS:.cpp=.o)
TARGET_NAME = QuanLyThuVien
TARGET = $(TARGET_NAME)$(EXT)

# Embedded fonts (ld -r -b binary)
# Symbols: _binary_Roboto_{Regular,Bold}_ttf_{start,end,size}
FONT_REG  = assets/fonts/Roboto-Regular.ttf
FONT_BOLD = assets/fonts/Roboto-Bold.ttf
FONT_OBJS = src/font_regular.o src/font_bold.o

src/font_regular.o: $(FONT_REG)
	cd assets/fonts && $(LD) -r -b binary -o ../../$@ Roboto-Regular.ttf

src/font_bold.o: $(FONT_BOLD)
	cd assets/fonts && $(LD) -r -b binary -o ../../$@ Roboto-Bold.ttf

ALL_OBJS = $(OBJS) $(FONT_OBJS)

all: $(RAYLIB_LIB) $(TARGET)

$(RAYLIB_LIB):
	$(MAKE) -C $(RAYLIB_SRC) PLATFORM=PLATFORM_DESKTOP PLATFORM_OS=$(TARGET_OS) CC="$(CC)" AR="$(AR)"

$(TARGET): $(ALL_OBJS) $(RAYLIB_LIB)
	$(CXX) $(CXXFLAGS) -o $@ $(ALL_OBJS) $(LDLIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

linux:
	$(MAKE) clean-all
	$(MAKE) all

windows:
	$(MAKE) clean-all
	$(MAKE) all CXX=x86_64-w64-mingw32-g++

clean:
	rm -f $(ALL_OBJS) QuanLyThuVien QuanLyThuVien.exe QuanLyThuVien-linux
	$(MAKE) clean-objects

clean-objects:
	rm -f $(ALL_OBJS)
	$(MAKE) -C $(RAYLIB_SRC) clean

clean-raylib:
	$(MAKE) -C $(RAYLIB_SRC) clean

clean-all: clean

run: all
	./$(TARGET)

.PHONY: all windows both clean clean-objects clean-raylib clean-all run
