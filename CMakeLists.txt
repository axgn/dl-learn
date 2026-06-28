cmake_minimum_required(VERSION 3.10.0)
enable_testing()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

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

add_custom_command(TARGET deeplearning POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E remove_directory
    $<TARGET_FILE_DIR:deeplearning>/test

    COMMAND ${CMAKE_COMMAND} -E remove_directory
    $<TARGET_FILE_DIR:deeplearning>/test2

    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/test
    $<TARGET_FILE_DIR:deeplearning>/test

    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/test2
    $<TARGET_FILE_DIR:deeplearning>/test2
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
