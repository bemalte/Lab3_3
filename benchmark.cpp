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
long long measureTime(Func func) {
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
    vector<string> testData(numOperations);
    
    // Генерация тестовых данных
    for (int i = 0; i < numOperations; i++) {
        testData[i] = "Element_" + to_string(i);
    }
    
    // pushEnd
    long long pushTime = measureTime([&]() {
        for (int i = 0; i < numOperations; i++) {
            arr.pushEnd(testData[i]);
        }
    });
    
    cout << "pushEnd: " << pushTime << " мкс (" 
         << fixed << setprecision(2) << (double)pushTime / numOperations << " мкс/операция)" << endl;
    
    // get (случайный доступ) - ограничиваем 100 операциями
    long long getTime = measureTime([&]() {
        for (int i = 0; i < 100; i++) {
            volatile string result = arr.get(rand() % arr.length());
            (void)result; // Подавляем предупреждение о неиспользуемой переменной
        }
    });
    
    cout << "get (100 случайных доступов): " << getTime << " мкс" << endl;
    
    // pop (из начала) - только для небольших размеров
    if (numOperations <= 1000) {
        long long popTime = measureTime([&]() {
            while (arr.length() > 0) {
                arr.pop(0);
            }
        });
        
        cout << "pop(0): " << popTime << " мкс" << endl;
    }
}

// Бенчмарки для SinglyLinkedList
void benchmarkSinglyLinkedList(int numOperations) {
    cout << "\n=== Бенчмарк SinglyLinkedList (" << numOperations << " операций) ===" << endl;
    
    SinglyLinkedList list;
    vector<string> testData(numOperations);
    
    for (int i = 0; i < numOperations; i++) {
        testData[i] = "Element_" + to_string(i);
    }
    
    // pushBack
    long long pushBackTime = measureTime([&]() {
        for (int i = 0; i < numOperations; i++) {
            list.pushBack(testData[i]);
        }
    });
    
    cout << "pushBack: " << pushBackTime << " мкс (" 
         << fixed << setprecision(2) << (double)pushBackTime / numOperations << " мкс/операция)" << endl;
    
    // pushFront (отдельный список)
    SinglyLinkedList list2;
    long long pushFrontTime = measureTime([&]() {
        for (int i = 0; i < numOperations; i++) {
            list2.pushFront(testData[i]);
        }
    });
    
    cout << "pushFront: " << pushFrontTime << " мкс (" 
         << fixed << setprecision(2) << (double)pushFrontTime / numOperations << " мкс/операция)" << endl;
    
    // findByIndex (доступ к середине) - 100 операций
    if (list.getSize() > 0) {
        long long findByIndexTime = measureTime([&]() {
            for (int i = 0; i < 100; i++) {
                volatile string result = list.findByIndex(list.getSize() / 2);
                (void)result;
            }
        });
        
        cout << "findByIndex (середина, 100 раз): " << findByIndexTime << " мкс" << endl;
    }
}

// Бенчмарки для DoublyLinkedList
void benchmarkDoublyLinkedList(int numOperations) {
    cout << "\n=== Бенчмарк DoublyLinkedList (" << numOperations << " операций) ===" << endl;
    
    DoublyLinkedList list;
    vector<string> testData(numOperations);
    
    for (int i = 0; i < numOperations; i++) {
        testData[i] = "Element_" + to_string(i);
    }
    
    // pushBack
    long long pushBackTime = measureTime([&]() {
        for (int i = 0; i < numOperations; i++) {
            list.pushBack(testData[i]);
        }
    });
    
    cout << "pushBack: " << pushBackTime << " мкс (" 
         << fixed << setprecision(2) << (double)pushBackTime / numOperations << " мкс/операция)" << endl;
    
    // pushFront (отдельный список)
    DoublyLinkedList list2;
    long long pushFrontTime = measureTime([&]() {
        for (int i = 0; i < numOperations; i++) {
            list2.pushFront(testData[i]);
        }
    });
    
    cout << "pushFront: " << pushFrontTime << " мкс (" 
         << fixed << setprecision(2) << (double)pushFrontTime / numOperations << " мкс/операция)" << endl;
    
    // findByIndex (доступ к середине) - 100 операций
    if (list.getSize() > 0) {
        long long findByIndexTime = measureTime([&]() {
            for (int i = 0; i < 100; i++) {
                volatile string result = list.findByIndex(list.getSize() / 2);
                (void)result;
            }
        });
        
        cout << "findByIndex (середина, 100 раз): " << findByIndexTime << " мкс" << endl;
    }
}

// Бенчмарки для Queue
void benchmarkQueue(int numOperations) {
    cout << "\n=== Бенчмарк Queue (" << numOperations << " операций) ===" << endl;
    
    Queue q;
    vector<string> testData(numOperations);
    
    for (int i = 0; i < numOperations; i++) {
        testData[i] = "Element_" + to_string(i);
    }
    
    // enqueue
    long long enqueueTime = measureTime([&]() {
        for (int i = 0; i < numOperations; i++) {
            q.enqueue(testData[i]);
        }
    });
    
    cout << "enqueue: " << enqueueTime << " мкс (" 
         << fixed << setprecision(2) << (double)enqueueTime / numOperations << " мкс/операция)" << endl;
    
    // dequeue (только если очередь не пуста)
    if (numOperations <= 10000) { // Ограничиваем для больших размеров
        long long dequeueTime = measureTime([&]() {
            while (!q.isEmpty()) {
                volatile string result = q.dequeue();
                (void)result;
            }
        });
        
        cout << "dequeue: " << dequeueTime << " мкс (" 
             << fixed << setprecision(2) << (double)dequeueTime / numOperations << " мкс/операция)" << endl;
    }
}

