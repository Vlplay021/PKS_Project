# Unit tests with Catch2
add_executable(unit_tests
    test_algorithms.cpp
    test_factory.cpp
    test_app.cpp
    test_visualizer.cpp
)

target_link_libraries(unit_tests PRIVATE SortingVisualizer_lib Catch2::Catch2WithMain)
target_include_directories(unit_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../include)

include(CTest)
include(Catch)
catch_discover_tests(unit_tests)

# Мини-программы для тестовых сценариев
add_subdirectory(scenarios)