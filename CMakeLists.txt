cmake_minimum_required(VERSION 3.10)

project(SortingVisualizer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(target_exec
    src/main.cpp
    src/App.cpp
    src/ConsoleVisualizer.cpp
    src/SortAlgorithmFactory.cpp
    src/algorithms/BubbleSort.cpp
    src/algorithms/QuickSort.cpp
    src/algorithms/InsertionSort.cpp
    src/algorithms/SelectionSort.cpp
    src/algorithms/MergeSort.cpp
)

target_include_directories(target_exec PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if (MSVC)
    target_compile_options(target_exec PRIVATE /W4)
else()
    target_compile_options(target_exec PRIVATE -Wall -Wextra -Wpedantic)
endif()
