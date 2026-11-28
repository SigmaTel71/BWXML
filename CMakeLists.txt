cmake_minimum_required(VERSION 3.28)
project(BWXML VERSION 1.2.0)
set_property(GLOBAL PROPERTY USE_FOLDERS ON)
set_property(GLOBAL PROPERTY PREDEFINED_TARGETS_FOLDER "CMake Tasks")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

set(BUILD_SHARED_LIBS OFF)

include(FetchContent)

set(CMAKE_FOLDER "Third-Party")
set(PUGIXML_INSTALL OFF)
FetchContent_Declare(pugixml SYSTEM EXCLUDE_FROM_ALL
    GIT_REPOSITORY https://github.com/zeux/pugixml
    GIT_TAG v1.16
    GIT_SHALLOW TRUE
    FIND_PACKAGE_ARGS NAMES pugixml CONFIG)

set(BASE64_ENABLE_TESTING OFF)
FetchContent_Declare(TLbase64 SYSTEM EXCLUDE_FROM_ALL
    GIT_REPOSITORY https://github.com/tobiaslocker/base64
    GIT_TAG 8d96a2a737ac1396304b1de289beb3a5ea0cb752
    GIT_SHALLOW TRUE)

FetchContent_MakeAvailable(pugixml TLbase64)
unset(CMAKE_FOLDER)

add_subdirectory(src/bwxml-lib)

# CLI
option(BUILD_BWXML_TOOL "Build CLI BWXML tool" OFF)
if (BUILD_BWXML_TOOL)
    set(ARGS_BUILD_EXAMPLE OFF CACHE BOOL "")
    set(ARGS_BUILD_UNITTESTS OFF CACHE BOOL "")
    set(BUILD_GMOCK OFF CACHE BOOL "")
    FetchContent_Declare(args SYSTEM EXCLUDE_FROM_ALL
        GIT_REPOSITORY https://github.com/Taywee/args/
        GIT_TAG 6.6.1
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(args)

    add_subdirectory(src/bwxml-cli)
endif()

# Python
option(BUILD_PYTHON_MODULE "Build Python module" ON)
if(BUILD_PYTHON_MODULE)
    find_package(Python 2.6.4 COMPONENTS Interpreter Development.Module QUIET)
    if (NOT Python_FOUND)
        find_package(Python 3 COMPONENTS Interpreter Development.Module REQUIRED)
    endif()
    
    add_subdirectory(src/bwxml-python)
endif()

# CPack
set(CPACK_PACKAGE_DESCRIPTION "A tool for packing and unpacking BigWorld compressed data sections from/to plain XML")
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
set(CPACK_PACKAGE_CONTACT "Vitaly Orekhov <vkvo2000@vivaldi.net>")

include(CPack)