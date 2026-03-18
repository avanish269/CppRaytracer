# CppRaytracer Makefile
# Cross-platform: works on WSL/Linux and Windows (MSYS2 ucrt64)
#
# WSL/Linux setup:
#   sudo apt install g++ libglfw3-dev libglew-dev libglm-dev libgl-dev
#   make
#
# Windows (MSYS2 ucrt64) setup:
#   pacman -S mingw-w64-ucrt-x86_64-glew mingw-w64-ucrt-x86_64-glfw mingw-w64-ucrt-x86_64-glm
#   make
#
# Usage: make            (debug build)
#        make release    (release build)
#        make clean

CXX := g++

# Platform detection
ifeq ($(OS),Windows_NT)
    # Windows (MSYS2)
    PLATFORM_LIBS := -lglfw3 -lglew32 -lopengl32 -lgdi32 -luser32 -lshell32
    PLATFORM_DEFS := -DGLEW_STATIC
    TARGET_EXT    := .exe
    RM            := rm -rf
else
    # Linux / WSL
    PLATFORM_LIBS := -lglfw -lGLEW -lGL
    PLATFORM_DEFS :=
    TARGET_EXT    :=
    RM            := rm -rf
endif

# Flags
CXXFLAGS := -std=c++17 -Wall -Wextra $(PLATFORM_DEFS) -Isrc -fopenmp
LDFLAGS  := $(PLATFORM_LIBS) -fopenmp

DEBUG_FLAGS   := -g -O0
RELEASE_FLAGS := -O2 -DNDEBUG

# Source files
SRCS := src/main.cpp \
        src/core/Camera.cpp \
        src/core/OpenGLDraw.cpp \
        src/core/Scene.cpp \
        src/geometry/Sphere.cpp \
        src/geometry/Plane.cpp \
        src/geometry/Cuboid.cpp \
        src/geometry/Cylinder.cpp \
        src/geometry/Hemisphere.cpp \
        src/lighting/PointLight.cpp \
        src/lighting/DirectionalLight.cpp \
        src/lighting/RectangleAreaLight.cpp

# Object files
BUILD_DIR := build
OBJS := $(SRCS:src/%.cpp=$(BUILD_DIR)/%.o)
TARGET := $(BUILD_DIR)/CppRaytracer$(TARGET_EXT)

# Default: debug build
all: CXXFLAGS += $(DEBUG_FLAGS)
all: $(TARGET)

release: CXXFLAGS += $(RELEASE_FLAGS)
release: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

$(BUILD_DIR)/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

clean:
	$(RM) $(BUILD_DIR)

.PHONY: all release clean

.PHONY: all release clean
