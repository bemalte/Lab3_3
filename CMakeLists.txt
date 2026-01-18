cmake_minimum_required(VERSION 3.10)
project(DataStructuresLab VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Настройки компилятора
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -pedantic")
endif()

# Опции проекта
option(BUILD_TESTS "Build tests" ON)
option(ENABLE_COVERAGE "Enable code coverage" OFF)

# Настройки для покрытия кода
if(ENABLE_COVERAGE)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --coverage -O0 -g")
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} --coverage")
endif()

# Подключаем GoogleTest
if(BUILD_TESTS)
    enable_testing()
    
    # Ищем GoogleTest
    find_package(GTest REQUIRED)
    include_directories(${GTEST_INCLUDE_DIRS})
    
    # Добавляем тестовые файлы
    add_subdirectory(tests)
endif()

# Основные заголовочные файлы
set(HEADER_FILES
    Array.h
    SinglyLinkedList.h
    DoublyLinkedList.h
    Queue.h
    Stack.h
    tree.h
    hash.h
)
