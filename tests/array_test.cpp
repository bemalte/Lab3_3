// tests/array_gtest.cpp

#include "../Array.h"

#include <gtest/gtest.h>

#include <cstdio>
#include <fstream>

using namespace std;

TEST(ArrayTest, DefaultConstructor)
{
    Array arr;
    EXPECT_EQ(arr.length(), 0);
    EXPECT_EQ(arr.getCapacity(), 10);
}

TEST(ArrayTest, ParameterizedConstructor)
{
    Array arr(20);
    EXPECT_EQ(arr.length(), 0);
    EXPECT_EQ(arr.getCapacity(), 20);

    EXPECT_THROW(Array arr2(0), invalid_argument);
    EXPECT_THROW(Array arr3(-5), invalid_argument);
}

TEST(ArrayTest, PushEnd)
{
    Array arr;
    arr.pushEnd("Test1");
    EXPECT_EQ(arr.length(), 1);
    EXPECT_EQ(arr.get(0), "Test1");

    arr.pushEnd("Test2");
    EXPECT_EQ(arr.length(), 2);
    EXPECT_EQ(arr.get(1), "Test2");
}

TEST(ArrayTest, PushEndWithResize)
{
    Array arr(5);  // Начальная емкость 5
    for (int i = 0; i < 20; ++i)
    {
        arr.pushEnd("Element_" + to_string(i));
    }
    EXPECT_EQ(arr.length(), 20);
    EXPECT_GE(arr.getCapacity(), 20);
    EXPECT_EQ(arr.get(0), "Element_0");
    EXPECT_EQ(arr.get(19), "Element_19");
}

TEST(ArrayTest, PushAtIndex)
{
    Array arr;
    arr.pushEnd("A");
    arr.pushEnd("C");

    arr.push(1, "B");

    EXPECT_EQ(arr.length(), 3);
    EXPECT_EQ(arr.get(0), "A");
    EXPECT_EQ(arr.get(1), "B");
    EXPECT_EQ(arr.get(2), "C");
}

TEST(ArrayTest, PushAtIndexOutOfRange)
{
    Array arr;
    EXPECT_THROW(arr.push(5, "Test"), out_of_range);
    EXPECT_THROW(arr.push(-1, "Test"), out_of_range);

    arr.pushEnd("A");
    EXPECT_THROW(arr.push(2, "Test"), out_of_range);
}

TEST(ArrayTest, GetMethod)
{
    Array arr;
    arr.pushEnd("First");
    arr.pushEnd("Second");
    arr.pushEnd("Third");

    EXPECT_EQ(arr.get(0), "First");
    EXPECT_EQ(arr.get(1), "Second");
    EXPECT_EQ(arr.get(2), "Third");
}

TEST(ArrayTest, GetMethodOutOfRange)
{
    Array arr;
    EXPECT_THROW(arr.get(0), out_of_range);

    arr.pushEnd("Test");
    EXPECT_THROW(arr.get(1), out_of_range);
    EXPECT_THROW(arr.get(-1), out_of_range);
}

TEST(ArrayTest, ReplaceMethod)
{
    Array arr;
    arr.pushEnd("Old");
    arr.replace(0, "New");
    EXPECT_EQ(arr.get(0), "New");
}

TEST(ArrayTest, ReplaceMethodOutOfRange)
{
    Array arr;
    EXPECT_THROW(arr.replace(0, "Test"), out_of_range);

    arr.pushEnd("A");
    EXPECT_THROW(arr.replace(1, "Test"), out_of_range);
    EXPECT_THROW(arr.replace(-1, "Test"), out_of_range);
}

TEST(ArrayTest, PopMethod)
{
    Array arr;
    arr.pushEnd("A");
    arr.pushEnd("B");
    arr.pushEnd("C");

    arr.pop(1);
    EXPECT_EQ(arr.length(), 2);
    EXPECT_EQ(arr.get(0), "A");
    EXPECT_EQ(arr.get(1), "C");

    arr.pop(0);
    EXPECT_EQ(arr.length(), 1);
    EXPECT_EQ(arr.get(0), "C");
}

TEST(ArrayTest, PopMethodOutOfRange)
{
    Array arr;
    EXPECT_THROW(arr.pop(0), out_of_range);

    arr.pushEnd("A");
    EXPECT_THROW(arr.pop(1), out_of_range);
    EXPECT_THROW(arr.pop(-1), out_of_range);
}

TEST(ArrayTest, ClearMethod)
{
    Array arr;
    for (int i = 0; i < 5; i++)
    {
        arr.pushEnd("Element_" + to_string(i));
    }

    EXPECT_EQ(arr.length(), 5);
    arr.clear();
    EXPECT_EQ(arr.length(), 0);
    EXPECT_TRUE(arr.getCapacity() > 0);  // Емкость сохраняется
}

