// stack_test.cpp
#include "../Stack.h"

#include <gtest/gtest.h>

#include <cstdio>
#include <fstream>
#include <sstream>

using namespace std;

TEST(StackTest, DefaultConstructor)
{
    Stack s;
    EXPECT_EQ(s.getSize(), 0);
    EXPECT_TRUE(s.isEmpty());
}

TEST(StackTest, CopyConstructor)
{
    Stack s1;
    s1.push("A");
    s1.push("B");
    s1.push("C");

    Stack s2(s1);
    EXPECT_EQ(s2.getSize(), 3);
    EXPECT_FALSE(s2.isEmpty());

    // Проверка порядка элементов (LIFO)
    EXPECT_EQ(s2.pop(), "C");
    EXPECT_EQ(s2.pop(), "B");
    EXPECT_EQ(s2.pop(), "A");

    // Исходный стек не должен измениться
    EXPECT_EQ(s1.getSize(), 3);
}

TEST(StackTest, AssignmentOperator)
{
    Stack s1;
    s1.push("X");
    s1.push("Y");
    s1.push("Z");

    Stack s2;
    s2.push("Old");
    s2 = s1;

    EXPECT_EQ(s2.getSize(), 3);
    EXPECT_EQ(s2.pop(), "Z");
    EXPECT_EQ(s2.pop(), "Y");
    EXPECT_EQ(s2.pop(), "X");

    // Самоприсваивание
    s2 = s2;
    EXPECT_EQ(s2.getSize(), 0);  // После вызова pop стек пуст
}

TEST(StackTest, Push)
{
    Stack s;
    s.push("First");
    EXPECT_EQ(s.getSize(), 1);
    EXPECT_EQ(s.peek(), "First");

    s.push("Second");
    EXPECT_EQ(s.getSize(), 2);
    EXPECT_EQ(s.peek(), "Second");  // peek возвращает верхний элемент
}

TEST(StackTest, Pop)
{
    Stack s;
    s.push("A");
    s.push("B");
    s.push("C");

    EXPECT_EQ(s.pop(), "C");
    EXPECT_EQ(s.getSize(), 2);

    EXPECT_EQ(s.pop(), "B");
    EXPECT_EQ(s.getSize(), 1);

    EXPECT_EQ(s.pop(), "A");
    EXPECT_EQ(s.getSize(), 0);
    EXPECT_TRUE(s.isEmpty());
}

TEST(StackTest, PopEmptyStack)
{
    Stack s;
    EXPECT_THROW(s.pop(), out_of_range);
}

TEST(StackTest, Peek)
{
    Stack s;
    s.push("Test");
    EXPECT_EQ(s.peek(), "Test");
    EXPECT_EQ(s.getSize(), 1);  // peek не удаляет элемент

    s.push("Another");
    EXPECT_EQ(s.peek(), "Another");  // Верхний элемент изменяется
}

TEST(StackTest, PeekEmptyStack)
{
    Stack s;
    EXPECT_THROW(s.peek(), out_of_range);
}

TEST(StackTest, IsEmpty)
{
    Stack s;
    EXPECT_TRUE(s.isEmpty());

    s.push("Item");
    EXPECT_FALSE(s.isEmpty());

    s.pop();
    EXPECT_TRUE(s.isEmpty());
}

TEST(StackTest, Clear)
{
    Stack s;
    s.push("A");
    s.push("B");
    s.push("C");

    EXPECT_EQ(s.getSize(), 3);
    s.clear();
    EXPECT_EQ(s.getSize(), 0);
    EXPECT_TRUE(s.isEmpty());

    // Проверка повторного использования
    s.push("New");
    EXPECT_EQ(s.getSize(), 1);
    EXPECT_EQ(s.peek(), "New");
}

TEST(StackTest, Print)
{
    Stack s;
    s.push("First");
    s.push("Second");
    s.push("Third");

    testing::internal::CaptureStdout();
    s.print();
    string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(output.find("Вершина ->") != string::npos);
    EXPECT_TRUE(output.find("Third | Second | First") != string::npos);
    EXPECT_TRUE(output.find("<- Основание") != string::npos);
}

