#!/bin/bash

# Утилита для управления проектом структур данных

# Цвета для вывода
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
MAGENTA='\033[0;35m'
CYAN='\033[0;36m'
NC='\033[0m' # No Color

# Функция для вывода заголовка
print_header() {
    echo -e "\n${CYAN}========================================${NC}"
    echo -e "${GREEN}  $1${NC}"
    echo -e "${CYAN}========================================${NC}"
}

# Функция для проверки установки команды
check_command() {
    if ! command -v $1 &> /dev/null; then
        echo -e "${RED}Ошибка: $1 не установлен${NC}"
        return 1
    fi
    return 0
}

# Основное меню
main_menu() {
    while true; do
        clear
        echo -e "${MAGENTA}=== Управление проектом структур данных ===${NC}"
        echo
        echo "1. 📊 Запустить все тесты"
        echo "2. 📈 Сгенерировать отчет о покрытии"
        echo "3. ⚡ Запустить бенчмарки производительности"
        echo "4. 🔍 Провести статический анализ кода"
        echo "5. 🧹 Очистить проект"
        echo "6. 🏗️  Собрать проект"
        echo "7. 📋 Показать информацию о проекте"
        echo "8. 🚪 Выход"
        echo
        
        read -p "Выберите действие [1-8]: " choice
        
        case $choice in
            1) run_tests ;;
            2) generate_coverage ;;
            3) run_benchmarks ;;
            4) static_analysis ;;
            5) clean_project ;;
            6) build_project ;;
            7) show_project_info ;;
            8) echo "Выход..."; exit 0 ;;
            *) echo -e "${RED}Неверный выбор${NC}"; sleep 1 ;;
        esac
        
        echo -e "\n${YELLOW}Нажмите Enter для продолжения...${NC}"
        read
    done
}

# Запуск тестов
run_tests() {
    print_header "Запуск тестов"
    
    # Проверяем наличие директории сборки
    if [ ! -d "build" ]; then
        echo -e "${YELLOW}Директория сборки не найдена. Собираю проект...${NC}"
        build_project
    fi
    
    cd build || { echo -e "${RED}Ошибка: не удалось перейти в build${NC}"; return 1; }
    
    echo "Запускаю тесты..."
    
    # Ищем исполняемые файлы тестов
    if [ -f "./tests/runAllTests" ]; then
        ./tests/runAllTests
    elif [ -f "./runAllTests" ]; then
        ./runAllTests
    else
        # Запускаем ctest если доступен
        if command -v ctest &> /dev/null; then
            ctest --output-on-failure
        else
            echo -e "${RED}Исполняемый файл тестов не найден${NC}"
        fi
    fi
    
    cd ..
}

# Генерация отчета о покрытии
generate_coverage() {
    print_header "Генерация отчета о покрытии"
    
    # Проверяем наличие lcov
    if ! check_command lcov; then
        echo "Установите lcov: sudo apt-get install lcov"
        return 1
    fi
    
    # Запускаем скрипт покрытия
    if [ -f "./generate_coverage.sh" ]; then
        chmod +x ./generate_coverage.sh
        ./generate_coverage.sh
    else
        echo -e "${YELLOW}Скрипт generate_coverage.sh не найден, создаю...${NC}"
        # Здесь можно встроить код из generate_coverage.sh
        # Для простоты просто вызовем его
        echo "Пожалуйста, создайте скрипт generate_coverage.sh"
    fi
}

# Запуск бенчмарков
run_benchmarks() {
    print_header "Запуск бенчмарков"
    
    # Проверяем наличие скрипта бенчмарков
    if [ -f "./run_benchmarks.sh" ]; then
        chmod +x ./run_benchmarks.sh
        ./run_benchmarks.sh
    else
        echo -e "${YELLOW}Скрипт run_benchmarks.sh не найден, создаю...${NC}"
        # Здесь можно встроить код из run_benchmarks.sh
        echo "Пожалуйста, создайте скрипт run_benchmarks.sh"
    fi
}

# Статический анализ кода
static_analysis() {
    print_header "Статический анализ кода"
    
    # Проверяем clang-tidy
    if command -v clang-tidy &> /dev/null; then
        echo "Запускаю clang-tidy..."
        
        # Анализируем основные заголовочные файлы
        FILES=("Array.h" "SinglyLinkedList.h" "DoublyLinkedList.h" 
               "Queue.h" "Stack.h" "tree.h" "hash.h")
        
        for file in "${FILES[@]}"; do
            if [ -f "$file" ]; then
                echo -e "\n${BLUE}Анализ $file:${NC}"
                clang-tidy "$file" --checks='*' --warnings-as-errors='*' || true
            fi
        done
    else
        echo -e "${YELLOW}clang-tidy не установлен${NC}"
    fi
    
    # Проверяем cppcheck
    if command -v cppcheck &> /dev/null; then
        echo -e "\n${BLUE}Запускаю cppcheck...${NC}"
        cppcheck --enable=all --inconclusive --suppress=missingInclude . 2> cppcheck_report.txt
        echo "Результаты сохранены в cppcheck_report.txt"
    else
        echo -e "${YELLOW}cppcheck не установлен${NC}"
    fi
}

