cmake_minimum_required(VERSION 3.24)
project(OurSonicEX VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
set(SDL_SHARED ON CACHE BOOL "" FORCE)
set(SDL_STATIC OFF CACHE BOOL "" FORCE)
FetchContent_Declare(SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-3.2.10
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(SDL3)

set(OURSONIC_SOURCES
    src/main.cpp
    src/gameplay/Player.cpp
    src/engine/Game.cpp
    src/world/Chunk.cpp
    src/world/ChunkWorld.cpp
    src/world/LegacyLevelData.cpp
)

if(ANDROID)
    add_library(main SHARED ${OURSONIC_SOURCES})
    set_target_properties(main PROPERTIES OUTPUT_NAME main)
    target_link_libraries(main PRIVATE SDL3::SDL3)
else()
    add_executable(oursonic ${OURSONIC_SOURCES})
    target_link_libraries(oursonic PRIVATE SDL3::SDL3)
endif()

if(ANDROID)
    target_include_directories(main PRIVATE src)
else()
    target_include_directories(oursonic PRIVATE src)
endif()
