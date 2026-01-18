#include <benchmark/benchmark.h>
#include <random>
#include <string>
#include <vector>

#include "../Array.h"
#include "../SinglyLinkedList.h"
#include "../DoublyLinkedList.h"
#include "../Queue.h"
#include "../Stack.h"
#include "../tree.h"
#include "../hash.h"

using namespace std;

// Генератор случайных чисел
mt19937 rng(42);
uniform_int_distribution<int> dist(0, 1000000);

string random_string(size_t length = 10) {
    auto randchar = []() -> char {
        const char charset[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
        const size_t max_index = (sizeof(charset) - 1);
        return charset[rng() % max_index];
    };
    
    string str(length, 0);
    generate_n(str.begin(), length, randchar);
    return str;
}

// Бенчмарки для Array
static void BM_Array_PushEnd(benchmark::State& state) {
    for (auto _ : state) {
        state.PauseTiming();
        Array arr;
        vector<string> data(state.range(0));
        for (int i = 0; i < state.range(0); i++) {
            data[i] = random_string();
        }
        state.ResumeTiming();
        
        for (int i = 0; i < state.range(0); i++) {
            arr.pushEnd(data[i]);
        }
    }
}

static void BM_Array_GetRandom(benchmark::State& state) {
    Array arr;
    for (int i = 0; i < state.range(0); i++) {
        arr.pushEnd(random_string());
    }
    
    for (auto _ : state) {
        benchmark::DoNotOptimize(arr.get(dist(rng) % state.range(0)));
    }
}

// Бенчмарки для SinglyLinkedList
static void BM_SinglyLinkedList_PushBack(benchmark::State& state) {
    for (auto _ : state) {
        state.PauseTiming();
        SinglyLinkedList list;
        vector<string> data(state.range(0));
        for (int i = 0; i < state.range(0); i++) {
            data[i] = random_string();
        }
        state.ResumeTiming();
        
        for (int i = 0; i < state.range(0); i++) {
            list.pushBack(data[i]);
        }
    }
}

// Бенчмарки для DoublyLinkedList
static void BM_DoublyLinkedList_PushBack(benchmark::State& state) {
    for (auto _ : state) {
        state.PauseTiming();
        DoublyLinkedList list;
        vector<string> data(state.range(0));
        for (int i = 0; i < state.range(0); i++) {
            data[i] = random_string();
        }
        state.ResumeTiming();
        
        for (int i = 0; i < state.range(0); i++) {
            list.pushBack(data[i]);
        }
    }
}

// Бенчмарки для Queue
static void BM_Queue_EnqueueDequeue(benchmark::State& state) {
    for (auto _ : state) {
        state.PauseTiming();
        Queue q;
        vector<string> data(state.range(0));
        for (int i = 0; i < state.range(0); i++) {
            data[i] = random_string();
        }
        state.ResumeTiming();
        
        for (int i = 0; i < state.range(0); i++) {
            q.enqueue(data[i]);
        }
        
        for (int i = 0; i < state.range(0); i++) {
            benchmark::DoNotOptimize(q.dequeue());
        }
    }
}

// Бенчмарки для Stack
static void BM_Stack_PushPop(benchmark::State& state) {
    for (auto _ : state) {
        state.PauseTiming();
        Stack s;
        vector<string> data(state.range(0));
        for (int i = 0; i < state.range(0); i++) {
            data[i] = random_string();
        }
        state.ResumeTiming();
        
        for (int i = 0; i < state.range(0); i++) {
            s.push(data[i]);
        }
        
        for (int i = 0; i < state.range(0); i++) {
            benchmark::DoNotOptimize(s.pop());
        }
    }
}

// Бенчмарки для BinarySearchTree
static void BM_BST_Insert(benchmark::State& state) {
    for (auto _ : state) {
        state.PauseTiming();
        BinarySearchTree bst;
        vector<int> data(state.range(0));
        for (int i = 0; i < state.range(0); i++) {
            data[i] = dist(rng);
        }
        state.ResumeTiming();
        
        for (int i = 0; i < state.range(0); i++) {
            bst.insert(data[i]);
        }
    }
}

// Бенчмарки для HashTable
static void BM_HashTable_Insert(benchmark::State& state) {
    for (auto _ : state) {
        state.PauseTiming();
        DoubleHashTable ht;
        vector<pair<string, string>> data(state.range(0));
        for (int i = 0; i < state.range(0); i++) {
            data[i] = {random_string(), random_string()};
        }
        state.ResumeTiming();
        
        for (int i = 0; i < state.range(0); i++) {
            ht.insert(data[i].first, data[i].second);
        }
    }
}

// Регистрируем бенчмарки
BENCHMARK(BM_Array_PushEnd)->Range(8, 8<<10);
BENCHMARK(BM_Array_GetRandom)->Range(8, 8<<10);
BENCHMARK(BM_SinglyLinkedList_PushBack)->Range(8, 8<<10);
BENCHMARK(BM_DoublyLinkedList_PushBack)->Range(8, 8<<10);
BENCHMARK(BM_Queue_EnqueueDequeue)->Range(8, 8<<10);
BENCHMARK(BM_Stack_PushPop)->Range(8, 8<<10);
BENCHMARK(BM_BST_Insert)->Range(8, 8<<10);
BENCHMARK(BM_HashTable_Insert)->Range(8, 8<<10);

BENCHMARK_MAIN();
