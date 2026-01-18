// dlist_test.cpp
#include <gtest/gtest.h>

#include <cstdio>
#include <fstream>
#include <vector>

#include "../DoublyLinkedList.h"

using namespace std;

// Тестирование конструкторов
TEST(DoublyLinkedListTest, DefaultConstructor)
{
    DoublyLinkedList list;
    EXPECT_EQ(list.getSize(), 0);
    EXPECT_TRUE(list.isEmpty());
}

TEST(DoublyLinkedListTest, CopyConstructor)
{
    DoublyLinkedList list1;
    list1.pushBack("A");
    list1.pushBack("B");
    list1.pushBack("C");

    DoublyLinkedList list2(list1);
    EXPECT_EQ(list2.getSize(), 3);
    EXPECT_EQ(list2.findByIndex(0), "A");
    EXPECT_EQ(list2.findByIndex(1), "B");
    EXPECT_EQ(list2.findByIndex(2), "C");

    // Изменение оригинала не должно влиять на копию
    list1.popFront();
    EXPECT_EQ(list1.getSize(), 2);
    EXPECT_EQ(list2.getSize(), 3);
}

TEST(DoublyLinkedListTest, AssignmentOperator)
{
    DoublyLinkedList list1;
    list1.pushBack("X");
    list1.pushBack("Y");
    list1.pushBack("Z");

    DoublyLinkedList list2;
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
TEST(DoublyLinkedListTest, PushFront)
{
    DoublyLinkedList list;
    list.pushFront("C");
    list.pushFront("B");
    list.pushFront("A");

    EXPECT_EQ(list.getSize(), 3);
    EXPECT_EQ(list.getFront(), "A");
    EXPECT_EQ(list.findByIndex(1), "B");
    EXPECT_EQ(list.findByIndex(2), "C");
    EXPECT_EQ(list.getBack(), "C");
}

TEST(DoublyLinkedListTest, PushBack)
{
    DoublyLinkedList list;
    list.pushBack("A");
    list.pushBack("B");
    list.pushBack("C");

    EXPECT_EQ(list.getSize(), 3);
    EXPECT_EQ(list.getFront(), "A");
    EXPECT_EQ(list.findByIndex(1), "B");
    EXPECT_EQ(list.getBack(), "C");
}

TEST(DoublyLinkedListTest, PushBefore)
{
    DoublyLinkedList list;
    list.pushBack("B");
    list.pushBack("C");

    // Вставка перед первым элементом
    list.pushBefore(0, "A");
    EXPECT_EQ(list.getSize(), 3);
    EXPECT_EQ(list.findByIndex(0), "A");
    EXPECT_EQ(list.findByIndex(1), "B");
    EXPECT_EQ(list.findByIndex(2), "C");

    // Вставка в середину
    list.pushBefore(2, "X");
    EXPECT_EQ(list.getSize(), 4);
    EXPECT_EQ(list.findByIndex(0), "A");
    EXPECT_EQ(list.findByIndex(1), "B");
    EXPECT_EQ(list.findByIndex(2), "X");
    EXPECT_EQ(list.findByIndex(3), "C");

    // Проверка граничных случаев
    EXPECT_THROW(list.pushBefore(10, "Y"), out_of_range);
}

TEST(DoublyLinkedListTest, PushAfter)
{
    DoublyLinkedList list;
    list.pushBack("A");
    list.pushBack("C");

    list.pushAfter(0, "B");
    EXPECT_EQ(list.getSize(), 3);
    EXPECT_EQ(list.findByIndex(0), "A");
    EXPECT_EQ(list.findByIndex(1), "B");
    EXPECT_EQ(list.findByIndex(2), "C");

    // Вставка после последнего элемента
    list.pushAfter(2, "D");
    EXPECT_EQ(list.getSize(), 4);
    EXPECT_EQ(list.findByIndex(3), "D");

    // Специальный случай: вставка перед первым (index = -1)
    list.pushAfter(-1, "Z");
    EXPECT_EQ(list.getSize(), 5);
    EXPECT_EQ(list.getFront(), "Z");
}

// Тестирование удаления элементов
TEST(DoublyLinkedListTest, PopFront)
{
    DoublyLinkedList list;
    list.pushBack("A");
    list.pushBack("B");
    list.pushBack("C");

    list.popFront();
    EXPECT_EQ(list.getSize(), 2);
    EXPECT_EQ(list.getFront(), "B");
    EXPECT_EQ(list.getBack(), "C");

    list.popFront();
    EXPECT_EQ(list.getSize(), 1);
    EXPECT_EQ(list.getFront(), "C");
    EXPECT_EQ(list.getBack(), "C");

    list.popFront();
    EXPECT_EQ(list.getSize(), 0);
    EXPECT_TRUE(list.isEmpty());

    EXPECT_THROW(list.popFront(), out_of_range);
}

TEST(DoublyLinkedListTest, PopBack)
{
    DoublyLinkedList list;
    list.pushBack("A");
    list.pushBack("B");
    list.pushBack("C");

    list.popBack();
    EXPECT_EQ(list.getSize(), 2);
    EXPECT_EQ(list.getFront(), "A");
    EXPECT_EQ(list.getBack(), "B");

    list.popBack();
    EXPECT_EQ(list.getSize(), 1);
    EXPECT_EQ(list.getFront(), "A");
    EXPECT_EQ(list.getBack(), "A");

    list.popBack();
    EXPECT_EQ(list.getSize(), 0);
    EXPECT_TRUE(list.isEmpty());

    EXPECT_THROW(list.popBack(), out_of_range);
}

TEST(DoublyLinkedListTest, PopAtIndex)
{
    DoublyLinkedList list;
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
    EXPECT_EQ(list.getFront(), "C");

    // Удаление в конце
    list.popAtIndex(1);
    EXPECT_EQ(list.getSize(), 1);
    EXPECT_EQ(list.getBack(), "C");

    EXPECT_THROW(list.popAtIndex(5), out_of_range);
    EXPECT_THROW(list.popAtIndex(-1), out_of_range);
}

TEST(DoublyLinkedListTest, PopBefore)
{
    DoublyLinkedList list;
    list.pushBack("A");
    list.pushBack("B");
    list.pushBack("C");
    list.pushBack("D");

    // Удаление перед индексом 2 (элемент B)
    list.popBefore(2);
    EXPECT_EQ(list.getSize(), 3);
    EXPECT_EQ(list.findByIndex(0), "A");
    EXPECT_EQ(list.findByIndex(1), "C");
    EXPECT_EQ(list.findByIndex(2), "D");

    // Удаление перед первым элементом
    EXPECT_THROW(list.popBefore(0), out_of_range);

    // Удаление несуществующего элемента
    EXPECT_THROW(list.popBefore(10), out_of_range);
}

TEST(DoublyLinkedListTest, PopAfter)
{
    DoublyLinkedList list;
    list.pushBack("A");
    list.pushBack("B");
    list.pushBack("C");
    list.pushBack("D");

    // Удаление после индекса 1 (элемент C)
    list.popAfter(1);
    EXPECT_EQ(list.getSize(), 3);
    EXPECT_EQ(list.findByIndex(0), "A");
    EXPECT_EQ(list.findByIndex(1), "B");
    EXPECT_EQ(list.findByIndex(2), "D");

    // Удаление после последнего элемента
    EXPECT_THROW(list.popAfter(2), out_of_range);

    // Удаление несуществующего элемента
    EXPECT_THROW(list.popAfter(10), out_of_range);
}

TEST(DoublyLinkedListTest, RemoveByValue)
{
    DoublyLinkedList list;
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
TEST(DoublyLinkedListTest, FindValue)
{
    DoublyLinkedList list;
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

TEST(DoublyLinkedListTest, FindByIndex)
{
    DoublyLinkedList list;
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
TEST(DoublyLinkedListTest, Clear)
{
    DoublyLinkedList list;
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

TEST(DoublyLinkedListTest, GetFrontBack)
{
    DoublyLinkedList list;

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

// Тестирование двойного направления
TEST(DoublyLinkedListTest, BidirectionalTraversal)
{
    DoublyLinkedList list;
    list.pushBack("A");
    list.pushBack("B");
    list.pushBack("C");

    // Проверка прямого обхода
    testing::internal::CaptureStdout();
    list.printForward();
    string forward = testing::internal::GetCapturedStdout();
    EXPECT_TRUE(forward.find("A <-> B <-> C") != string::npos);

    // Проверка обратного обхода
    testing::internal::CaptureStdout();
    list.printBackward();
    string backward = testing::internal::GetCapturedStdout();
    EXPECT_TRUE(backward.find("C <-> B <-> A") != string::npos);
}

// Тестирование сериализации
TEST(DoublyLinkedListTest, TextFileSerialization)
{
    DoublyLinkedList list;
    list.pushBack("Hello");
    list.pushBack("World");
    list.pushBack("Test");

    const string filename = "test_dlist.txt";
    list.saveToTextFile(filename);

    DoublyLinkedList loadedList;
    loadedList.loadFromTextFile(filename);

    EXPECT_EQ(loadedList.getSize(), list.getSize());
    for (int i = 0; i < list.getSize(); i++)
    {
        EXPECT_EQ(loadedList.findByIndex(i), list.findByIndex(i));
    }

    remove(filename.c_str());
}

TEST(DoublyLinkedListTest, BinaryFileSerialization)
{
    DoublyLinkedList list;
    list.pushBack("Binary");
    list.pushBack("Test");
    list.pushBack("Data");

    const string filename = "test_dlist.bin";
    list.saveToBinaryFile(filename);

    DoublyLinkedList loadedList;
    loadedList.loadFromBinaryFile(filename);

    EXPECT_EQ(loadedList.getSize(), list.getSize());
    for (int i = 0; i < list.getSize(); i++)
    {
        EXPECT_EQ(loadedList.findByIndex(i), list.findByIndex(i));
    }

    remove(filename.c_str());
}

TEST(DoublyLinkedListTest, SerializeEmptyList)
{
    DoublyLinkedList list;
    const string filename_txt = "test_empty_dlist.txt";
    const string filename_bin = "test_empty_dlist.bin";

    list.saveToTextFile(filename_txt);
    DoublyLinkedList loaded1;
    loaded1.loadFromTextFile(filename_txt);
    EXPECT_EQ(loaded1.getSize(), 0);

    list.saveToBinaryFile(filename_bin);
    DoublyLinkedList loaded2;
    loaded2.loadFromBinaryFile(filename_bin);
    EXPECT_EQ(loaded2.getSize(), 0);

    remove(filename_txt.c_str());
    remove(filename_bin.c_str());
}

TEST(DoublyLinkedListTest, SerializeSpecialCharacters)
{
    DoublyLinkedList list;
    list.pushBack("Line\nwith\nnewlines");
    list.pushBack("Tab\tcharacter");
    list.pushBack("Special\r\nchars");

    const string filename = "test_special_dlist.bin";
    list.saveToBinaryFile(filename);

    DoublyLinkedList loadedList;
    loadedList.loadFromBinaryFile(filename);

    EXPECT_EQ(loadedList.getSize(), 3);
    EXPECT_EQ(loadedList.findByIndex(0), "Line\nwith\nnewlines");
    EXPECT_EQ(loadedList.findByIndex(1), "Tab\tcharacter");
    EXPECT_EQ(loadedList.findByIndex(2), "Special\r\nchars");

    remove(filename.c_str());
}

// Стресс-тесты
TEST(DoublyLinkedListTest, LargeListOperations)
{
    DoublyLinkedList list;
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

TEST(DoublyLinkedListTest, MixedOperations)
{
    DoublyLinkedList list;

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

TEST(DoublyLinkedListTest, MemoryManagement)
{
    DoublyLinkedList* dynamicList = new DoublyLinkedList();

    for (int i = 0; i < 100; i++)
    {
        dynamicList->pushBack("Dynamic_" + to_string(i));
    }

    // Копирование
    DoublyLinkedList copy1 = *dynamicList;
    DoublyLinkedList copy2(*dynamicList);

    // Присваивание
    DoublyLinkedList copy3;
    copy3 = *dynamicList;

    delete dynamicList;

    // Проверяем, что копии работают
    EXPECT_EQ(copy1.getSize(), 100);
    EXPECT_EQ(copy2.getSize(), 100);
    EXPECT_EQ(copy3.getSize(), 100);
    EXPECT_EQ(copy1.findByIndex(0), "Dynamic_0");
    EXPECT_EQ(copy1.findByIndex(99), "Dynamic_99");
}

TEST(DoublyLinkedListTest, EdgeCases)
{
    DoublyLinkedList list;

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

TEST(DoublyLinkedListTest, DoubleEndedOperations)
{
    DoublyLinkedList list;

    // Чередование добавлений в начало и конец
    list.pushFront("C");
    list.pushBack("D");
    list.pushFront("B");
    list.pushBack("E");
    list.pushFront("A");

    EXPECT_EQ(list.getSize(), 5);
    EXPECT_EQ(list.getFront(), "A");
    EXPECT_EQ(list.getBack(), "E");

    // Чередование удалений из начала и конца
    list.popFront();  // A
    list.popBack();   // E
    list.popFront();  // B

    EXPECT_EQ(list.getSize(), 2);
    EXPECT_EQ(list.getFront(), "C");
    EXPECT_EQ(list.getBack(), "D");
}

// Тестирование исключений для пустого списка
TEST(DoublyLinkedListTest, EmptyListExceptions)
{
    DoublyLinkedList list;

    EXPECT_THROW(list.popFront(), out_of_range);
    EXPECT_THROW(list.popBack(), out_of_range);
    EXPECT_THROW(list.popAtIndex(0), out_of_range);
    EXPECT_THROW(list.popAfter(0), out_of_range);
    EXPECT_THROW(list.popBefore(0), out_of_range);
    EXPECT_THROW(list.findByIndex(0), out_of_range);
    EXPECT_THROW(list.getFront(), out_of_range);
    EXPECT_THROW(list.getBack(), out_of_range);
}

// Тестирование подробного вывода
TEST(DoublyLinkedListTest, PrintDetails)
{
    DoublyLinkedList list;
    list.pushBack("Test");
    list.pushBack("Data");

    testing::internal::CaptureStdout();
    list.printDetails();
    string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(output.find("Данные: \"Test\"") != string::npos);
    EXPECT_TRUE(output.find("Данные: \"Data\"") != string::npos);
    EXPECT_TRUE(output.find("Предыдущий:") != string::npos);
    EXPECT_TRUE(output.find("Следующий:") != string::npos);
}

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}