#include <iostream>
#include <chrono>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <iomanip>

// Включаем заголовочные файлы структур данных
#include "Array.h"
#include "SinglyLinkedList.h"
#include "DoublyLinkedList.h"
#include "Queue.h"
#include "Stack.h"
#include "tree.h"
#include "hash.h"

using namespace std;
using namespace chrono;

// Вспомогательная функция для измерения времени
template<typename Func>
long long measureTime(Func func, const string& operationName) {
    auto start = high_resolution_clock::now();
    func();
    auto end = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(end - start);
    return duration.count();
}

// Генерация случайных строк
string generateRandomString(size_t length = 10) {
    static const char alphanum[] =
        "0123456789"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "abcdefghijklmnopqrstuvwxyz";
    
    string result;
    result.reserve(length);
    
    for (size_t i = 0; i < length; ++i) {
        result += alphanum[rand() % (sizeof(alphanum) - 1)];
    }
    
    return result;
}

// Генерация случайных чисел
int generateRandomNumber(int min = 0, int max = 10000) {
    return min + rand() % (max - min + 1);
}

// Бенчмарки для Array
void benchmarkArray(int numOperations) {
    cout << "\n=== Бенчмарк Array (" << numOperations << " операций) ===" << endl;
    
    Array arr;
    vector<string> testData;
    
    // Генерация тестовых данных
    for (int i = 0; i < numOperations; i++) {
        testData.push_back("Element_" + to_string(i));
    }
    
    // pushEnd
    long long pushTime = measureTime([&]() {
        for (int i = 0; i < numOperations; i++) {
            arr.pushEnd(testData[i]);
        }
    }, "pushEnd");
    
    cout << "pushEnd: " << pushTime << " мкс (" 
         << fixed << setprecision(2) << (double)pushTime / numOperations << " мкс/операция)" << endl;
    
    // get (случайный доступ)
    long long getTime = measureTime([&]() {
        for (int i = 0; i < min(numOperations, 1000); i++) {
            arr.get(rand() % arr.length());
        }
    }, "get");
    
    cout << "get (случайный доступ): " << getTime << " мкс" << endl;
    
    // pop (из начала)
    long long popTime = measureTime([&]() {
        while (arr.length() > 0) {
            arr.pop(0);
        }
    }, "pop(0)");
    
    cout << "pop(0): " << popTime << " мкс" << endl;
}

// Бенчмарки для SinglyLinkedList
void benchmarkSinglyLinkedList(int numOperations) {
    cout << "\n=== Бенчмарк SinglyLinkedList (" << numOperations << " операций) ===" << endl;
    
    SinglyLinkedList list;
    vector<string> testData;
    
    for (int i = 0; i < numOperations; i++) {
        testData.push_back("Element_" + to_string(i));
    }
    
    // pushBack
    long long pushBackTime = measureTime([&]() {
        for (int i = 0; i < numOperations; i++) {
            list.pushBack(testData[i]);
        }
    }, "pushBack");
    
    cout << "pushBack: " << pushBackTime << " мкс (" 
         << fixed << setprecision(2) << (double)pushBackTime / numOperations << " мкс/операция)" << endl;
    
    // pushFront
    SinglyLinkedList list2;
    long long pushFrontTime = measureTime([&]() {
        for (int i = 0; i < numOperations; i++) {
            list2.pushFront(testData[i]);
        }
    }, "pushFront");
    
    cout << "pushFront: " << pushFrontTime << " мкс (" 
         << fixed << setprecision(2) << (double)pushFrontTime / numOperations << " мкс/операция)" << endl;
    
    // findByIndex (доступ к середине)
    long long findByIndexTime = measureTime([&]() {
        for (int i = 0; i < min(numOperations, 1000); i++) {
            list.findByIndex(list.getSize() / 2);
        }
    }, "findByIndex");
    
    cout << "findByIndex (середина): " << findByIndexTime << " мкс" << endl;
}

// Бенчмарки для DoublyLinkedList
void benchmarkDoublyLinkedList(int numOperations) {
    cout << "\n=== Бенчмарк DoublyLinkedList (" << numOperations << " операций) ===" << endl;
    
    DoublyLinkedList list;
    vector<string> testData;
    
    for (int i = 0; i < numOperations; i++) {
        testData.push_back("Element_" + to_string(i));
    }
    
    // pushBack
    long long pushBackTime = measureTime([&]() {
        for (int i = 0; i < numOperations; i++) {
            list.pushBack(testData[i]);
        }
    }, "pushBack");
    
    cout << "pushBack: " << pushBackTime << " мкс (" 
         << fixed << setprecision(2) << (double)pushBackTime / numOperations << " мкс/операция)" << endl;
    
    // pushFront
    DoublyLinkedList list2;
    long long pushFrontTime = measureTime([&]() {
        for (int i = 0; i < numOperations; i++) {
            list2.pushFront(testData[i]);
        }
    }, "pushFront");
    
    cout << "pushFront: " << pushFrontTime << " мкс (" 
         << fixed << setprecision(2) << (double)pushFrontTime / numOperations << " мкс/операция)" << endl;
    
    // findByIndex (доступ к середине)
    long long findByIndexTime = measureTime([&]() {
        for (int i = 0; i < min(numOperations, 1000); i++) {
            list.findByIndex(list.getSize() / 2);
        }
    }, "findByIndex");
    
    cout << "findByIndex (середина): " << findByIndexTime << " мкс" << endl;
}

