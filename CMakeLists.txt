cmake_minimum_required(VERSION 3.28)
project(CubeDungeon 
    VERSION 0.2.9
    LANGUAGES C CXX
    DESCRIPTION "A platformer written in C++ where you try to escape the maze.")

#if(EMSCRIPTEN OR WIN32)
#    set(CD_USE_FETCHCONTENT_VALUE ON)
#else()
#    set(CD_USE_FETCHCONTENT_VALUE OFF)
#endif()

# make raylib avoid building examples
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

option(CD_FORMAT "Add clang-format support" ON)
option(CD_USE_FETCHCONTENT "Use FetchContent instead of find_package" ON)
option(CD_ALLOW_UNSUPPORTED "Allow unsupported platforms" OFF)

if(EMSCRIPTEN)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -s USE_GLFW=3 -s ASSERTIONS=1 -s WASM=1 -s ASYNCIFY -s GL_ENABLE_GET_PROC_ADDRESS=1 --preload-file ${CMAKE_CURRENT_SOURCE_DIR}/share/CubeDungeon/res@/res -sNO_DISABLE_EXCEPTION_CATCHING")
        set(CMAKE_EXECUTABLE_SUFFIX ".html")
endif()

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/tomlpp_static.cxx" "
#define TOML_IMPLEMENTATION
#include <toml++/toml.hpp>
")


include(FetchContent)
if(CD_USE_FETCHCONTENT)
    FetchContent_Declare(
    	raylib
    	GIT_REPOSITORY https://github.com/raysan5/raylib.git
    	GIT_TAG 6.2
        EXCLUDE_FROM_ALL
        SYSTEM
    )
    FetchContent_Declare(
        tomlplusplus
        GIT_REPOSITORY https://github.com/marzer/tomlplusplus.git
        GIT_TAG v3.5.2
        EXCLUDE_FROM_ALL
        SYSTEM
    )
    # exclude from all to avoid cluttering built packages with raylib/tomlplusplus

    FetchContent_MakeAvailable(raylib tomlplusplus)

    add_library(tomlplusplus_static STATIC "${CMAKE_CURRENT_BINARY_DIR}/tomlpp_static.cxx")
    target_link_libraries(tomlplusplus_static PUBLIC tomlplusplus::tomlplusplus)
    target_compile_definitions(tomlplusplus_static PUBLIC TOML_HEADER_ONLY=0)
else()
    find_package(raylib REQUIRED)
    find_package(tomlplusplus CONFIG REQUIRED)
endif()
find_package(Threads REQUIRED)


file(
    GLOB_RECURSE CD_SRCS 
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp" 
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp"
)
set(CMAKE_CXX_STANDARD 20)
if(WIN32)
    add_executable(${PROJECT_NAME} WIN32 "${CD_SRCS}" "${CMAKE_CURRENT_SOURCE_DIR}/share/CubeDungeon/app.rc")
else()
    add_executable(${PROJECT_NAME} "${CD_SRCS}")
