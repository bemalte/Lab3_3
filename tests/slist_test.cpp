// slist_test.cpp
#include <gtest/gtest.h>

#include <cstdio>
#include <fstream>
#include <vector>

#include "../SinglyLinkedList.h"

using namespace std;

// Тестирование конструкторов
TEST(SinglyLinkedListTest, DefaultConstructor)
{
    SinglyLinkedList list;
    EXPECT_EQ(list.getSize(), 0);
    EXPECT_TRUE(list.isEmpty());
}

TEST(SinglyLinkedListTest, CopyConstructor)
{
    SinglyLinkedList list1;
    list1.pushBack("A");
    list1.pushBack("B");
    list1.pushBack("C");

    SinglyLinkedList list2(list1);
    EXPECT_EQ(list2.getSize(), 3);
    EXPECT_EQ(list2.findByIndex(0), "A");
    EXPECT_EQ(list2.findByIndex(1), "B");
    EXPECT_EQ(list2.findByIndex(2), "C");

    // Изменение оригинала не должно влиять на копию
    list1.popFront();
    EXPECT_EQ(list1.getSize(), 2);
    EXPECT_EQ(list2.getSize(), 3);
}

TEST(SinglyLinkedListTest, AssignmentOperator)
{
    SinglyLinkedList list1;
    list1.pushBack("X");
    list1.pushBack("Y");
    list1.pushBack("Z");

    SinglyLinkedList list2;
    list2.pushBack("Old");
    list2 = list1;

    EXPECT_EQ(list2.getSize(), 3);
    EXPECT_EQ(list2.findByIndex(0), "X");
    EXPECT_EQ(list2.findByIndex(1), "Y");
    EXPECT_EQ(list2.findByIndex(2), "Z");

    // Самоприсваивание
    list2 = list2;
    EXPECT_EQ(list2.getSize(), 3);
    EXPECT_EQ(list2.findByIndex(0), "X");
}

// Тестирование добавления элементов
TEST(SinglyLinkedListTest, PushFront)
{
    SinglyLinkedList list;
    list.pushFront("C");
    list.pushFront("B");
    list.pushFront("A");

    EXPECT_EQ(list.getSize(), 3);
    EXPECT_EQ(list.getFront(), "A");
    EXPECT_EQ(list.findByIndex(1), "B");
    EXPECT_EQ(list.findByIndex(2), "C");
}

TEST(SinglyLinkedListTest, PushBack)
{
    SinglyLinkedList list;
    list.pushBack("A");
    list.pushBack("B");
    list.pushBack("C");

    EXPECT_EQ(list.getSize(), 3);
    EXPECT_EQ(list.findByIndex(0), "A");
    EXPECT_EQ(list.findByIndex(1), "B");
    EXPECT_EQ(list.getBack(), "C");
}

TEST(SinglyLinkedListTest, PushAfter)
{
    SinglyLinkedList list;
    list.pushBack("A");
    list.pushBack("C");

    list.pushAfter(0, "B");
    EXPECT_EQ(list.getSize(), 3);
    EXPECT_EQ(list.findByIndex(0), "A");
    EXPECT_EQ(list.findByIndex(1), "B");
    EXPECT_EQ(list.findByIndex(2), "C");

    // Проверка граничных случаев
    EXPECT_THROW(list.pushAfter(10, "X"), out_of_range);
    EXPECT_THROW(list.pushAfter(-1, "X"), out_of_range);
}

TEST(SinglyLinkedListTest, PushBefore)
{
    SinglyLinkedList list;
    list.pushBack("B");
    list.pushBack("C");

    list.pushBefore(0, "A");
    EXPECT_EQ(list.getSize(), 3);
    EXPECT_EQ(list.findByIndex(0), "A");
    EXPECT_EQ(list.findByIndex(1), "B");
    EXPECT_EQ(list.findByIndex(2), "C");

    list.pushBefore(2, "X");
    EXPECT_EQ(list.getSize(), 4);
    EXPECT_EQ(list.findByIndex(2), "X");
    EXPECT_EQ(list.findByIndex(3), "C");
}

// Тестирование удаления элементов
TEST(SinglyLinkedListTest, PopFront)
{
    SinglyLinkedList list;
    list.pushBack("A");
    list.pushBack("B");
    list.pushBack("C");

    list.popFront();
    EXPECT_EQ(list.getSize(), 2);
    EXPECT_EQ(list.findByIndex(0), "B");
    EXPECT_EQ(list.findByIndex(1), "C");

    list.popFront();
    EXPECT_EQ(list.getSize(), 1);
    EXPECT_EQ(list.findByIndex(0), "C");

    list.popFront();
    EXPECT_EQ(list.getSize(), 0);
    EXPECT_TRUE(list.isEmpty());

    EXPECT_THROW(list.popFront(), out_of_range);
}

