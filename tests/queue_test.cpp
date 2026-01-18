// queue_test.cpp
#include "../Queue.h"

#include <gtest/gtest.h>

#include <cstdio>
#include <fstream>
#include <sstream>

using namespace std;

TEST(QueueTest, DefaultConstructor)
{
    Queue q;
    EXPECT_EQ(q.getSize(), 0);
    EXPECT_TRUE(q.isEmpty());
}

TEST(QueueTest, CopyConstructor)
{
    Queue q1;
    q1.enqueue("A");
    q1.enqueue("B");
    q1.enqueue("C");

    Queue q2(q1);
    EXPECT_EQ(q2.getSize(), 3);
    EXPECT_FALSE(q2.isEmpty());

    // Проверка порядка элементов
    EXPECT_EQ(q2.dequeue(), "A");
    EXPECT_EQ(q2.dequeue(), "B");
    EXPECT_EQ(q2.dequeue(), "C");

    // Исходная очередь не должна измениться
    EXPECT_EQ(q1.getSize(), 3);
}

TEST(QueueTest, AssignmentOperator)
{
    Queue q1;
    q1.enqueue("X");
    q1.enqueue("Y");
    q1.enqueue("Z");

    Queue q2;
    q2.enqueue("Old");
    q2 = q1;

    EXPECT_EQ(q2.getSize(), 3);
    EXPECT_EQ(q2.dequeue(), "X");
    EXPECT_EQ(q2.dequeue(), "Y");
    EXPECT_EQ(q2.dequeue(), "Z");

    // Самоприсваивание
    q2 = q2;
    EXPECT_EQ(q2.getSize(), 0);  // После вызова dequeue очередь пуста
}

TEST(QueueTest, Enqueue)
{
    Queue q;
    q.enqueue("First");
    EXPECT_EQ(q.getSize(), 1);
    EXPECT_EQ(q.peek(), "First");

    q.enqueue("Second");
    EXPECT_EQ(q.getSize(), 2);
    EXPECT_EQ(q.peek(), "First");  // peek возвращает первый элемент
}

TEST(QueueTest, Dequeue)
{
    Queue q;
    q.enqueue("A");
    q.enqueue("B");
    q.enqueue("C");

    EXPECT_EQ(q.dequeue(), "A");
    EXPECT_EQ(q.getSize(), 2);

    EXPECT_EQ(q.dequeue(), "B");
    EXPECT_EQ(q.getSize(), 1);

    EXPECT_EQ(q.dequeue(), "C");
    EXPECT_EQ(q.getSize(), 0);
    EXPECT_TRUE(q.isEmpty());
}

TEST(QueueTest, DequeueEmptyQueue)
{
    Queue q;
    EXPECT_THROW(q.dequeue(), out_of_range);
}

TEST(QueueTest, Peek)
{
    Queue q;
    q.enqueue("Test");
    EXPECT_EQ(q.peek(), "Test");
    EXPECT_EQ(q.getSize(), 1);  // peek не удаляет элемент

    q.enqueue("Another");
    EXPECT_EQ(q.peek(), "Test");  // Первый элемент остается прежним
}

TEST(QueueTest, PeekEmptyQueue)
{
    Queue q;
    EXPECT_THROW(q.peek(), out_of_range);
}

TEST(QueueTest, IsEmpty)
{
    Queue q;
    EXPECT_TRUE(q.isEmpty());

    q.enqueue("Item");
    EXPECT_FALSE(q.isEmpty());

    q.dequeue();
    EXPECT_TRUE(q.isEmpty());
}

TEST(QueueTest, Clear)
{
    Queue q;
    q.enqueue("A");
    q.enqueue("B");
    q.enqueue("C");

    EXPECT_EQ(q.getSize(), 3);
    q.clear();
    EXPECT_EQ(q.getSize(), 0);
    EXPECT_TRUE(q.isEmpty());

    // Проверка повторного использования
    q.enqueue("New");
    EXPECT_EQ(q.getSize(), 1);
    EXPECT_EQ(q.peek(), "New");
}

TEST(QueueTest, Print)
{
    Queue q;
    q.enqueue("First");
    q.enqueue("Second");
    q.enqueue("Third");

    testing::internal::CaptureStdout();
    q.print();
    string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(output.find("Начало ->") != string::npos);
    EXPECT_TRUE(output.find("First -> Second -> Third") != string::npos);
    EXPECT_TRUE(output.find("Конец") != string::npos);
}

TEST(QueueTest, PrintEmptyQueue)
{
    Queue q;
    testing::internal::CaptureStdout();
    q.print();
    string output = testing::internal::GetCapturedStdout();
    EXPECT_TRUE(output.find("Очередь пуста") != string::npos);
}

TEST(QueueTest, PrintDetails)
{
    Queue q;
    q.enqueue("Test");
    q.enqueue("Data");

    testing::internal::CaptureStdout();
    q.printDetails();
    string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(output.find("Подробный вывод очереди") != string::npos);
    EXPECT_TRUE(output.find("Данные: \"Test\"") != string::npos);
    EXPECT_TRUE(output.find("Данные: \"Data\"") != string::npos);
}

