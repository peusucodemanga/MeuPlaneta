CXX = g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Og -g -ffunction-sections -fdata-sections
BUILD_DIR = build/gcc

ifeq ($(OS),Windows_NT)
SHELL := cmd.exe
.SHELLFLAGS := /d /c
TARGET = $(BUILD_DIR)/bia.exe
LIBS = -l:libglfw3.dll.a -lglu32 -lopengl32
else
TARGET = $(BUILD_DIR)/bia
LIBS = -lglfw -lGLU -lGL
endif

.PHONY: all
all: $(TARGET)

$(TARGET): $(BUILD_DIR)/main.o Makefile
	$(CXX) $(LDFLAGS) -Wl,--gc-sections -o $@ $< $(LIBS)

$(BUILD_DIR)/main.o: main.cpp Esfera.h | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR):
ifeq ($(OS),Windows_NT)
	if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"
else
	mkdir -p "$(BUILD_DIR)"
endif

-include $(BUILD_DIR)/main.d