TEST(ArrayTest, IndexOperator)
{
    Array arr;
    arr.pushEnd("First");
    arr.pushEnd("Second");

    // Не константный доступ
    EXPECT_EQ(arr[0], "First");
    arr[0] = "Modified";
    EXPECT_EQ(arr[0], "Modified");

    // Константный доступ
    const Array& constArr = arr;
    EXPECT_EQ(constArr[1], "Second");
}

TEST(ArrayTest, IndexOperatorOutOfRange)
{
    Array arr;
    EXPECT_THROW(arr[0], out_of_range);

    arr.pushEnd("A");
    EXPECT_THROW(arr[1], out_of_range);
    EXPECT_THROW(arr[-1], out_of_range);
}

TEST(ArrayTest, CopyConstructor)
{
    Array arr1;
    arr1.pushEnd("Original1");
    arr1.pushEnd("Original2");
    arr1.pushEnd("Original3");

    Array arr2(arr1);
    EXPECT_EQ(arr2.length(), 3);
    EXPECT_EQ(arr2.get(0), "Original1");
    EXPECT_EQ(arr2.get(1), "Original2");
    EXPECT_EQ(arr2.get(2), "Original3");

    // Изменение копии не должно влиять на оригинал
    arr2.replace(0, "Changed");
    EXPECT_EQ(arr1.get(0), "Original1");
    EXPECT_EQ(arr2.get(0), "Changed");
}

TEST(ArrayTest, AssignmentOperator)
{
    Array arr1;
    arr1.pushEnd("Source1");
    arr1.pushEnd("Source2");

    Array arr2;
    arr2.pushEnd("Old1");
    arr2 = arr1;

    EXPECT_EQ(arr2.length(), 2);
    EXPECT_EQ(arr2.get(0), "Source1");
    EXPECT_EQ(arr2.get(1), "Source2");

    // Самоприсваивание
    arr2 = arr2;
    EXPECT_EQ(arr2.length(), 2);
    EXPECT_EQ(arr2.get(0), "Source1");
}

TEST(ArrayTest, TextFileSerialization)
{
    Array arr;
    arr.pushEnd("Hello");
    arr.pushEnd("World");
    arr.pushEnd("Test");

    const string filename = "test_array.txt";
    arr.saveToTextFile(filename);

    Array loadedArr;
    loadedArr.loadFromTextFile(filename);

    EXPECT_EQ(loadedArr.length(), arr.length());
    for (int i = 0; i < arr.length(); i++)
    {
        EXPECT_EQ(loadedArr.get(i), arr.get(i));
    }

    remove(filename.c_str());
}

TEST(ArrayTest, BinaryFileSerialization)
{
    Array arr;
    arr.pushEnd("Binary");
    arr.pushEnd("Test");
    arr.pushEnd("Data");

    const string filename = "test_array.bin";
    arr.saveToBinaryFile(filename);

    Array loadedArr;
    loadedArr.loadFromBinaryFile(filename);

    EXPECT_EQ(loadedArr.length(), arr.length());
    for (int i = 0; i < arr.length(); i++)
    {
        EXPECT_EQ(loadedArr.get(i), arr.get(i));
    }

    remove(filename.c_str());
}

TEST(ArrayTest, SerializeEmptyArray)
{
    Array arr;
    const string filename_txt = "test_empty.txt";
    const string filename_bin = "test_empty.bin";

    // Текстовый формат
    arr.saveToTextFile(filename_txt);
    Array loaded1;
    loaded1.loadFromTextFile(filename_txt);
    EXPECT_EQ(loaded1.length(), 0);

    // Бинарный формат
    arr.saveToBinaryFile(filename_bin);
    Array loaded2;
    loaded2.loadFromBinaryFile(filename_bin);
    EXPECT_EQ(loaded2.length(), 0);

    remove(filename_txt.c_str());
    remove(filename_bin.c_str());
}

TEST(ArrayTest, SerializeSpecialCharacters)
{
    Array arr;
    arr.pushEnd("Line\nwith\nnewlines");
    arr.pushEnd("Tab\tcharacter");
    arr.pushEnd("Special\r\nchars");

    const string filename = "test_special.bin";
    arr.saveToBinaryFile(filename);

    Array loadedArr;
    loadedArr.loadFromBinaryFile(filename);

    EXPECT_EQ(loadedArr.length(), 3);
    EXPECT_EQ(loadedArr.get(0), "Line\nwith\nnewlines");
    EXPECT_EQ(loadedArr.get(1), "Tab\tcharacter");
    EXPECT_EQ(loadedArr.get(2), "Special\r\nchars");

    remove(filename.c_str());
}

TEST(ArrayTest, SerializeFileErrors)
{
    Array arr;
    arr.pushEnd("Test");

    // Попытка загрузить несуществующий файл
    EXPECT_THROW(arr.loadFromTextFile("nonexistent.txt"), runtime_error);
    EXPECT_THROW(arr.loadFromBinaryFile("nonexistent.bin"), runtime_error);

    // Попытка сохранить в недоступную директорию
    EXPECT_THROW(arr.saveToTextFile("/root/no_access.txt"), runtime_error);
}

