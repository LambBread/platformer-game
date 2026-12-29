BUILD_DIR := build
CMAKE_GENERATOR ?= Ninja
BUILD_TYPE ?= RelWithDebInfo

all: build

configure:
	cmake -S . -B build -G "$(CMAKE_GENERATOR)" -DCMAKE_BUILD_TYPE=$(BUILD_TYPE) $(CMAKE_OPTS)

build: configure
	cmake --build build

em_configure:
	emcmake cmake -S . -B build -G "$(CMAKE_GENERATOR)" -DCMAKE_BUILD_TYPE=$(BUILD_TYPE)
	
em_build: em_configure
	cmake --build build

clean:
	rm -rf build result

format:
	cmake --build build --target cd-format
