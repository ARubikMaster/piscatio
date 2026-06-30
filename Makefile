# Default to Linux if no platform is specified
PLATFORM ?= linux

# Universal flags and source files
CFLAGS = -g -Wall -Isrc -Iinclude
SRCS = $(shell find src -name '*.c')

# --- PLATFORM SPECIFIC SETTINGS ---

ifeq ($(PLATFORM),windows)
    CC = x86_64-w64-mingw32-gcc
    LDFLAGS = -Llib/windows
    LIBS = -lraylib -lopengl32 -lgdi32 -lwinmm
    OUT_DIR = build/bin/windows
    TARGET = $(OUT_DIR)/piscatio.exe

else
    CC = gcc
    LDFLAGS = -Llib/linux
    LIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
    OUT_DIR = build/bin/linux
    TARGET = $(OUT_DIR)/piscatio

endif

# --- BUILD RULES ---

all: $(TARGET) copy_assets

$(TARGET): $(SRCS)
	mkdir -p $(OUT_DIR)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS) $(LDFLAGS) $(LIBS)

copy_assets:
	cp -r assets $(OUT_DIR)/

clean:
	$(RM) build/bin/linux/piscatio build/bin/windows/piscatio.exe
	$(RM) -r build/bin/linux/assets build/bin/windows/assets