TEST(QueueTest, TextFileSerialization)
{
    Queue q;
    q.enqueue("Hello");
    q.enqueue("World");
    q.enqueue("Queue");

    const string filename = "test_queue.txt";
    q.saveToTextFile(filename);

    Queue loadedQ;
    loadedQ.loadFromTextFile(filename);

    EXPECT_EQ(loadedQ.getSize(), q.getSize());
    while (!q.isEmpty() && !loadedQ.isEmpty())
    {
        EXPECT_EQ(loadedQ.dequeue(), q.dequeue());
    }

    remove(filename.c_str());
}

TEST(QueueTest, BinaryFileSerialization)
{
    Queue q;
    q.enqueue("Binary");
    q.enqueue("Data");
    q.enqueue("Test");

    const string filename = "test_queue.bin";
    q.saveToBinaryFile(filename);

    Queue loadedQ;
    loadedQ.loadFromBinaryFile(filename);

    EXPECT_EQ(loadedQ.getSize(), q.getSize());
    while (!q.isEmpty() && !loadedQ.isEmpty())
    {
        EXPECT_EQ(loadedQ.dequeue(), q.dequeue());
    }

    remove(filename.c_str());
}

TEST(QueueTest, SerializeEmptyQueue)
{
    Queue q;
    const string filename_txt = "test_empty_queue.txt";
    const string filename_bin = "test_empty_queue.bin";

    q.saveToTextFile(filename_txt);
    Queue loaded1;
    loaded1.loadFromTextFile(filename_txt);
    EXPECT_EQ(loaded1.getSize(), 0);
    EXPECT_TRUE(loaded1.isEmpty());

    q.saveToBinaryFile(filename_bin);
    Queue loaded2;
    loaded2.loadFromBinaryFile(filename_bin);
    EXPECT_EQ(loaded2.getSize(), 0);
    EXPECT_TRUE(loaded2.isEmpty());

    remove(filename_txt.c_str());
    remove(filename_bin.c_str());
}

TEST(QueueTest, SerializeFileErrors)
{
    Queue q;
    q.enqueue("Test");

    EXPECT_THROW(q.loadFromTextFile("nonexistent.txt"), runtime_error);
    EXPECT_THROW(q.loadFromBinaryFile("nonexistent.bin"), runtime_error);
}

TEST(QueueTest, StreamOperators)
{
    Queue q;
    q.enqueue("A");
    q.enqueue("B");
    q.enqueue("C");

    ostringstream oss;
    oss << q;
    string output = oss.str();

    EXPECT_TRUE(output.find("Front ->") != string::npos);
    EXPECT_TRUE(output.find("A -> B -> C") != string::npos);
    EXPECT_TRUE(output.find("<- Rear") != string::npos);

    // Проверка пустой очереди
    Queue emptyQ;
    oss.str("");
    oss << emptyQ;
    EXPECT_TRUE(oss.str().find("Queue is empty") != string::npos);
}

TEST(QueueTest, LargeQueueOperations)
{
    Queue q;
    const int count = 1000;

    for (int i = 0; i < count; i++)
    {
        q.enqueue("Item_" + to_string(i));
    }

    EXPECT_EQ(q.getSize(), count);

    // Проверка порядка FIFO
    for (int i = 0; i < count; i++)
    {
        EXPECT_EQ(q.dequeue(), "Item_" + to_string(i));
    }

    EXPECT_TRUE(q.isEmpty());
}

TEST(QueueTest, MixedOperations)
{
    Queue q;

    // Чередование операций
    q.enqueue("A");
    q.enqueue("B");
    EXPECT_EQ(q.dequeue(), "A");

    q.enqueue("C");
    q.enqueue("D");
    EXPECT_EQ(q.dequeue(), "B");

    q.enqueue("E");
    EXPECT_EQ(q.dequeue(), "C");
    EXPECT_EQ(q.dequeue(), "D");
    EXPECT_EQ(q.dequeue(), "E");

    EXPECT_TRUE(q.isEmpty());
}

TEST(QueueTest, MemoryManagement)
{
    Queue* dynamicQ = new Queue();

    for (int i = 0; i < 100; i++)
    {
        dynamicQ->enqueue("Dynamic_" + to_string(i));
    }

    // Копирование
    Queue copy1 = *dynamicQ;
    Queue copy2(*dynamicQ);

    // Присваивание
    Queue copy3;
    copy3 = *dynamicQ;

    delete dynamicQ;

    // Проверяем, что копии работают
    EXPECT_EQ(copy1.getSize(), 100);
    EXPECT_EQ(copy2.getSize(), 100);
    EXPECT_EQ(copy3.getSize(), 100);

    for (int i = 0; i < 100; i++)
    {
        EXPECT_EQ(copy1.dequeue(), "Dynamic_" + to_string(i));
    }
}

TEST(QueueTest, EdgeCases)
{
    Queue q;

    // Один элемент
    q.enqueue("Single");
    EXPECT_EQ(q.getSize(), 1);
    EXPECT_EQ(q.peek(), "Single");
    EXPECT_EQ(q.dequeue(), "Single");
    EXPECT_TRUE(q.isEmpty());

    // Повторное использование
    q.enqueue("Reused");
    EXPECT_EQ(q.getSize(), 1);
    EXPECT_EQ(q.peek(), "Reused");
}

TEST(QueueTest, FIFOProperty)
{
    Queue q;

    // Проверка свойства FIFO
    vector<string> items = {"First", "Second", "Third", "Fourth", "Fifth"};

    for (const auto& item : items)
    {
        q.enqueue(item);
    }

    for (const auto& expected : items)
    {
        EXPECT_EQ(q.dequeue(), expected);
    }
}

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}