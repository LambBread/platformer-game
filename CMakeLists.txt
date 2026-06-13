cmake_minimum_required(VERSION 3.15)
project(GameThing)
include(FetchContent)
FetchContent_Declare(
	raylib
	GIT_REPOSITORY https://github.com/raysan5/raylib.git
	GIT_TAG 6.0
)
FetchContent_MakeAvailable(raylib)
file(GLOB GAME_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
add_executable(GameThing "${GAME_SRCS}")
target_link_libraries(GameThing raylib)
