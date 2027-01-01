BUILD_DIR := build
CMAKE_GENERATOR ?= Ninja
BUILD_TYPE ?= RelWithDebInfo
PREFIX ?= /usr/local

.PHONY: all configure build em_configure em_build clean format

all: build

configure:
	cmake -S . -B build -G "$(CMAKE_GENERATOR)" -DCMAKE_BUILD_TYPE=$(BUILD_TYPE) $(CMAKE_OPTS)

build: configure
	cmake --build build

em_configure:
	emcmake cmake -S . -B build -G "$(CMAKE_GENERATOR)" -DCMAKE_BUILD_TYPE=$(BUILD_TYPE)
	
em_build: em_configure
	cmake --build $(BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR) result

format:
	cmake --build $(BUILD_DIR) --target cd-format

install:
	cmake --install $(BUILD_DIR) --prefix $(PREFIX)

