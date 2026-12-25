cmake_minimum_required(VERSION 3.16)
project(CubeDungeon VERSION 0.2.6)
option(CD_FORMAT "Add clang-format support" ON)
if(EMSCRIPTEN)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -s USE_GLFW=3 -s ASSERTIONS=1 -s WASM=1 -s ASYNCIFY -s GL_ENABLE_GET_PROC_ADDRESS=1 --preload-file ${CMAKE_SOURCE_DIR}/share/CubeDungeon/res@/res -sNO_DISABLE_EXCEPTION_CATCHING")
        set(CMAKE_EXECUTABLE_SUFFIX ".html")
endif()
if(EMSCRIPTEN OR WIN32)
    include(FetchContent)
    FetchContent_Declare(
    	raylib
    	GIT_REPOSITORY https://github.com/raysan5/raylib.git
    	GIT_TAG 6.0
    )
    #FetchContent_Declare(
    #    lipsum-cpp
    #    GIT_REPOSITORY https://github.com/LambBread/lipsum-cpp.git
    #    GIT_TAG master
    #)
    FetchContent_MakeAvailable(raylib)
    #FetchContent_MakeAvailable(lipsum-cpp)
else()
    find_package(raylib REQUIRED)
    #find_package(lipsum-cpp REQUIRED)
endif()


file(GLOB_RECURSE CD_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp")
set(CMAKE_CXX_STANDARD 20)
add_executable(CubeDungeon "${CD_SRCS}")
target_link_libraries(CubeDungeon raylib)
target_precompile_headers(CubeDungeon PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/pch.hpp")
target_compile_definitions(CubeDungeon PRIVATE CD_VERSION="${CMAKE_PROJECT_VERSION}")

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

target_compile_options(CubeDungeon PRIVATE
  $<$<COMPILE_LANGUAGE:CXX>:${PROJECT_WARNINGS_CXX}>
  $<$<COMPILE_LANGUAGE:C>:${PROJECT_WARNINGS_C}>
)

install(TARGETS CubeDungeon
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)
install(DIRECTORY "${CMAKE_SOURCE_DIR}/share/"
    DESTINATION share
)

if(CD_FORMAT)
    # if formatting and clang format found
    find_program(CLANG_FORMAT_EXE NAMES clang-format)
    if(CLANG_FORMAT_EXE)
        # custom target running on sources
        add_custom_target(cd-format COMMAND ${CLANG_FORMAT_EXE} -i ${CD_SRCS}
            COMMENT "Running clang-format on source files..."
            VERBATIM)
    else()
        message(WARNING "CubeDungeon ---- cannot find clang-format. Target 'cd-format' will not be available.")
    endif()
endif()