TEST(StackTest, PrintEmptyStack)
{
    Stack s;
    testing::internal::CaptureStdout();
    s.print();
    string output = testing::internal::GetCapturedStdout();
    EXPECT_TRUE(output.find("Стек пуст") != string::npos);
}

TEST(StackTest, PrintDetails)
{
    Stack s;
    s.push("Test");
    s.push("Data");

    testing::internal::CaptureStdout();
    s.printDetails();
    string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(output.find("Подробный вывод стека") != string::npos);
    EXPECT_TRUE(output.find("Данные: \"Data\"") != string::npos);  // Верхний элемент
    EXPECT_TRUE(output.find("Данные: \"Test\"") != string::npos);  // Нижний элемент
}

TEST(StackTest, TextFileSerialization)
{
    Stack s;
    s.push("Hello");
    s.push("World");
    s.push("Stack");

    const string filename = "test_stack.txt";
    s.saveToTextFile(filename);

    Stack loadedS;
    loadedS.loadFromTextFile(filename);

    EXPECT_EQ(loadedS.getSize(), s.getSize());

    // Проверяем порядок (LIFO)
    while (!s.isEmpty() && !loadedS.isEmpty())
    {
        EXPECT_EQ(loadedS.pop(), s.pop());
    }

    remove(filename.c_str());
}

TEST(StackTest, BinaryFileSerialization)
{
    Stack s;
    s.push("Binary");
    s.push("Data");
    s.push("Test");

    const string filename = "test_stack.bin";
    s.saveToBinaryFile(filename);

    Stack loadedS;
    loadedS.loadFromBinaryFile(filename);

    EXPECT_EQ(loadedS.getSize(), s.getSize());

    while (!s.isEmpty() && !loadedS.isEmpty())
    {
        EXPECT_EQ(loadedS.pop(), s.pop());
    }

    remove(filename.c_str());
}

TEST(StackTest, SerializeEmptyStack)
{
    Stack s;
    const string filename_txt = "test_empty_stack.txt";
    const string filename_bin = "test_empty_stack.bin";

    s.saveToTextFile(filename_txt);
    Stack loaded1;
    loaded1.loadFromTextFile(filename_txt);
    EXPECT_EQ(loaded1.getSize(), 0);
    EXPECT_TRUE(loaded1.isEmpty());

    s.saveToBinaryFile(filename_bin);
    Stack loaded2;
    loaded2.loadFromBinaryFile(filename_bin);
    EXPECT_EQ(loaded2.getSize(), 0);
    EXPECT_TRUE(loaded2.isEmpty());

    remove(filename_txt.c_str());
    remove(filename_bin.c_str());
}

TEST(StackTest, SerializeFileErrors)
{
    Stack s;
    s.push("Test");

    EXPECT_THROW(s.loadFromTextFile("nonexistent.txt"), runtime_error);
    EXPECT_THROW(s.loadFromBinaryFile("nonexistent.bin"), runtime_error);
}

TEST(StackTest, StreamOperator)
{
    Stack s;
    s.push("A");
    s.push("B");
    s.push("C");

    ostringstream oss;
    oss << s;
    string output = oss.str();

    EXPECT_TRUE(output.find("Top ->") != string::npos);
    EXPECT_TRUE(output.find("C | B | A") != string::npos);
    EXPECT_TRUE(output.find("<- Bottom") != string::npos);

    // Проверка пустого стека
    Stack emptyS;
    oss.str("");
    oss << emptyS;
    EXPECT_TRUE(oss.str().find("Stack is empty") != string::npos);
}

TEST(StackTest, ComparisonOperators)
{
    Stack s1;
    s1.push("A");
    s1.push("B");
    s1.push("C");

    Stack s2;
    s2.push("A");
    s2.push("B");
    s2.push("C");

    Stack s3;
    s3.push("X");
    s3.push("Y");
    s3.push("Z");

    // Проверка равенства
    EXPECT_TRUE(s1 == s2);
    EXPECT_FALSE(s1 == s3);

    // Проверка неравенства
    EXPECT_FALSE(s1 != s2);
    EXPECT_TRUE(s1 != s3);

    // Разные размеры
    s2.pop();
    EXPECT_FALSE(s1 == s2);
    EXPECT_TRUE(s1 != s2);
}

