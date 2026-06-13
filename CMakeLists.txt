cmake_minimum_required(VERSION 3.15)
project(GameThing)
option(GAMETHING_FORMAT "Add clang-format support" ON)
include(FetchContent)
FetchContent_Declare(
	raylib
	GIT_REPOSITORY https://github.com/raysan5/raylib.git
	GIT_TAG 6.0
)
FetchContent_MakeAvailable(raylib)
file(GLOB GAME_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp")
add_executable(GameThing "${GAME_SRCS}")
target_link_libraries(GameThing raylib)

if(GAMETHING_FORMAT)
    # if formatting and clang format found
    find_program(CLANG_FORMAT_EXE NAMES clang-format)
    if(CLANG_FORMAT_EXE)
        # custom target running on sources
        add_custom_target(format COMMAND ${CLANG_FORMAT_EXE} -i ${GAME_SRCS}
            COMMENT "Running clang-format on source files..."
            VERBATIM)
    else()
        message(WARNING "GameThing ---- cannot find clang-format. Target 'format' will not be available.")
    endif()
endif()
