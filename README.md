# Sorting Visualizer

Консольное приложение на C++17 для визуализации алгоритмов сортировки.

## Возможности

- Bubble Sort
- Quick Sort
- Insertion Sort
- Selection Sort
- Merge Sort
- генерация случайного массива
- управление через меню
- визуализация массива в виде столбцов

## Сборка

### Локальная сборка

```bash
# Клонирование репозитория
git clone <repository-url>
cd SortingVisualizer

# Сборка проекта
cmake -S . -B build
cmake --build build --parallel

# Запуск (интерактивный режим)
cd build
./bin/target_exec

# Или с аргументами командной строки
./bin/target_exec --algorithm Quick --size 10 --speed 50
./bin/target_exec --array "5,2,8,1,9,4"
```


## Запуск unit-тестов
```bash
# Сборка с тестами
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --parallel

# Запуск всех unit-тестов (Catch2)
cd build
./bin/unit_tests

# Запуск конкретных тестов
./bin/unit_tests [bubble]
./bin/unit_tests [quick]
./bin/unit_tests [factory]

# Запуск отдельных сценариев
./bin/scenario_bubble_sort
./bin/scenario_quick_sort
./bin/scenario_insertion_sort
./bin/scenario_selection_sort
./bin/scenario_merge_sort
```


## Docker
``` bash
# Сборка образа (многостадийная сборка)
docker build -t sorting_visualizer .

# Интерактивный режим (меню)
docker run -it --rm sorting_visualizer

# Неинтерактивный режим с аргументами
docker run --rm sorting_visualizer --algorithm Merge --size 15 --speed 30

# С пользовательским массивом
docker run --rm sorting_visualizer --array "10,7,3,9,1,5"

# Запуск только тестов
docker run --rm --entrypoint /app/unit_tests sorting_visualizer

# Запуск конкретного сценария
docker run --rm --entrypoint /app/scenario_quick_sort sorting_visualizer
```

## Использованные библиотеки

- стандартная библиотека C++17
