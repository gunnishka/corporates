cmake_minimum_required(VERSION 3.14)
project(WarehouseSystem VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Основная библиотека склада
add_library(warehouse_lib STATIC
    src/Warehouse.cpp
    src/Logger.cpp
    src/FileManager.cpp
)
target_include_directories(warehouse_lib PUBLIC src)

# Исполняемый файл приложения
add_executable(warehouse src/main.cpp)
target_link_libraries(warehouse warehouse_lib)

# Опция сборки тестов (по умолчанию ВКЛ)
option(BUILD_TESTS "Build unit tests and scenarios" ON)

if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()