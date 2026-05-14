# Stage 1: Build
FROM ubuntu:22.04 AS builder

RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    git \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /build

# Копируем исходный код
COPY . .

# Сборка проекта (релиз, с тестами)
RUN mkdir build && cd build && \
    cmake -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON .. && \
    cmake --build . --config Release --parallel

# Stage 2: Runtime (минимальный образ)
FROM ubuntu:22.04

RUN apt-get update && apt-get install -y \
    libstdc++6 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Копируем собранные исполняемые файлы
COPY --from=builder /build/build/bin/ /app/

# Запуск тестов во время сборки образа (гарантия работоспособности)
RUN /app/unit_tests && \
    for f in /app/scenario_*; do if [ -x "$f" ]; then "$f" || exit 1; fi; done

# Точка входа – основное приложение (поддерживает аргументы командной строки)
ENTRYPOINT ["/app/target_exec"]