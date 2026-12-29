cmake_minimum_required(VERSION 3.28)

project(FridayGame LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Windows: statically link the MSVC C++ runtime.
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY
        "MultiThreaded$<$<CONFIG:Debug>:Debug>"
    )
endif()

# ==========================================
# Dependencies
# ==========================================

if(WIN32)

    set(SDL3_ROOT "C:/api/SDL3/SDL3-3.4.18")
    set(SDL3_IMAGE_ROOT "C:/api/SDL3/SDL3_image-3.4.8")
    set(SDL3_TTF_ROOT "C:/api/SDL3/SDL3_ttf-3.2.2")
    set(SDL3_MIXER_ROOT "C:/api/SDL3/SDL3_mixer-3.2.4")

    list(PREPEND CMAKE_PREFIX_PATH
        "${SDL3_ROOT}"
        "${SDL3_IMAGE_ROOT}"
        "${SDL3_TTF_ROOT}"
        "${SDL3_MIXER_ROOT}"
    )

    find_package(SDL3 REQUIRED CONFIG)
    find_package(SDL3_image REQUIRED CONFIG)
    find_package(SDL3_ttf REQUIRED CONFIG)
    find_package(SDL3_mixer REQUIRED CONFIG)

elseif(UNIX)

    find_package(SDL3 REQUIRED CONFIG)
    find_package(SDL3_image REQUIRED CONFIG)
    find_package(SDL3_ttf REQUIRED CONFIG)
    find_package(SDL3_mixer REQUIRED CONFIG)

    find_package(glm CONFIG REQUIRED)

endif()

# ==========================================
# Friday Engine
# ==========================================

file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_library(FridayEngine STATIC
    ${ENGINE_SOURCES}
)

target_include_directories(FridayEngine
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_precompile_headers(FridayEngine PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src/pch.h"
)

target_link_libraries(FridayEngine
    PUBLIC
        SDL3::SDL3
        SDL3_image::SDL3_image
        SDL3_ttf::SDL3_ttf
        SDL3_mixer::SDL3_mixer
)

target_link_libraries(FridayEngine
    PUBLIC
        EnTT::EnTT
)

if(WIN32)

    target_include_directories(FridayEngine PUBLIC
        "C:/api/glm/include"
    )

elseif(UNIX)

    target_link_libraries(FridayEngine PUBLIC
        glm::glm
    )

endif()

# Compiler warnings
if(MSVC)
    target_compile_options(FridayEngine PRIVATE /W4)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(FridayEngine PRIVATE -Wall -Wextra)
endif()

# ==========================================
# Example Game
# ==========================================

add_subdirectory(Examples/Game)
add_subdirectory(external/entt)