# Очистка проекта
clean_project() {
    print_header "Очистка проекта"
    
    read -p "Вы уверены, что хотите очистить проект? (y/N): " -n 1 -r
    echo
    if [[ ! $REPLY =~ ^[Yy]$ ]]; then
        return
    fi
    
    echo "Удаляю директории сборки..."
    rm -rf build build_coverage build_full_coverage benchmarks/build
    
    echo "Удаляю отчеты о покрытии..."
    rm -rf coverage_report
    
    echo "Удаляю временные файлы..."
    find . -name "*.o" -delete
    find . -name "*.gcno" -delete
    find . -name "*.gcda" -delete
    find . -name "*.info" -delete
    find . -name "*.tmp" -delete
    
    echo -e "${GREEN}Проект очищен${NC}"
}

# Сборка проекта
build_project() {
    print_header "Сборка проекта"
    
    # Выбираем тип сборки
    echo "Выберите тип сборки:"
    echo "1. Debug (с отладкой)"
    echo "2. Release (оптимизированная)"
    echo "3. Coverage (с покрытием)"
    echo "4. Tests (только тесты)"
    
    read -p "Ваш выбор [1-4]: " build_type
    
    case $build_type in
        1)
            BUILD_DIR="build"
            BUILD_TYPE="Debug"
            ;;
        2)
            BUILD_DIR="build_release"
            BUILD_TYPE="Release"
            ;;
        3)
            BUILD_DIR="build_coverage"
            BUILD_TYPE="Debug"
            EXTRA_FLAGS="-DCMAKE_CXX_FLAGS='--coverage'"
            ;;
        4)
            BUILD_DIR="build_tests"
            BUILD_TYPE="Debug"
            ;;
        *)
            echo -e "${RED}Неверный выбор, использую Debug${NC}"
            BUILD_DIR="build"
            BUILD_TYPE="Debug"
            ;;
    esac
    
    # Создаем директорию сборки
    mkdir -p "$BUILD_DIR"
    cd "$BUILD_DIR" || { echo -e "${RED}Ошибка создания директории${NC}"; return 1; }
    
    # Настраиваем CMake
    echo "Настраиваю CMake с типом $BUILD_TYPE..."
    cmake -DCMAKE_BUILD_TYPE="$BUILD_TYPE" $EXTRA_FLAGS ..
    
    # Собираем проект
    echo "Собираю проект..."
    make -j$(nproc)
    
    if [ $? -eq 0 ]; then
        echo -e "${GREEN}Сборка успешно завершена${NC}"
    else
        echo -e "${RED}Ошибка сборки${NC}"
    fi
    
    cd ..
}

# Показать информацию о проекте
show_project_info() {
    print_header "Информация о проекте"
    
    echo -e "${YELLOW}Структуры данных:${NC}"
    echo "1. Array - динамический массив строк"
    echo "2. SinglyLinkedList - односвязный список"
    echo "3. DoublyLinkedList - двусвязный список"
    echo "4. Queue - очередь (FIFO)"
    echo "5. Stack - стек (LIFO)"
    echo "6. BinarySearchTree - бинарное дерево поиска"
    echo "7. DoubleHashTable - хеш-таблица с двойным хешированием"
    
    echo -e "\n${YELLOW}Тесты:${NC}"
    echo "- array_test.cpp"
    echo "- slist_test.cpp"
    echo "- dlist_test.cpp"
    echo "- queue_test.cpp"
    echo "- stack_test.cpp"
    echo "- tree_test.cpp"
    echo "- hash_test.cpp"
    
    echo -e "\n${YELLOW}Инструменты:${NC}"
    echo "- Google Test для тестирования"
    echo "- LCOV для покрытия кода"
    echo "- clang-format для форматирования"
    echo "- clang-tidy для статического анализа"
    
    echo -e "\n${YELLOW}Директории:${NC}"
    ls -la | grep "^d" | awk '{print $9}'
}

# Основная функция
main() {
    # Проверяем, что мы в корневой директории проекта
    if [ ! -f "Array.h" ] || [ ! -d "tests" ]; then
        echo -e "${RED}Ошибка: скрипт должен запускаться из корневой директории проекта${NC}"
        echo "Текущая директория: $(pwd)"
        exit 1
    fi
    
    # Запускаем главное меню
    main_menu
}

# Запуск скрипта
main