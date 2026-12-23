# ============================================================================
# HELLFALL - Native C++20 FPS built on a custom framework (NO game engine)
# ----------------------------------------------------------------------------
# Dependencies:
#   - SDL3        (window, input)          : third_party/SDL3 (+ prebuilt static lib)
#   - OpenGL 4.5  (rendering)              : system / vendor driver
#   - GLM         (math)                   : system package or FetchContent
#   - Assimp      (model import)           : system package or FetchContent
#   - stb_image   (texture loading)        : third_party/stb
#   - miniaudio   (audio)                  : third_party/miniaudio.h
# ============================================================================
cmake_minimum_required(VERSION 3.16)
project(Hellfall LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

option(HELLFALL_NO_SDL_MAIN "Do not link SDL's main-replacement (use own main + SDL_SetMainReady)" OFF)
if(APPLE OR UNIX)
    set(HELLFALL_NO_SDL_MAIN ON)
endif()

find_package(OpenGL REQUIRED COMPONENTS OpenGL EGL)

# ---------------------------------------------------------------- SDL3 ------
set(SDL3_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/SDL3/include")
if(WIN32)
    # On Windows place the official SDL3 devel package under third_party/SDL3
    # (SDL3.lib + SDL3.dll) and it will be picked up here.
    find_library(SDL3_LIBRARY NAMES SDL3 SDL3.lib HINTS "${CMAKE_CURRENT_SOURCE_DIR}/third_party/SDL3/lib")
    if(NOT SDL3_LIBRARY)
        message(FATAL_ERROR "SDL3 import library not found. Download the SDL3 devel package for Windows into third_party/SDL3 (see README.md).")
    endif()
else()
    find_library(SDL3_LIBRARY NAMES SDL3
        HINTS "${CMAKE_CURRENT_SOURCE_DIR}/third_party/SDL-release-3.2.8/build"
              "${CMAKE_CURRENT_SOURCE_DIR}/third_party/SDL3/lib")
    if(NOT SDL3_LIBRARY)
        message(FATAL_ERROR "libSDL3.a/.so not found under third_party. See README.md build instructions.")
    endif()
endif()
message(STATUS "HELLFALL: SDL3 include=${SDL3_INCLUDE_DIR} lib=${SDL3_LIBRARY}")

# ----------------------------------------------------------------- GLM ------
find_path(GLM_INCLUDE_DIR glm/glm.hpp PATHS /usr/include /usr/local/include)
if(NOT GLM_INCLUDE_DIR)
    include(FetchContent)
    FetchContent_Declare(glm URL https://github.com/g-truc/glm/archive/refs/tags/1.0.1.tar.gz)
    FetchContent_MakeAvailable(glm)
    set(GLM_INCLUDE_DIR ${glm_SOURCE_DIR})
endif()
message(STATUS "HELLFALL: GLM at ${GLM_INCLUDE_DIR}")

# -------------------------------------------------------------- Assimp ------
find_path(ASSIMP_INCLUDE_DIR assimp/Importer.hpp)
find_library(ASSIMP_LIBRARY NAMES assimp)
if(NOT ASSIMP_INCLUDE_DIR OR NOT ASSIMP_LIBRARY)
    include(FetchContent)
    FetchContent_Declare(assimp URL https://github.com/assimp/assimp/archive/refs/tags/v5.4.3.tar.gz)
    set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(ASSIMP_INSTALL OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(assimp)
    set(ASSIMP_INCLUDE_DIR ${assimp_SOURCE_DIR}/include)
    set(ASSIMP_LIBRARY assimp)
endif()
message(STATUS "HELLFALL: Assimp at ${ASSIMP_LIBRARY}")

# --------------------------------------------------------------- Sources ----
file(GLOB_RECURSE HELLFALL_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
add_executable(hellfall ${HELLFALL_SOURCES})

target_include_directories(hellfall PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
    "${CMAKE_CURRENT_SOURCE_DIR}/third_party"
    "${CMAKE_CURRENT_SOURCE_DIR}/third_party/stb"
    "${SDL3_INCLUDE_DIR}"
    "${GLM_INCLUDE_DIR}"
    "${ASSIMP_INCLUDE_DIR}"
)

target_compile_definitions(hellfall PRIVATE
    $<$<BOOL:${HELLFALL_NO_SDL_MAIN}>:SDL_APP_SDL_MAIN_HANDLED=$<0>>
)
if(HELLFALL_NO_SDL_MAIN)
    target_compile_definitions(hellfall PRIVATE HELLFALL_NO_SDL_MAIN=1)
endif()

if(MSVC)
    target_compile_options(hellfall PRIVATE /W3 /permissive- /utf-8)
else()
    target_compile_options(hellfall PRIVATE -Wall -Wextra -Wno-unused-parameter)
endif()

target_link_libraries(hellfall PRIVATE
    "${SDL3_LIBRARY}"
    OpenGL::GL OpenGL::EGL
    "${ASSIMP_LIBRARY}"
)

if(UNIX)
    target_link_libraries(hellfall PRIVATE pthread dl m)
endif()
if(WIN32)
    target_link_libraries(hellfall PRIVATE winmm version imm32 setupapi user32 gdi32 ole32)
    set_target_properties(hellfall PROPERTIES WIN32_EXECUTABLE $<$<NOT:$<BOOL:${HELLFALL_NO_SDL_MAIN}>>:TRUE>)
endif()

# Copy assets next to the binary so relative paths work from the build dir.
add_custom_command(TARGET hellfall POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets" "$<TARGET_FILE_DIR:hellfall>/assets"
)
