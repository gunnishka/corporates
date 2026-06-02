include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

add_executable(warehouse_tests
    test_main.cpp
    test_product.cpp
    test_logger.cpp
    test_filemanager.cpp
    test_warehouse.cpp
    test_scenarios.cpp
)

target_include_directories(warehouse_tests PRIVATE ${CMAKE_SOURCE_DIR}/src)

target_sources(warehouse_tests PRIVATE
    ${CMAKE_SOURCE_DIR}/src/Warehouse.cpp
    ${CMAKE_SOURCE_DIR}/src/Logger.cpp
    ${CMAKE_SOURCE_DIR}/src/FileManager.cpp
)

target_link_libraries(warehouse_tests PRIVATE gtest_main)

include(GoogleTest)
gtest_discover_tests(warehouse_tests)