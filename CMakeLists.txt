cmake_minimum_required(VERSION 3.20)
project(AskalClient VERSION 0.1.0 LANGUAGES CXX)

option(ASKAL_BUILD_TESTS "Build the core test executable" ON)

add_library(askal_core
    src/module_registry.cpp
    src/module_catalog.cpp
    src/config_store.cpp
    src/bedrock_version.cpp
    src/pack_installer.cpp
)
target_include_directories(askal_core PUBLIC include)
target_compile_features(askal_core PUBLIC cxx_std_20)
if(MSVC)
    target_compile_options(askal_core PRIVATE /W4 /permissive- /EHsc)
else()
    target_compile_options(askal_core PRIVATE -Wall -Wextra -Wpedantic -Wconversion)
endif()

add_executable(askal src/main.cpp)
target_link_libraries(askal PRIVATE askal_core)

if(ASKAL_BUILD_TESTS)
    enable_testing()
    add_executable(askal_tests tests/core_tests.cpp)
    target_link_libraries(askal_tests PRIVATE askal_core)
    add_test(NAME askal_core_tests COMMAND askal_tests)
endif()

if(WIN32)
    add_executable(askal_gui WIN32 src/win32_gui.cpp)
    target_link_libraries(askal_gui PRIVATE askal_core user32 gdi32)
    target_compile_definitions(askal_gui PRIVATE UNICODE _UNICODE)
    target_link_libraries(askal PRIVATE shell32)
endif()
