cmake_minimum_required(VERSION 3.16)
project(CubeDungeon 
    VERSION 0.2.8
    LANGUAGES C CXX
    DESCRIPTION "A platformer written in C++ where you try to escape the maze.")

#if(EMSCRIPTEN OR WIN32)
#    set(CD_USE_FETCHCONTENT_VALUE ON)
#else()
#    set(CD_USE_FETCHCONTENT_VALUE OFF)
#endif()

option(CD_FORMAT "Add clang-format support" ON)
option(CD_USE_FETCHCONTENT "Use FetchContent instead of find_package" ON)
option(CD_ALLOW_UNSUPPORTED "Allow unsupported platforms" OFF)

if(EMSCRIPTEN)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -s USE_GLFW=3 -s ASSERTIONS=1 -s WASM=1 -s ASYNCIFY -s GL_ENABLE_GET_PROC_ADDRESS=1 --preload-file ${CMAKE_SOURCE_DIR}/share/CubeDungeon/res@/res -sNO_DISABLE_EXCEPTION_CATCHING")
        set(CMAKE_EXECUTABLE_SUFFIX ".html")
endif()

include(FetchContent)
if(CD_USE_FETCHCONTENT)
    FetchContent_Declare(
    	raylib
    	GIT_REPOSITORY https://github.com/raysan5/raylib.git
    	GIT_TAG 6.0
    )
    FetchContent_Declare(
        tomlplusplus
        GIT_REPOSITORY https://github.com/marzer/tomlplusplus.git
        GIT_TAG v3.5.2
    )
    FetchContent_MakeAvailable(raylib)
    FetchContent_MakeAvailable(tomlplusplus)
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
target_link_libraries(${PROJECT_NAME} raylib tomlplusplus::tomlplusplus Threads::Threads)
target_precompile_headers(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/pch.hpp")
target_compile_definitions(${PROJECT_NAME} PRIVATE CD_VERSION="${CMAKE_PROJECT_VERSION}")
if(CD_ALLOW_UNSUPPORTED)
    target_compile_definitions(${PROJECT_NAME} PRIVATE CD_ALLOW_UNSUPPORTED_PLATFORM)
endif()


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
install(DIRECTORY "${CMAKE_SOURCE_DIR}/share/"
    DESTINATION share
)
set(CPACK_PACKAGE_NAME "cube-dungeon-platformer")
set(CPACK_PACKAGE_VENDOR "LambBread")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY ${PROJECT_DESCRIPTION})
set(CPACK_PACKAGE_INSTALL_DIRECTORY "${PROJECT_NAME}")
set(CPACK_PROJECT_VERSION_MAJOR ${PROJECT_VERSION_MAJOR})
set(CPACK_PROJECT_VERSION_MINOR ${PROJECT_VERSION_MINOR})
set(CPACK_PROJECT_VERSION_PATCH ${PROJECT_VERSION_PATCH})
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
set(CPACK_RESOURCE_FILE_README "${CMAKE_CURRENT_SOURCE_DIR}/README.md")
set(CPACK_PACKAGE_DESCRIPTION_FILE "${CMAKE_CURRENT_SOURCE_DIR}/README.md")

if(UNIX)
    set(CPACK_GENERATOR "TGZ")
endif()

if(WIN32)
    set(CPACK_GENERATOR "ZIP;NSIS")
 
# TODO: make sure this works!
    set(CPACK_NSIS_MUI_ICON "${CMAKE_CURRENT_SOURCE_DIR}/share/${PROJECT_NAME}/${PROJECT_NAME}.ico")
    set(CPACK_NSIS_MUI_UNIICON "${CMAKE_CURRENT_SOURCE_DIR}/share/${PROJECT_NAME}/${PROJECT_NAME}.ico")
    set(CPACK_NSIS_INSTALLED_ICON_NAME "bin\\\\${PROJECT_NAME}.exe")

    set(CPACK_PACKAGE_EXECUTABLE "${PROJECT_NAME}" "${PROJECT_DESCRIPTION}")
    set(CPACK_CREATE_DESKTOP_LINKS "${PROJECT_NAME}")

    set(CPACK_NSIS_EXTRA_INSTALL_COMMANDS "
        CreateShortCut '$DESKTOP\\\\Cube Dungeon.lnk' '$INSTDIR\\\\bin\\\\${PROJECT_NAME}.exe'
    ")
    set(CPACK_NSIS_EXTRA_UNINSTALL_COMMANDS "
        Delete '$DESKTOP\\\\Cube Dungeon.lnk'
    ")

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
