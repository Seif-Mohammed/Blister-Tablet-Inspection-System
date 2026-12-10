cmake_minimum_required(VERSION 3.20)
project(BlisterTabletInspection VERSION 0.1.0 LANGUAGES CXX)

option(BTI_BUILD_TESTS "Build native API tests" ON)
option(BTI_BUILD_EXAMPLE "Build native example" ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenCV 4 REQUIRED COMPONENTS core imgproc)

add_library(BlisterInspection SHARED
    src/blister_inspection_api.cpp
    src/inspection_engine.cpp
)
target_include_directories(BlisterInspection
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src ${OpenCV_INCLUDE_DIRS}
)
target_link_libraries(BlisterInspection PRIVATE ${OpenCV_LIBS})
target_compile_definitions(BlisterInspection PRIVATE BTI_BUILD_DLL)
set_target_properties(BlisterInspection PROPERTIES
    OUTPUT_NAME "BlisterInspection"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
)

if(MSVC)
    target_compile_options(BlisterInspection PRIVATE /W4 /permissive-)
endif()

if(BTI_BUILD_EXAMPLE)
    add_executable(bti_example examples/native_example.cpp)
    target_include_directories(bti_example PRIVATE include)
    target_link_libraries(bti_example PRIVATE BlisterInspection)
endif()

if(BTI_BUILD_TESTS)
    enable_testing()
    add_executable(bti_api_test tests/api_test.cpp)
    target_include_directories(bti_api_test PRIVATE include)
    target_link_libraries(bti_api_test PRIVATE BlisterInspection)
    add_test(NAME bti_api_test COMMAND bti_api_test)
endif()