// Бенчмарки для Queue
void benchmarkQueue(int numOperations) {
    cout << "\n=== Бенчмарк Queue (" << numOperations << " операций) ===" << endl;
    
    Queue q;
    vector<string> testData;
    
    for (int i = 0; i < numOperations; i++) {
        testData.push_back("Element_" + to_string(i));
    }
    
    // enqueue
    long long enqueueTime = measureTime([&]() {
        for (int i = 0; i < numOperations; i++) {
            q.enqueue(testData[i]);
        }
    }, "enqueue");
    
    cout << "enqueue: " << enqueueTime << " мкс (" 
         << fixed << setprecision(2) << (double)enqueueTime / numOperations << " мкс/операция)" << endl;
    
    // dequeue
    long long dequeueTime = measureTime([&]() {
        while (!q.isEmpty()) {
            q.dequeue();
        }
    }, "dequeue");
    
    cout << "dequeue: " << dequeueTime << " мкс (" 
         << fixed << setprecision(2) << (double)dequeueTime / numOperations << " мкс/операция)" << endl;
}

// Бенчмарки для Stack
void benchmarkStack(int numOperations) {
    cout << "\n=== Бенчмарк Stack (" << numOperations << " операций) ===" << endl;
    
    Stack s;
    vector<string> testData;
    
    for (int i = 0; i < numOperations; i++) {
        testData.push_back("Element_" + to_string(i));
    }
    
    // push
    long long pushTime = measureTime([&]() {
        for (int i = 0; i < numOperations; i++) {
            s.push(testData[i]);
        }
    }, "push");
    
    cout << "push: " << pushTime << " мкс (" 
         << fixed << setprecision(2) << (double)pushTime / numOperations << " мкс/операция)" << endl;
    
    // pop
    long long popTime = measureTime([&]() {
        while (!s.isEmpty()) {
            s.pop();
        }
    }, "pop");
    
    cout << "pop: " << popTime << " мкс (" 
         << fixed << setprecision(2) << (double)popTime / numOperations << " мкс/операция)" << endl;
}

// Бенчмарки для BinarySearchTree
void benchmarkBST(int numOperations) {
    cout << "\n=== Бенчмарк BinarySearchTree (" << numOperations << " операций) ===" << endl;
    
    BinarySearchTree bst;
    vector<int> testData;
    
    // Генерируем случайные числа для BST
    for (int i = 0; i < numOperations; i++) {
        testData.push_back(generateRandomNumber());
    }
    
    // insert
    long long insertTime = measureTime([&]() {
        for (int i = 0; i < numOperations; i++) {
            bst.insert(testData[i]);
        }
    }, "insert");
    
    cout << "insert: " << insertTime << " мкс (" 
         << fixed << setprecision(2) << (double)insertTime / numOperations << " мкс/операция)" << endl;
    
    // search (успешный поиск)
    long long searchTime = measureTime([&]() {
        for (int i = 0; i < min(numOperations, 1000); i++) {
            bst.search(testData[rand() % numOperations]);
        }
    }, "search");
    
    cout << "search (случайные существующие): " << searchTime << " мкс" << endl;
}

// Бенчмарки для HashTable
void benchmarkHashTable(int numOperations) {
    cout << "\n=== Бенчмарк HashTable (" << numOperations << " операций) ===" << endl;
    
    DoubleHashTable ht;
    vector<pair<string, string>> testData;
    
    for (int i = 0; i < numOperations; i++) {
        string key = "key_" + to_string(i) + "_" + generateRandomString(5);
        string value = "value_" + to_string(i) + "_" + generateRandomString(10);
        testData.push_back({key, value});
    }
    
    // insert
    long long insertTime = measureTime([&]() {
        for (const auto& kv : testData) {
            ht.insert(kv.first, kv.second);
        }
    }, "insert");
    
    cout << "insert: " << insertTime << " мкс (" 
         << fixed << setprecision(2) << (double)insertTime / numOperations << " мкс/операция)" << endl;
    
    // search
    long long searchTime = measureTime([&]() {
        for (int i = 0; i < min(numOperations, 1000); i++) {
            string dummy;
            ht.search(testData[rand() % numOperations].first, dummy);
        }
    }, "search");
    
    cout << "search: " << searchTime << " мкс" << endl;
}

