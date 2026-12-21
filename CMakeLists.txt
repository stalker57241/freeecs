cmake_minimum_required(VERSION 3.10)

project(freeecs LANGUAGES C VERSION 0.1.0)

add_library(internal src/internal/buffer.c)
target_include_directories(internal PRIVATE $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src/internal>)

add_library(freeecs
    src/common.c
    src/component.c
    src/entitystore.c
    src/system.c
)
target_include_directories(freeecs PUBLIC $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>)
target_link_libraries(freeecs PRIVATE internal)
