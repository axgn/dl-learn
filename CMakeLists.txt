cmake_minimum_required(VERSION 3.10.0)
project(deeplearning VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(JPEG REQUIRED)

add_executable(deeplearning main.cpp)

add_subdirectory(third-party/eigen-5.0.0)

target_include_directories(deeplearning PRIVATE ${JPEG_INCLUDE_DIR})


target_link_libraries(
    deeplearning
    PRIVATE
    Eigen3::Eigen
    PRIVATE
    ${JPEG_LIBRARIES}
)