endif()
if(NOT CD_USE_FETCHCONTENT)
target_link_libraries(${PROJECT_NAME} raylib tomlplusplus::tomlplusplus Threads::Threads)
else()
target_link_libraries(${PROJECT_NAME} raylib tomlplusplus_static Threads::Threads)
endif()
target_precompile_headers(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/pch.hpp")

target_compile_definitions(${PROJECT_NAME} PRIVATE CD_VERSION="${CMAKE_PROJECT_VERSION}")
if(CD_ALLOW_UNSUPPORTED)
    target_compile_definitions(${PROJECT_NAME} PRIVATE CD_ALLOW_UNSUPPORTED_PLATFORM)
endif()


# extra warnings

set(PROJECT_WARNINGS_CXX
  $<$<CXX_COMPILER_ID:MSVC>:/W4 /permissive->
  $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:
    -Wall -Wextra -Wpedantic
    -Wshadow -Wconversion -Wsign-conversion
    -Wnull-dereference -Wdouble-promotion -Wformat=2
  >
)

set(PROJECT_WARNINGS_C
  $<$<C_COMPILER_ID:MSVC>:/W4 /permissive->
  $<$<NOT:$<C_COMPILER_ID:MSVC>>:
    -Wall -Wextra -Wpedantic
    -Wshadow -Wconversion -Wsign-conversion
    -Wnull-dereference -Wdouble-promotion -Wformat=2
  >
)

target_compile_options(${PROJECT_NAME} PRIVATE
  $<$<COMPILE_LANGUAGE:CXX>:${PROJECT_WARNINGS_CXX}>
  $<$<COMPILE_LANGUAGE:C>:${PROJECT_WARNINGS_C}>
)


install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)
install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/share/"
    DESTINATION share
)
set(CPACK_PACKAGE_NAME "cube-dungeon-platformer")
set(CPACK_PACKAGE_VENDOR "LambBread")
set(CPACK_PACKAGE_CONTACT "139511212+LambBread@users.noreply.github.com")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "${PROJECT_DESCRIPTION}")
set(CPACK_PACKAGE_INSTALL_DIRECTORY "${PROJECT_NAME}")
set(CPACK_PROJECT_VERSION_MAJOR ${PROJECT_VERSION_MAJOR})
set(CPACK_PROJECT_VERSION_MINOR ${PROJECT_VERSION_MINOR})
set(CPACK_PROJECT_VERSION_PATCH ${PROJECT_VERSION_PATCH})
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
set(CPACK_RESOURCE_FILE_README "${CMAKE_CURRENT_SOURCE_DIR}/README.md")
set(CPACK_PACKAGE_DESCRIPTION_FILE "${CMAKE_CURRENT_SOURCE_DIR}/README.md")
set(CPACK_PACKAGE_EXECUTABLES "${PROJECT_NAME}" "Cube Dungeon")
set(CPACK_NSIS_MUI_ICON "${CMAKE_CURRENT_SOURCE_DIR}/share/${PROJECT_NAME}/${PROJECT_NAME}.ico")
set(CPACK_NSIS_MUI_UNIICON "${CMAKE_CURRENT_SOURCE_DIR}/share/${PROJECT_NAME}/${PROJECT_NAME}.ico")
set(CPACK_NSIS_INSTALLED_ICON_NAME "bin\\\\${PROJECT_NAME}.exe")
set(CPACK_NSIS_PACKAGE_NAME "Cube Dungeon")
set(CPACK_NSIS_DISPLAY_NAME "Cube Dungeon")
set(CPACK_FREEBSD_PACKAGE_MAINTAINER "LambBread <139511212+LambBread@users.noreply.github.com>")
set(CPACK_FREEBSD_PACKAGE_WWW "https://github.com/LambBread/platformer-game")
set(CPACK_FREEBSD_PACKAGE_LICENSE "GPLv3+")
set(CPACK_FREEBSD_PACKAGE_ORIGIN "games/cube-dungeon-platformer")
set(CPACK_FREEBSD_PACKAGE_CATEGORIES "games")
set(CPACK_FREEBSD_PACKAGE_DEPS 
    "x11/libX11" "x11/libXrandr" 
    "x11/libXinerama" "x11/libXcursor"
    "x11/libXi" "graphics/mesa-libs")
set(CPACK_RPM_PACKAGE_LICENSE "GPL-3.0-or-later")
set(CPACK_RPM_PACKAGE_GROUP "Amusements/Games")
set(CPACK_RPM_PACKAGE_REQUIRES "alsa-lib, mesa-libGL, libX11, libXrandr, libXi, libXcursor, libXinerama, libatomic")
set(CPACK_DEBIAN_PACKAGE_MAINTAINER "LambBread <139511212+LambBread@users.noreply.github.com>")
set(CPACK_DEBIAN_FILE_NAME "DEB-DEFAULT")
set(CPACK_DEBIAN_PACKAGE_DEPENDS "libasound2, libx11, libxrandr, libxi, libglu1-mesa, libxcursor, libwayland, libxkbcommon")

set(CPACK_PACKAGE_EXECUTABLE "${PROJECT_NAME}" "${PROJECT_DESCRIPTION}")
set(CPACK_CREATE_DESKTOP_LINKS "${PROJECT_NAME}")

set(CPACK_NSIS_EXTRA_INSTALL_COMMANDS "
    CreateShortCut '$DESKTOP\\\\Cube Dungeon.lnk' '$INSTDIR\\\\bin\\\\${PROJECT_NAME}.exe'
")
set(CPACK_NSIS_EXTRA_UNINSTALL_COMMANDS "
    Delete '$DESKTOP\\\\Cube Dungeon.lnk'
")

if(WIN32)
    set(CPACK_GENERATOR "ZIP;NSIS")
elseif(APPLE)
    set(CPACK_GENERATOR "TGZ;DragNDrop")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set(CPACK_GENERATOR "TGZ;RPM;DEB")
elseif(CMAKE_SYSTEM_NAME STREQUAL "FreeBSD")
    set(CPACK_GENERATOR "TGZ;FREEBSD")
else()
    set(CPACK_GENERATOR "TGZ")
    # probably unix-like
endif()

include(CPack)

if(CD_FORMAT)
    # if formatting and clang format found
    find_program(CLANG_FORMAT_EXE NAMES clang-format)
    if(CLANG_FORMAT_EXE)
        # custom target running on sources
        add_custom_target(cd-format COMMAND ${CLANG_FORMAT_EXE} -i ${CD_SRCS}
            COMMENT "Running clang-format on source files..."
            VERBATIM)
    else()
        message(WARNING "${PROJECT_NAME} ---- cannot find clang-format. Target 'cd-format' will not be available.")
    endif()
endif()

#get_target_property(lib_type raylib TYPE)
#message(STATUS "raylib is a ${lib_type}")
#get_target_property(lib_type2 tomlplusplus::tomlplusplus TYPE)
#message(STATUS "tomlplusplus is a ${lib_type2}")
