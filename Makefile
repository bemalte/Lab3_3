# Makefile для проекта структур данных

# Переменные
CC = g++
CXX = g++
CFLAGS = -Wall -Wextra -std=c++17
DEBUG_FLAGS = -g -O0
RELEASE_FLAGS = -O3 -march=native
COVERAGE_FLAGS = --coverage

# Директории
BUILD_DIR = build
COVERAGE_DIR = build_coverage
BENCHMARK_DIR = benchmarks
TEST_DIR = tests

# Цели по умолчанию
.PHONY: all debug release coverage clean test benchmark format analyze

all: debug

# Отладочная сборка
debug: CFLAGS += $(DEBUG_FLAGS)
debug: $(BUILD_DIR)
	cd $(BUILD_DIR) && cmake -DCMAKE_BUILD_TYPE=Debug .. && make -j$(nproc)

# Релизная сборка
release: CFLAGS += $(RELEASE_FLAGS)
release: $(BUILD_DIR)
	cd $(BUILD_DIR) && cmake -DCMAKE_BUILD_TYPE=Release .. && make -j$(nproc)

# Сборка с покрытием
coverage: CFLAGS += $(DEBUG_FLAGS) $(COVERAGE_FLAGS)
coverage: $(COVERAGE_DIR)
	cd $(COVERAGE_DIR) && cmake -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="--coverage" .. && make -j$(nproc)
	cd $(COVERAGE_DIR) && ./tests/runAllTests
	cd $(COVERAGE_DIR) && lcov --capture --directory . --output-file coverage.info
	cd $(COVERAGE_DIR) && lcov --remove coverage.info '/usr/*' '*/tests/*' '*/build/*' --output-file coverage_filtered.info
	cd $(COVERAGE_DIR) && genhtml coverage_filtered.info --output-directory ../coverage_report

# Запуск тестов
test: debug
	cd $(BUILD_DIR) && ./tests/runAllTests

# Бенчмарки
benchmark:
	@if [ ! -d "$(BENCHMARK_DIR)/build" ]; then \
		mkdir -p $(BENCHMARK_DIR)/build && \
		cd $(BENCHMARK_DIR)/build && \
		cmake -DCMAKE_BUILD_TYPE=Release .. && \
		make -j$(nproc); \
	fi
	cd $(BENCHMARK_DIR)/build && ./run_benchmarks

# Форматирование кода
format:
	find . -name "*.h" -o -name "*.cpp" | xargs clang-format -i

# Статический анализ
analyze:
	clang-tidy *.h --checks='*' --warnings-as-errors='*'
	cppcheck --enable=all --inconclusive --suppress=missingInclude .

# Очистка
clean:
	rm -rf $(BUILD_DIR) $(COVERAGE_DIR) $(BENCHMARK_DIR)/build
	rm -rf coverage_report
	find . -name "*.o" -delete
	find . -name "*.gcno" -delete
	find . -name "*.gcda" -delete
	find . -name "*.info" -delete

# Создание директорий
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(COVERAGE_DIR):
	mkdir -p $(COVERAGE_DIR)

# Справка
help:
	@echo "Доступные команды:"
	@echo "  make all        - сборка проекта (отладочная)"
	@echo "  make debug      - отладочная сборка"
	@echo "  make release    - релизная сборка"
	@echo "  make coverage   - сборка с покрытием и генерация отчета"
	@echo "  make test       - запуск тестов"
	@echo "  make benchmark  - запуск бенчмарков"
	@echo "  make format     - форматирование кода"
	@echo "  make analyze    - статический анализ кода"
	@echo "  make clean      - очистка проекта"
	@echo "  make help       - показать эту справку"