TEST(StackTest, SwapMethod)
{
    Stack s1;
    s1.push("A");
    s1.push("B");

    Stack s2;
    s2.push("X");
    s2.push("Y");
    s2.push("Z");

    int size1 = s1.getSize();
    int size2 = s2.getSize();

    s1.swap(s2);

    EXPECT_EQ(s1.getSize(), size2);
    EXPECT_EQ(s2.getSize(), size1);

    EXPECT_EQ(s1.pop(), "Z");
    EXPECT_EQ(s1.pop(), "Y");
    EXPECT_EQ(s1.pop(), "X");

    EXPECT_EQ(s2.pop(), "B");
    EXPECT_EQ(s2.pop(), "A");
}

TEST(StackTest, LargeStackOperations)
{
    Stack s;
    const int count = 1000;

    for (int i = 0; i < count; i++)
    {
        s.push("Item_" + to_string(i));
    }

    EXPECT_EQ(s.getSize(), count);

    // Проверка порядка LIFO
    for (int i = count - 1; i >= 0; i--)
    {
        EXPECT_EQ(s.pop(), "Item_" + to_string(i));
    }

    EXPECT_TRUE(s.isEmpty());
}

TEST(StackTest, MixedOperations)
{
    Stack s;

    // Чередование операций
    s.push("A");
    s.push("B");
    EXPECT_EQ(s.pop(), "B");

    s.push("C");
    s.push("D");
    EXPECT_EQ(s.pop(), "D");

    s.push("E");
    EXPECT_EQ(s.pop(), "E");
    EXPECT_EQ(s.pop(), "C");
    EXPECT_EQ(s.pop(), "A");

    EXPECT_TRUE(s.isEmpty());
}

TEST(StackTest, MemoryManagement)
{
    Stack* dynamicS = new Stack();

    for (int i = 0; i < 100; i++)
    {
        dynamicS->push("Dynamic_" + to_string(i));
    }

    // Копирование
    Stack copy1 = *dynamicS;
    Stack copy2(*dynamicS);

    // Присваивание
    Stack copy3;
    copy3 = *dynamicS;

    delete dynamicS;

    // Проверяем, что копии работают
    EXPECT_EQ(copy1.getSize(), 100);
    EXPECT_EQ(copy2.getSize(), 100);
    EXPECT_EQ(copy3.getSize(), 100);

    for (int i = 99; i >= 0; i--)
    {
        EXPECT_EQ(copy1.pop(), "Dynamic_" + to_string(i));
    }
}

TEST(StackTest, EdgeCases)
{
    Stack s;

    // Один элемент
    s.push("Single");
    EXPECT_EQ(s.getSize(), 1);
    EXPECT_EQ(s.peek(), "Single");
    EXPECT_EQ(s.pop(), "Single");
    EXPECT_TRUE(s.isEmpty());

    // Повторное использование
    s.push("Reused");
    EXPECT_EQ(s.getSize(), 1);
    EXPECT_EQ(s.peek(), "Reused");
}

TEST(StackTest, LIFOProperty)
{
    Stack s;

    // Проверка свойства LIFO
    vector<string> items = {"First", "Second", "Third", "Fourth", "Fifth"};

    for (const auto& item : items)
    {
        s.push(item);
    }

    for (int i = items.size() - 1; i >= 0; i--)
    {
        EXPECT_EQ(s.pop(), items[i]);
    }
}

TEST(StackTest, ReverseOrder)
{
    // Проверка, что стек действительно переворачивает порядок
    Stack s;

    string input = "ABCDE";
    for (char c : input)
    {
        s.push(string(1, c));
    }

    string reversed;
    while (!s.isEmpty())
    {
        reversed += s.pop();
    }

    EXPECT_EQ(reversed, "EDCBA");
}

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}