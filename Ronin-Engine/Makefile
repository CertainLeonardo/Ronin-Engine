
# ==========================================
# Ronin Engine Makefile
# ==========================================

# Compilers
CXX = clang++
CC = clang

# Compiler flags
CXXFLAGS = -std=c++23 -g -O2 -Wall -Wextra
CFLAGS = -std=c11 -g -O2 -Wall -Wextra

# Directories
SRC_DIR = src
BUILD_DIR = build
BIN_DIR = bin
INCLUDE_DIR = include

# GLFW
GLFW_DIR = libs/glfw-3.5.1.bin.WIN64

# Libraries
LDLIBS = -L"$(GLFW_DIR)/lib-static-ucrt" \
         -lglfw3 \
         -lopengl32 \
         -lgdi32 \
         -luser32 \
         -lshell32

# Include directories
INCLUDES = -I$(INCLUDE_DIR) \
           -I$(GLFW_DIR)/include

# ==========================================
# Recursive source discovery
# ==========================================

# Recursively find files without using external find
rwildcard = $(foreach d,$(wildcard $(1)*/),$(call rwildcard,$d,$2)) $(wildcard $(1)$2)

CPP_SRC = $(call rwildcard,$(SRC_DIR)/,*.cpp)

C_SRC = $(call rwildcard,$(SRC_DIR)/,*.c) \
        libs/glad/src/gl.c

# Object files
CPP_OBJ = $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(CPP_SRC))
C_OBJ = $(patsubst %.c,$(BUILD_DIR)/%.o,$(C_SRC))

OBJ = $(CPP_OBJ) $(C_OBJ)

# Dependency files
DEP = $(OBJ:.o=.d)

# Executable
TARGET = $(BIN_DIR)/RoninEngine.exe

# ==========================================
# Build targets
# ==========================================

.PHONY: all run clean clean-objects

all: $(TARGET)

# Link everything
$(TARGET): $(OBJ)
	mkdir -p $(BIN_DIR)
	$(CXX) $(OBJ) -o $@ $(LDLIBS)

# Compile C++ files
$(BUILD_DIR)/%.o: %.cpp
	mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -MMD -MP -c $< -o $@

# Compile C files
$(BUILD_DIR)/%.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -MMD -MP -c $< -o $@

# Include dependencies
-include $(DEP)

# ==========================================
# Utility targets
# ==========================================

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

clean-objects:
	rm -rf $(BUILD_DIR)
