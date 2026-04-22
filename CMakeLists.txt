cmake_minimum_required(VERSION 4.1)
project(mgl2)

add_compile_options(-Wall -Wextra -g)

add_executable(${PROJECT_NAME}
    libs/src/glad.c

    src/main.c
)

include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/libs/include/)
target_link_libraries(${PROJECT_NAME} PRIVATE glfw m)