// Сравнительные бенчмарки
void comparativeBenchmarks() {
    cout << "\n${BLUE}=== СРАВНИТЕЛЬНЫЕ БЕНЧМАРКИ ===${NC}" << endl;
    
    const int SMALL = 1000;
    const int MEDIUM = 10000;
    const int LARGE = 100000;
    
    cout << "\n${YELLOW}Малый набор данных (" << SMALL << " элементов):${NC}" << endl;
    benchmarkArray(SMALL);
    benchmarkSinglyLinkedList(SMALL);
    benchmarkDoublyLinkedList(SMALL);
    benchmarkQueue(SMALL);
    benchmarkStack(SMALL);
    benchmarkBST(SMALL);
    benchmarkHashTable(SMALL);
    
    cout << "\n${YELLOW}Средний набор данных (" << MEDIUM << " элементов):${NC}" << endl;
    benchmarkArray(MEDIUM);
    benchmarkSinglyLinkedList(MEDIUM);
    benchmarkDoublyLinkedList(MEDIUM);
    benchmarkQueue(MEDIUM);
    benchmarkStack(MEDIUM);
    benchmarkBST(MEDIUM);
    benchmarkHashTable(MEDIUM);
    
    cout << "\n${YELLOW}Большой набор данных (" << LARGE << " элементов):${NC}" << endl;
    benchmarkArray(LARGE);
    benchmarkSinglyLinkedList(LARGE);
    benchmarkDoublyLinkedList(LARGE);
    benchmarkQueue(LARGE);
    benchmarkStack(LARGE);
    benchmarkBST(LARGE);
    benchmarkHashTable(LARGE);
}

int main() {
    // Инициализация генератора случайных чисел
    srand(time(nullptr));
    
    cout << "=== БЕНЧМАРКИ СТРУКТУР ДАННЫХ ===" << endl;
    cout << "Тестирование производительности различных структур данных" << endl;
    
    // Выбираем масштаб тестирования
    cout << "\nВыберите масштаб тестирования:" << endl;
    cout << "1. Малый (1000 операций)" << endl;
    cout << "2. Средний (10000 операций)" << endl;
    cout << "3. Большой (100000 операций)" << endl;
    cout << "4. Сравнительный (все масштабы)" << endl;
    cout << "5. Индивидуальные тесты" << endl;
    
    int choice;
    cout << "Ваш выбор: ";
    cin >> choice;
    
    switch(choice) {
        case 1:
            comparativeBenchmarks();
            break;
        case 2:
            comparativeBenchmarks();
            break;
        case 3:
            comparativeBenchmarks();
            break;
        case 4:
            comparativeBenchmarks();
            break;
        case 5:
            // Индивидуальные тесты
            cout << "\nВыберите структуру данных для тестирования:" << endl;
            cout << "1. Array" << endl;
            cout << "2. SinglyLinkedList" << endl;
            cout << "3. DoublyLinkedList" << endl;
            cout << "4. Queue" << endl;
            cout << "5. Stack" << endl;
            cout << "6. BinarySearchTree" << endl;
            cout << "7. HashTable" << endl;
            cout << "8. Все структуры" << endl;
            
            int structChoice;
            cout << "Ваш выбор: ";
            cin >> structChoice;
            
            int numOps;
            cout << "Количество операций: ";
            cin >> numOps;
            
            switch(structChoice) {
                case 1:
                    benchmarkArray(numOps);
                    break;
                case 2:
                    benchmarkSinglyLinkedList(numOps);
                    break;
                case 3:
                    benchmarkDoublyLinkedList(numOps);
                    break;
                case 4:
                    benchmarkQueue(numOps);
                    break;
                case 5:
                    benchmarkStack(numOps);
                    break;
                case 6:
                    benchmarkBST(numOps);
                    break;
                case 7:
                    benchmarkHashTable(numOps);
                    break;
                case 8:
                    benchmarkArray(numOps);
                    benchmarkSinglyLinkedList(numOps);
                    benchmarkDoublyLinkedList(numOps);
                    benchmarkQueue(numOps);
                    benchmarkStack(numOps);
                    benchmarkBST(numOps);
                    benchmarkHashTable(numOps);
                    break;
                default:
                    cout << "Неверный выбор" << endl;
                    return 1;
            }
            break;
        default:
            cout << "Неверный выбор" << endl;
            return 1;
    }
    
    return 0;
}
