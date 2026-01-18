#!/bin/bash

# Скрипт для генерации HTML отчета о покрытии кода с помощью lcov

# Цвета для вывода
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

echo -e "${GREEN}=== Генерация отчета о покрытии кода ===${NC}"

# Проверяем установлен ли lcov
if ! command -v lcov &> /dev/null; then
    echo -e "${RED}Ошибка: lcov не установлен${NC}"
    echo "Установите lcov: sudo apt-get install lcov"
    exit 1
fi

# Проверяем установлен ли genhtml
if ! command -v genhtml &> /dev/null; then
    echo -e "${RED}Ошибка: genhtml не установлен${NC}"
    echo "Установите lcov (genhtml входит в него): sudo apt-get install lcov"
    exit 1
fi

# Проверяем наличие CMakeLists.txt
if [ ! -f "CMakeLists.txt" ]; then
    echo -e "${RED}Ошибка: CMakeLists.txt не найден${NC}"
    echo "Создайте CMakeLists.txt в корневой директории проекта"
    exit 1
fi

# Проверяем наличие tests/CMakeLists.txt
if [ ! -f "tests/CMakeLists.txt" ]; then
    echo -e "${YELLOW}Предупреждение: tests/CMakeLists.txt не найден${NC}"
    echo "Создаю tests/CMakeLists.txt..."
    # Создаем простой CMakeLists.txt для тестов
    cat > tests/CMakeLists.txt << 'EOF'
# CMakeLists.txt для тестов

# Тесты для Array
add_executable(array_test array_test.cpp ../Array.h)
target_link_libraries(array_test GTest::gtest GTest::gtest_main)

# Тесты для SinglyLinkedList
add_executable(slist_test slist_test.cpp ../SinglyLinkedList.h)
target_link_libraries(slist_test GTest::gtest GTest::gtest_main)

# Тесты для DoublyLinkedList
add_executable(dlist_test dlist_test.cpp ../DoublyLinkedList.h)
target_link_libraries(dlist_test GTest::gtest GTest::gtest_main)

# Тесты для Queue
add_executable(queue_test queue_test.cpp ../Queue.h)
target_link_libraries(queue_test GTest::gtest GTest::gtest_main)

# Тесты для Stack
add_executable(stack_test stack_test.cpp ../Stack.h)
target_link_libraries(stack_test GTest::gtest GTest::gtest_main)

# Тесты для BinarySearchTree
add_executable(tree_test tree_test.cpp ../tree.h)
target_link_libraries(tree_test GTest::gtest GTest::gtest_main)

# Тесты для HashTable
add_executable(hash_test hash_test.cpp ../hash.h)
target_link_libraries(hash_test GTest::gtest GTest::gtest_main)

# Общий тестовый исполняемый файл
add_executable(runAllTests
    array_test.cpp
    slist_test.cpp
    dlist_test.cpp
    queue_test.cpp
    stack_test.cpp
    tree_test.cpp
    hash_test.cpp
    ../Array.h
    ../SinglyLinkedList.h
    ../DoublyLinkedList.h
    ../Queue.h
    ../Stack.h
    ../tree.h
    ../hash.h
)
target_link_libraries(runAllTests GTest::gtest GTest::gtest_main)
EOF
    echo "Файл tests/CMakeLists.txt создан"
fi

# Создаем директорию для сборки с покрытием если ее нет
BUILD_DIR="build_coverage"
if [ ! -d "$BUILD_DIR" ]; then
    echo "Создаю директорию для сборки с покрытием: $BUILD_DIR"
    mkdir -p "$BUILD_DIR"
fi

# Переходим в директорию сборки
cd "$BUILD_DIR" || exit 1

# Настраиваем CMake с включением покрытия
echo "Настраиваю CMake с включением покрытия..."
cmake -DCMAKE_BUILD_TYPE=Debug \
      -DENABLE_COVERAGE=ON \
      ..

# Собираем проект
echo "Собираю проект..."
make -j$(nproc)

# Запускаем тесты
echo "Запускаю тесты..."
if [ -f "./tests/runAllTests" ]; then
    ./tests/runAllTests
elif [ -f "./runAllTests" ]; then
    ./runAllTests
else
    # Запускаем отдельные тесты
    echo "Запускаю отдельные тесты..."
    for test in array_test slist_test dlist_test queue_test stack_test tree_test hash_test; do
        if [ -f "./tests/$test" ]; then
            echo "Запускаю $test..."
            ./tests/$test
        fi
    done
fi

# Собираем данные о покрытии
echo "Собираю данные о покрытии..."
lcov --capture --directory . --output-file coverage.info

# Фильтруем системные файлы
echo "Фильтрую системные файлы..."
lcov --remove coverage.info \
    '/usr/*' \
    '*/tests/*' \
    '*/build/*' \
    '*/deps/*' \
    '*/Catch2/*' \
    '*/_deps/*' \
    --output-file coverage_filtered.info

# Генерируем HTML отчет
REPORT_DIR="../coverage_report"
echo "Генерирую HTML отчет в $REPORT_DIR..."
genhtml coverage_filtered.info --output-directory "$REPORT_DIR" --demangle-cpp

# Выводим статистику
echo -e "${YELLOW}=== Статистика покрытия ===${NC}"
lcov --summary coverage_filtered.info

# Открываем отчет в браузере (опционально)
if command -v xdg-open &> /dev/null; then
    read -p "Открыть отчет в браузере? (y/N): " -n 1 -r
    echo
    if [[ $REPLY =~ ^[Yy]$ ]]; then
        xdg-open "$REPORT_DIR/index.html"
    fi
elif command -v open &> /dev/null; then
    read -p "Открыть отчет в браузере? (y/N): " -n 1 -r
    echo
    if [[ $REPLY =~ ^[Yy]$ ]]; then
        open "$REPORT_DIR/index.html"
    fi
fi

echo -e "${GREEN}Отчет о покрытии создан в $REPORT_DIR${NC}"
echo -e "Откройте файл: $REPORT_DIR/index.html в браузере"

# Возвращаемся в исходную директорию
cd ..