cmake_minimum_required(VERSION 3.21)

# The only place the game is named
project(MyGame)

set(SURF_ENGINE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Engine" CACHE PATH "Render-Workshop checkout to build against")

add_subdirectory("${SURF_ENGINE_DIR}" Engine)

file(GLOB_RECURSE source_list CONFIGURE_DEPENDS RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}" "Source/*.cpp" "Source/*.h")

add_executable(${PROJECT_NAME} ${source_list})

surf_setup_game(${PROJECT_NAME})

source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${source_list})

set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT ${PROJECT_NAME})