// Бенчмарки для Stack
void benchmarkStack(int numOperations) {
    cout << "\n=== Бенчмарк Stack (" << numOperations << " операций) ===" << endl;
    
    Stack s;
    vector<string> testData(numOperations);
    
    for (int i = 0; i < numOperations; i++) {
        testData[i] = "Element_" + to_string(i);
    }
    
    // push
    long long pushTime = measureTime([&]() {
        for (int i = 0; i < numOperations; i++) {
            s.push(testData[i]);
        }
    });
    
    cout << "push: " << pushTime << " мкс (" 
         << fixed << setprecision(2) << (double)pushTime / numOperations << " мкс/операция)" << endl;
    
    // pop (только если стек не пуст)
    if (numOperations <= 10000) { // Ограничиваем для больших размеров
        long long popTime = measureTime([&]() {
            while (!s.isEmpty()) {
                volatile string result = s.pop();
                (void)result;
            }
        });
        
        cout << "pop: " << popTime << " мкс (" 
             << fixed << setprecision(2) << (double)popTime / numOperations << " мкс/операция)" << endl;
    }
}

// Бенчмарки для BinarySearchTree
void benchmarkBST(int numOperations) {
    cout << "\n=== Бенчмарк BinarySearchTree (" << numOperations << " операций) ===" << endl;
    
    BinarySearchTree bst;
    vector<int> testData(numOperations);
    
    // Генерируем случайные числа для BST
    for (int i = 0; i < numOperations; i++) {
        testData[i] = generateRandomNumber();
    }
    
    // insert
    long long insertTime = measureTime([&]() {
        for (int i = 0; i < numOperations; i++) {
            bst.insert(testData[i]);
        }
    });
    
    cout << "insert: " << insertTime << " мкс (" 
         << fixed << setprecision(2) << (double)insertTime / numOperations << " мкс/операция)" << endl;
    
    // search (успешный поиск) - 100 операций
    if (numOperations > 0) {
        long long searchTime = measureTime([&]() {
            for (int i = 0; i < 100; i++) {
                volatile bool result = bst.search(testData[rand() % numOperations]);
                (void)result;
            }
        });
        
        cout << "search (100 случайных существующих): " << searchTime << " мкс" << endl;
    }
}

// Бенчмарки для HashTable
void benchmarkHashTable(int numOperations) {
    cout << "\n=== Бенчмарк HashTable (" << numOperations << " операций) ===" << endl;
    
    DoubleHashTable ht;
    vector<pair<string, string>> testData(numOperations);
    
    for (int i = 0; i < numOperations; i++) {
        string key = "key_" + to_string(i) + "_" + generateRandomString(5);
        string value = "value_" + to_string(i) + "_" + generateRandomString(10);
        testData[i] = {key, value};
    }
    
    // insert
    long long insertTime = measureTime([&]() {
        for (const auto& kv : testData) {
            ht.insert(kv.first, kv.second);
        }
    });
    
    cout << "insert: " << insertTime << " мкс (" 
         << fixed << setprecision(2) << (double)insertTime / numOperations << " мкс/операция)" << endl;
    
    // search - 100 операций
    if (numOperations > 0) {
        long long searchTime = measureTime([&]() {
            for (int i = 0; i < 100; i++) {
                string dummy;
                volatile bool result = ht.search(testData[rand() % numOperations].first, dummy);
                (void)result;
            }
        });
        
        cout << "search (100 случайных): " << searchTime << " мкс" << endl;
    }
}

int main() {
    // Инициализация генератора случайных чисел
    srand(time(nullptr));
    
    cout << "=== БЕНЧМАРКИ СТРУКТУР ДАННЫХ (1000 операций) ===" << endl;
    cout << "Тестирование производительности различных структур данных" << endl;
    
    const int NUM_OPERATIONS = 1000;
    
    cout << "\n" << string(60, '=') << endl;
    
    benchmarkArray(NUM_OPERATIONS);
    
    cout << "\n" << string(60, '-') << endl;
    
    benchmarkSinglyLinkedList(NUM_OPERATIONS);
    
    cout << "\n" << string(60, '-') << endl;
    
    benchmarkDoublyLinkedList(NUM_OPERATIONS);
    
    cout << "\n" << string(60, '-') << endl;
    
    benchmarkQueue(NUM_OPERATIONS);
    
    cout << "\n" << string(60, '-') << endl;
    
    benchmarkStack(NUM_OPERATIONS);
    
    cout << "\n" << string(60, '-') << endl;
    
    benchmarkBST(NUM_OPERATIONS);
    
    cout << "\n" << string(60, '-') << endl;
    
    benchmarkHashTable(NUM_OPERATIONS);
    
    cout << "\n" << string(60, '=') << endl;
    cout << "Бенчмарки завершены!" << endl;
    
    return 0;
}
