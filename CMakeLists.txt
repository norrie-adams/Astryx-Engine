cmake_minimum_required(VERSION 3.15)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

if(WIN32)
    # Replace "triplets" with the exact folder path containing your x64-windows.cmake
    set(VCPKG_OVERLAY_TRIPLETS "${CMAKE_CURRENT_SOURCE_DIR}/cmake/triplets" CACHE STRING "")
    set(VCPKG_TARGET_TRIPLET "x64-windows" CACHE STRING "")
endif()

if(DEFINED ENV{VCPKG_ROOT} AND NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")
endif()

project(AstryxEngine VERSION 0.4.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

# AddressSanitizer 
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    if (NOT WIN32)
        if(MSVC)
            add_compile_options(/fsanitize=address /Zi)
        elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
            add_compile_options(-fsanitize=address -fno-omit-frame-pointer -g)
            add_link_options(-fsanitize=address)
        endif()
    endif()
endif()

# Core graphics system driver package
find_package(OpenGL REQUIRED)

# GLAD
add_library(glad STATIC external/glad/src/glad.c)
target_include_directories(glad PUBLIC external/glad/include)
target_link_libraries(glad PUBLIC OpenGL::GL)

# Stop GLFW from including GLAD
add_compile_definitions(GLFW_INCLUDE_NONE)

if(MINGW)
    add_link_options(-static)
endif()

# OpenGL Backend Config
option(ASTRYX_USE_OPENGL_46 "Use OpenGL 4.6 backend" ON)

add_subdirectory(engine)

option(BUILD_SANDBOX "Build the sandbox developer mode application" ON)
option(BUILD_TESTS "Build the unit tests" ON)

# Enables the built-in CTest testing framework
if(BUILD_TESTS)
    add_subdirectory(tests)
endif()

if(BUILD_SANDBOX)
    add_subdirectory(sandbox)
endif()
