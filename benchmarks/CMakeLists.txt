cmake_minimum_required(VERSION 3.10)
project(Benchmarks)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Находим Google Benchmark (если установлен)
find_package(benchmark QUIET)

if(benchmark_FOUND)
    message(STATUS "Google Benchmark найден")
else()
    message(WARNING "Google Benchmark не найден, используем простые бенчмарки")
endif()

# Создаем исполняемый файл для бенчмарков
add_executable(run_benchmarks ../benchmark_comparison.cpp
    ../Array.h
    ../SinglyLinkedList.h
    ../DoublyLinkedList.h
    ../Queue.h
    ../Stack.h
    ../tree.h
    ../hash.h
)

# Устанавливаем флаги оптимизации
target_compile_options(run_benchmarks PRIVATE -O2 -march=native)
target_link_libraries(run_benchmarks)

# Если Google Benchmark найден, создаем дополнительные бенчмарки
if(benchmark_FOUND)
    add_executable(google_benchmarks google_benchmarks.cpp
        ../Array.h
        ../SinglyLinkedList.h
        ../DoublyLinkedList.h
        ../Queue.h
        ../Stack.h
        ../tree.h
        ../hash.h
    )
    
    target_compile_options(google_benchmarks PRIVATE -O2 -march=native)
    target_link_libraries(google_benchmarks benchmark::benchmark)
endif()
