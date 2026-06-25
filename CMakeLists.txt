cmake_minimum_required(VERSION 3.10.0)
enable_testing()

project(deeplearning VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(JPEG REQUIRED)
find_package(PNG REQUIRED)

add_executable(deeplearning main.cpp)

add_subdirectory(third-party/eigen-5.0.0)

target_include_directories(deeplearning PRIVATE ${JPEG_INCLUDE_DIR})

target_link_libraries(
    deeplearning
    PRIVATE
    Eigen3::Eigen
    PRIVATE
    ${JPEG_LIBRARIES}
    PNG::PNG
)

install(
    TARGETS deeplearning
    RUNTIME DESTINATION bin
)

add_executable(test_vector
    tests/myvector.cpp
)

add_test(
    NAME VectorTest
    COMMAND test_vector
)