TEST(SinglyLinkedListTest, PopBack)
{
    SinglyLinkedList list;
    list.pushBack("A");
    list.pushBack("B");
    list.pushBack("C");

    list.popBack();
    EXPECT_EQ(list.getSize(), 2);
    EXPECT_EQ(list.findByIndex(0), "A");
    EXPECT_EQ(list.findByIndex(1), "B");

    list.popBack();
    EXPECT_EQ(list.getSize(), 1);
    EXPECT_EQ(list.findByIndex(0), "A");

    list.popBack();
    EXPECT_EQ(list.getSize(), 0);
    EXPECT_TRUE(list.isEmpty());

    EXPECT_THROW(list.popBack(), out_of_range);
}

TEST(SinglyLinkedListTest, PopAtIndex)
{
    SinglyLinkedList list;
    list.pushBack("A");
    list.pushBack("B");
    list.pushBack("C");
    list.pushBack("D");

    // Удаление в середине
    list.popAtIndex(1);
    EXPECT_EQ(list.getSize(), 3);
    EXPECT_EQ(list.findByIndex(0), "A");
    EXPECT_EQ(list.findByIndex(1), "C");
    EXPECT_EQ(list.findByIndex(2), "D");

    // Удаление в начале
    list.popAtIndex(0);
    EXPECT_EQ(list.getSize(), 2);
    EXPECT_EQ(list.findByIndex(0), "C");

    // Удаление в конце
    list.popAtIndex(1);
    EXPECT_EQ(list.getSize(), 1);
    EXPECT_EQ(list.findByIndex(0), "C");

    EXPECT_THROW(list.popAtIndex(5), out_of_range);
    EXPECT_THROW(list.popAtIndex(-1), out_of_range);
}

TEST(SinglyLinkedListTest, PopAfter)
{
    SinglyLinkedList list;
    list.pushBack("A");
    list.pushBack("B");
    list.pushBack("C");
    list.pushBack("D");

    list.popAfter(0);
    EXPECT_EQ(list.getSize(), 3);
    EXPECT_EQ(list.findByIndex(0), "A");
    EXPECT_EQ(list.findByIndex(1), "C");
    EXPECT_EQ(list.findByIndex(2), "D");

    // Проверка граничных случаев
    EXPECT_THROW(list.popAfter(10), out_of_range);
    EXPECT_THROW(list.popAfter(2), out_of_range);  // Нет элемента после индекса 2
}

TEST(SinglyLinkedListTest, PopBefore)
{
    SinglyLinkedList list;
    list.pushBack("A");
    list.pushBack("B");
    list.pushBack("C");
    list.pushBack("D");

    list.popBefore(2);
    EXPECT_EQ(list.getSize(), 3);
    EXPECT_EQ(list.findByIndex(0), "A");
    EXPECT_EQ(list.findByIndex(1), "C");
    EXPECT_EQ(list.findByIndex(2), "D");

    list.popBefore(1);
    EXPECT_EQ(list.getSize(), 2);
    EXPECT_EQ(list.findByIndex(0), "C");
    EXPECT_EQ(list.findByIndex(1), "D");

    EXPECT_THROW(list.popBefore(0), out_of_range);
    EXPECT_THROW(list.popBefore(10), out_of_range);
}

TEST(SinglyLinkedListTest, RemoveByValue)
{
    SinglyLinkedList list;
    list.pushBack("A");
    list.pushBack("B");
    list.pushBack("A");
    list.pushBack("C");
    list.pushBack("A");

    list.removeByValue("A");
    EXPECT_EQ(list.getSize(), 2);
    EXPECT_EQ(list.findByIndex(0), "B");
    EXPECT_EQ(list.findByIndex(1), "C");

    // Удаление несуществующего значения
    list.removeByValue("X");
    EXPECT_EQ(list.getSize(), 2);

    // Удаление всех элементов
    list.removeByValue("B");
    list.removeByValue("C");
    EXPECT_EQ(list.getSize(), 0);
}

