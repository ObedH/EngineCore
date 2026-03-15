# -----------------------------
# Compiler / Tools
# -----------------------------
CC_NATIVE = x86_64-w64-mingw32-gcc       # Change if needed for Linux
CC_WASM   = emcc                         # Emscripten compiler

# -----------------------------
# Project
# -----------------------------
TARGET_NATIVE = game.exe
TARGET_WASM   = game.html

SRC_DIR   = src
OBJ_DIR   = build
INCLUDE   = include

SRCS      = $(wildcard $(SRC_DIR)/*.c)
OBJS_NATIVE = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/native/%.o,$(SRCS))
OBJS_WASM   = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/wasm/%.o,$(SRCS))

# -----------------------------
# Flags
# -----------------------------
CFLAGS_NATIVE = -I$(INCLUDE) -Wall -Wextra -std=c11 -MMD -MP -g
LDFLAGS_NATIVE = -Llib
LIBS_NATIVE = -lraylib -lopengl32 -lgdi32 -lwinmm -luser32 -lkernel32 -ladvapi32 -lshell32 -lole32 -loleaut32 -luuid -lcomdlg32

CFLAGS_WASM = -I$(INCLUDE) -O2
LDFLAGS_WASM = -Lemscripten_lib
LIBS_WASM = -lraylib -s USE_GLFW=3 -s FULL_ES2=1 -s WASM=1 -s ALLOW_MEMORY_GROWTH=1

# -----------------------------
# Default target
# -----------------------------
all: native

# -----------------------------
# Native build
# -----------------------------
native: $(OBJS_NATIVE)
	$(CC_NATIVE) $(OBJS_NATIVE) -o $(TARGET_NATIVE) $(LDFLAGS_NATIVE) $(LIBS_NATIVE)

$(OBJ_DIR)/native/%.o: $(SRC_DIR)/%.c
	@if not exist $(OBJ_DIR)\native mkdir $(OBJ_DIR)\native
	$(CC_NATIVE) $(CFLAGS_NATIVE) -c $< -o $@

# -----------------------------
# WASM build
# -----------------------------
wasm: $(OBJS_WASM)
	$(CC_WASM) $(OBJS_WASM) -o $(TARGET_WASM) $(LDFLAGS_WASM) $(LIBS_WASM)

$(OBJ_DIR)/wasm/%.o: $(SRC_DIR)/%.c
	@if not exist $(OBJ_DIR)\wasm mkdir $(OBJ_DIR)\wasm
	$(CC_WASM) $(CFLAGS_WASM) -c $< -o $@

# -----------------------------
# Clean
# -----------------------------
clean:
	rm -rf $(OBJ_DIR)/native $(OBJ_DIR)/wasm
	rm -f $(TARGET_NATIVE) $(TARGET_WASM)

# -----------------------------
# Include dependencies
# -----------------------------
-include $(OBJS_NATIVE:.o=.d)
-include $(OBJS_WASM:.o=.d)

.PHONY: all native wasm clean
