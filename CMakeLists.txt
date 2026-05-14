cmake_minimum_required(VERSION 3.10)

project(SortingVisualizer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Удобные пути для бинарных файлов
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

option(BUILD_TESTING "Build tests" ON)

# Статическая библиотека с основной логикой (без main)
add_library(SortingVisualizer_lib STATIC
    src/App.cpp
    src/ConsoleVisualizer.cpp
    src/SortAlgorithmFactory.cpp
    src/algorithms/BubbleSort.cpp
    src/algorithms/QuickSort.cpp
    src/algorithms/InsertionSort.cpp
    src/algorithms/SelectionSort.cpp
    src/algorithms/MergeSort.cpp
)

target_include_directories(SortingVisualizer_lib PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if (MSVC)
    target_compile_options(SortingVisualizer_lib PRIVATE /W4)
else()
    target_compile_options(SortingVisualizer_lib PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Исполняемый файл приложения
add_executable(target_exec src/main.cpp)
target_link_libraries(target_exec PRIVATE SortingVisualizer_lib)
target_include_directories(target_exec PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Тестирование
if(BUILD_TESTING)
    include(FetchContent)
    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG        v3.4.0
    )
    FetchContent_MakeAvailable(Catch2)

    add_subdirectory(tests)
endif()