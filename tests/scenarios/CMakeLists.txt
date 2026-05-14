# Мини-программы для тестовых сценариев (каждая – отдельный исполняемый файл)
set(SCENARIO_SOURCES
    scenario_bubble_sort.cpp
    scenario_quick_sort.cpp
    scenario_insertion_sort.cpp
    scenario_selection_sort.cpp
    scenario_merge_sort.cpp
)

foreach(scenario ${SCENARIO_SOURCES})
    get_filename_component(NAME_WE ${scenario} NAME_WE)
    add_executable(${NAME_WE} ${scenario})
    target_link_libraries(${NAME_WE} PRIVATE SortingVisualizer_lib)
    target_include_directories(${NAME_WE} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../../include)
endforeach()