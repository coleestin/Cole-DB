cmake_minimum_required(VERSION 3.16)
project(DatabaseEngine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(database
    src/main.cpp
    src/storage/int64_column.cpp
    src/storage/table.cpp
    src/execution/scan.cpp
    src/execution/table_scan.cpp
    src/execution/filter.cpp
    src/execution/project.cpp
)
