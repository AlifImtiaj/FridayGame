
file (GLOB_RECURSE GAME_SOURCE_FILES "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_executable(Game ${GAME_SOURCE_FILES}
)

target_include_directories(Game
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(Game
    PRIVATE
        FridayEngine
)

target_compile_features(Game PRIVATE cxx_std_20)

set_target_properties(Game PROPERTIES
    CXX_EXTENSIONS OFF
)

# Compiler-specific settings
if(MSVC)

    message(STATUS "Building Game with MSVC")

    target_compile_options(Game PRIVATE
        /W4
        /permissive-
    )

elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")

    message(STATUS "Building Game with GCC")

    target_compile_options(Game PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )

endif()