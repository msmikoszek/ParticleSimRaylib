cmake_minimum_required(VERSION 3.10)

project("TestingGrounds")
file(GLOB SRC_FILES "src/*.cpp")
add_executable(${PROJECT_NAME} ${SRC_FILES})
set(CMAKE_CXX_STANDARD 20)

# raylib
find_package(raylib REQUIRED)
target_link_libraries(${PROJECT_NAME}
    raylib
    m
    pthread
    dl
    rt
    X11
)