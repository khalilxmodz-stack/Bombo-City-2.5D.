cmake_minimum_required(VERSION 3.16)
project(BomboCity VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenGL REQUIRED)
find_package(PkgConfig REQUIRED)

set(BOMBO_SOURCE_HTML "\${CMAKE_CURRENT_SOURCE_DIR}/assets/source/index.html")
if(EXISTS "\${BOMBO_SOURCE_HTML}")
    find_package(Python3 REQUIRED COMPONENTS Interpreter)
    execute_process(
        COMMAND \${Python3_EXECUTABLE} \${CMAKE_CURRENT_SOURCE_DIR}/tools/extract_assets.py
                \${BOMBO_SOURCE_HTML} --output \${CMAKE_CURRENT_SOURCE_DIR}/assets/atlases
        RESULT_VARIABLE BOMBO_ASSET_EXTRACT_RESULT
    )
    if(NOT BOMBO_ASSET_EXTRACT_RESULT EQUAL 0)
        message(FATAL_ERROR "Failed to extract the original KIX CITY sprite atlases")
    endif()
endif()

pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)
pkg_check_modules(SDL2_IMAGE REQUIRED IMPORTED_TARGET SDL2_image)

add_executable(bombo-city
    src/main.cpp
    src/collision.c
)
target_include_directories(bombo-city PRIVATE include)
target_link_libraries(bombo-city PRIVATE PkgConfig::SDL2 PkgConfig::SDL2_IMAGE OpenGL::GL)
target_compile_definitions(bombo-city PRIVATE BOMBO_ASSET_DIR="\${CMAKE_CURRENT_SOURCE_DIR}/assets")
if(MSVC)
    target_compile_options(bombo-city PRIVATE /W4)
else()
    target_compile_options(bombo-city PRIVATE -Wall -Wextra -Wpedantic)
endif()

install(TARGETS bombo-city RUNTIME DESTINATION bin)

include(CTest)
if(BUILD_TESTING)
    add_executable(bombo-collision-tests tests/collision_test.c src/collision.c)
    target_include_directories(bombo-collision-tests PRIVATE include)
    add_test(NAME collision-tests COMMAND bombo-collision-tests)
endif()