TEST(ArrayTest, LargeArrayOperations)
{
    Array arr;
    const int count = 1000;

    for (int i = 0; i < count; i++)
    {
        arr.pushEnd("Element_" + to_string(i));
    }

    EXPECT_EQ(arr.length(), count);
    EXPECT_GE(arr.getCapacity(), count);

    // Проверка всех элементов
    for (int i = 0; i < count; i++)
    {
        EXPECT_EQ(arr.get(i), "Element_" + to_string(i));
    }

    // Удаление половины элементов
    for (int i = count - 1; i >= count / 2; i--)
    {
        arr.pop(i);
    }

    EXPECT_EQ(arr.length(), count / 2);
}

TEST(ArrayTest, MultipleResize)
{
    Array arr(2);  // Маленькая начальная емкость
    for (int i = 0; i < 100; i++)
    {
        arr.pushEnd("Item_" + to_string(i));
        // Проверяем, что емкость увеличивается
        if (i >= 2)
        {
            EXPECT_GT(arr.getCapacity(), 2);
        }
    }

    EXPECT_EQ(arr.length(), 100);
}

TEST(ArrayTest, PushAtDifferentPositions)
{
    Array arr;

    // Добавление в начало пустого массива
    arr.push(0, "First");
    EXPECT_EQ(arr.length(), 1);
    EXPECT_EQ(arr.get(0), "First");

    // Добавление в начало непустого массива
    arr.push(0, "NewFirst");
    EXPECT_EQ(arr.length(), 2);
    EXPECT_EQ(arr.get(0), "NewFirst");
    EXPECT_EQ(arr.get(1), "First");

    // Добавление в конец
    arr.push(arr.length(), "Last");
    EXPECT_EQ(arr.length(), 3);
    EXPECT_EQ(arr.get(2), "Last");

    // Добавление в середину
    arr.push(1, "Middle");
    EXPECT_EQ(arr.length(), 4);
    EXPECT_EQ(arr.get(1), "Middle");
}

TEST(ArrayTest, DisplayMethod)
{
    Array arr;
    arr.pushEnd("A");
    arr.pushEnd("B");
    arr.pushEnd("C");

    testing::internal::CaptureStdout();
    arr.display();
    string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(output.find("A") != string::npos);
    EXPECT_TRUE(output.find("B") != string::npos);
    EXPECT_TRUE(output.find("C") != string::npos);
    EXPECT_TRUE(output.find("[") != string::npos);
    EXPECT_TRUE(output.find("]") != string::npos);
}

TEST(ArrayTest, DisplayEmptyArray)
{
    Array arr;
    testing::internal::CaptureStdout();
    arr.display();
    string output = testing::internal::GetCapturedStdout();

    EXPECT_EQ(output, "[]\n");
}

TEST(ArrayTest, MemoryManagement)
{
    Array* dynamicArr = new Array();

    for (int i = 0; i < 100; i++)
    {
        dynamicArr->pushEnd("Dynamic_" + to_string(i));
    }

    // Копирование
    Array copy1 = *dynamicArr;
    Array copy2(*dynamicArr);

    // Присваивание
    Array copy3;
    copy3 = *dynamicArr;

    delete dynamicArr;

    // Проверяем, что копии работают
    EXPECT_EQ(copy1.length(), 100);
    EXPECT_EQ(copy2.length(), 100);
    EXPECT_EQ(copy3.length(), 100);
    EXPECT_EQ(copy1.get(0), "Dynamic_0");
    EXPECT_EQ(copy1.get(99), "Dynamic_99");
}

TEST(ArrayTest, EdgeCases)
{
    // Массив с емкостью 1
    Array arr(1);
    arr.pushEnd("First");
    EXPECT_EQ(arr.getCapacity(), 1);

    // Вызовет resize
    arr.pushEnd("Second");
    EXPECT_GE(arr.getCapacity(), 2);

    // Очистка и повторное использование
    arr.clear();
    EXPECT_EQ(arr.length(), 0);
    EXPECT_GE(arr.getCapacity(), 2);  // Емкость сохраняется

    arr.pushEnd("Reused");
    EXPECT_EQ(arr.length(), 1);
    EXPECT_EQ(arr.get(0), "Reused");
}

TEST(ArrayTest, StressTest)
{
    Array arr;
    const int operations = 10000;

    // Многочисленные вставки и удаления
    for (int i = 0; i < operations; i++)
    {
        arr.pushEnd("Op_" + to_string(i));
        if (i % 3 == 0 && arr.length() > 0)
        {
            arr.pop(arr.length() - 1);
        }
    }

    EXPECT_GT(arr.length(), 0);
}

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}