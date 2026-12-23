cmake_minimum_required(VERSION 3.28)

set(PROJECT_NAME LoadingTests)

project(${PROJECT_NAME} CXX)

include("${CMAKE_CURRENT_SOURCE_DIR}/../../cmake/GenerateExampleScript.cmake")
generate_example_script(${PROJECT_NAME})

add_executable(${PROJECT_NAME} src/main.cpp)

target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_link_libraries(${PROJECT_NAME} PRIVATE Engine::Engine)

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_17)