// Тестирование поиска
TEST(SinglyLinkedListTest, FindValue)
{
    SinglyLinkedList list;
    list.pushBack("A");
    list.pushBack("B");
    list.pushBack("A");
    list.pushBack("C");
    list.pushBack("A");

    vector<int> indices = list.findValue("A");
    EXPECT_EQ(indices.size(), 3);
    EXPECT_EQ(indices[0], 0);
    EXPECT_EQ(indices[1], 2);
    EXPECT_EQ(indices[2], 4);

    indices = list.findValue("X");
    EXPECT_TRUE(indices.empty());
}

TEST(SinglyLinkedListTest, FindByIndex)
{
    SinglyLinkedList list;
    list.pushBack("A");
    list.pushBack("B");
    list.pushBack("C");

    EXPECT_EQ(list.findByIndex(0), "A");
    EXPECT_EQ(list.findByIndex(1), "B");
    EXPECT_EQ(list.findByIndex(2), "C");

    EXPECT_THROW(list.findByIndex(5), out_of_range);
    EXPECT_THROW(list.findByIndex(-1), out_of_range);
}

// Тестирование утилитных методов
TEST(SinglyLinkedListTest, Clear)
{
    SinglyLinkedList list;
    for (int i = 0; i < 10; i++)
    {
        list.pushBack("Item_" + to_string(i));
    }

    EXPECT_EQ(list.getSize(), 10);
    list.clear();
    EXPECT_EQ(list.getSize(), 0);
    EXPECT_TRUE(list.isEmpty());

    // Повторное использование после очистки
    list.pushBack("New");
    EXPECT_EQ(list.getSize(), 1);
    EXPECT_EQ(list.getFront(), "New");
}

TEST(SinglyLinkedListTest, GetFrontBack)
{
    SinglyLinkedList list;

    EXPECT_THROW(list.getFront(), out_of_range);
    EXPECT_THROW(list.getBack(), out_of_range);

    list.pushBack("A");
    EXPECT_EQ(list.getFront(), "A");
    EXPECT_EQ(list.getBack(), "A");

    list.pushBack("B");
    list.pushBack("C");
    EXPECT_EQ(list.getFront(), "A");
    EXPECT_EQ(list.getBack(), "C");
}

// Тестирование сериализации
TEST(SinglyLinkedListTest, TextFileSerialization)
{
    SinglyLinkedList list;
    list.pushBack("Hello");
    list.pushBack("World");
    list.pushBack("Test");

    const string filename = "test_slist.txt";
    list.saveToTextFile(filename);

    SinglyLinkedList loadedList;
    loadedList.loadFromTextFile(filename);

    EXPECT_EQ(loadedList.getSize(), list.getSize());
    for (int i = 0; i < list.getSize(); i++)
    {
        EXPECT_EQ(loadedList.findByIndex(i), list.findByIndex(i));
    }

    remove(filename.c_str());
}

TEST(SinglyLinkedListTest, BinaryFileSerialization)
{
    SinglyLinkedList list;
    list.pushBack("123");  // Числовые строки для бинарной сериализации
    list.pushBack("456");
    list.pushBack("789");

    const string filename = "test_slist.bin";
    list.saveToBinaryFile(filename);

    SinglyLinkedList loadedList;
    loadedList.loadFromBinaryFile(filename);

    EXPECT_EQ(loadedList.getSize(), list.getSize());
    for (int i = 0; i < list.getSize(); i++)
    {
        // Бинарная сериализация преобразует строки в числа и обратно
        EXPECT_EQ(stoi(loadedList.findByIndex(i)), stoi(list.findByIndex(i)));
    }

    remove(filename.c_str());
}

TEST(SinglyLinkedListTest, SerializeEmptyList)
{
    SinglyLinkedList list;
    const string filename_txt = "test_empty_slist.txt";
    const string filename_bin = "test_empty_slist.bin";

    list.saveToTextFile(filename_txt);
    SinglyLinkedList loaded1;
    loaded1.loadFromTextFile(filename_txt);
    EXPECT_EQ(loaded1.getSize(), 0);

    list.saveToBinaryFile(filename_bin);
    SinglyLinkedList loaded2;
    loaded2.loadFromBinaryFile(filename_bin);
    EXPECT_EQ(loaded2.getSize(), 0);

    remove(filename_txt.c_str());
    remove(filename_bin.c_str());
}

TEST(SinglyLinkedListTest, SerializeFileErrors)
{
    SinglyLinkedList list;
    list.pushBack("Test");

    EXPECT_THROW(list.loadFromTextFile("nonexistent.txt"), runtime_error);
    EXPECT_THROW(list.loadFromBinaryFile("nonexistent.bin"), runtime_error);
}

// Тестирование вывода
TEST(SinglyLinkedListTest, PrintMethods)
{
    SinglyLinkedList list;
    list.pushBack("A");
    list.pushBack("B");
    list.pushBack("C");

    // Проверка printForward (захватываем stdout)
    testing::internal::CaptureStdout();
    list.printForward();
    string output = testing::internal::GetCapturedStdout();
    EXPECT_TRUE(output.find("A -> B -> C") != string::npos);

    // Проверка printReverse
    testing::internal::CaptureStdout();
    list.printReverse();
    output = testing::internal::GetCapturedStdout();
    EXPECT_TRUE(output.find("C <- B <- A") != string::npos);

    // Проверка printDetails
    testing::internal::CaptureStdout();
    list.printDetails();
    output = testing::internal::GetCapturedStdout();
    EXPECT_TRUE(output.find("Данные: \"A\"") != string::npos);
    EXPECT_TRUE(output.find("Данные: \"B\"") != string::npos);
    EXPECT_TRUE(output.find("Данные: \"C\"") != string::npos);
}

// Стресс-тесты
TEST(SinglyLinkedListTest, LargeListOperations)
{
    SinglyLinkedList list;
    const int count = 1000;

    for (int i = 0; i < count; i++)
    {
        list.pushBack("Element_" + to_string(i));
    }

    EXPECT_EQ(list.getSize(), count);

    // Проверка всех элементов
    for (int i = 0; i < count; i++)
    {
        EXPECT_EQ(list.findByIndex(i), "Element_" + to_string(i));
    }

    // Множественные удаления
    for (int i = count - 1; i >= 0; i -= 2)
    {
        list.popAtIndex(i);
    }

    EXPECT_EQ(list.getSize(), count / 2);
}

TEST(SinglyLinkedListTest, MixedOperations)
{
    SinglyLinkedList list;

    // Смешанные операции
    list.pushFront("B");
    list.pushFront("A");
    list.pushBack("C");
    list.pushBack("D");

    list.pushAfter(1, "X");
    list.pushBefore(3, "Y");

    EXPECT_EQ(list.getSize(), 6);

    // Проверка порядка
    vector<string> expected = {"A", "B", "X", "Y", "C", "D"};
    for (int i = 0; i < expected.size(); i++)
    {
        EXPECT_EQ(list.findByIndex(i), expected[i]);
    }
}

TEST(SinglyLinkedListTest, MemoryManagement)
{
    SinglyLinkedList* dynamicList = new SinglyLinkedList();

    for (int i = 0; i < 100; i++)
    {
        dynamicList->pushBack("Dynamic_" + to_string(i));
    }

    // Копирование
    SinglyLinkedList copy1 = *dynamicList;
    SinglyLinkedList copy2(*dynamicList);

    // Присваивание
    SinglyLinkedList copy3;
    copy3 = *dynamicList;

    delete dynamicList;

    // Проверяем, что копии работают
    EXPECT_EQ(copy1.getSize(), 100);
    EXPECT_EQ(copy2.getSize(), 100);
    EXPECT_EQ(copy3.getSize(), 100);
    EXPECT_EQ(copy1.findByIndex(0), "Dynamic_0");
    EXPECT_EQ(copy1.findByIndex(99), "Dynamic_99");
}

TEST(SinglyLinkedListTest, EdgeCases)
{
    SinglyLinkedList list;

    // Добавление/удаление одного элемента
    list.pushFront("Single");
    EXPECT_EQ(list.getSize(), 1);
    EXPECT_EQ(list.getFront(), "Single");
    EXPECT_EQ(list.getBack(), "Single");

    list.popFront();
    EXPECT_EQ(list.getSize(), 0);
    EXPECT_TRUE(list.isEmpty());

    // Добавление после очистки
    list.pushBack("Reused");
    EXPECT_EQ(list.getSize(), 1);
    EXPECT_EQ(list.getFront(), "Reused");
}

// Тестирование исключений для пустого списка
TEST(SinglyLinkedListTest, EmptyListExceptions)
{
    SinglyLinkedList list;

    EXPECT_THROW(list.popFront(), out_of_range);
    EXPECT_THROW(list.popBack(), out_of_range);
    EXPECT_THROW(list.popAtIndex(0), out_of_range);
    EXPECT_THROW(list.popAfter(0), out_of_range);
    EXPECT_THROW(list.popBefore(0), out_of_range);
    EXPECT_THROW(list.findByIndex(0), out_of_range);
    EXPECT_THROW(list.getFront(), out_of_range);
    EXPECT_THROW(list.getBack(), out_of_range);
}

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}