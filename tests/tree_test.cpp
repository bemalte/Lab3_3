// tree_test.cpp
#include "../tree.h"

#include <gtest/gtest.h>

#include <algorithm>
#include <cstdio>
#include <fstream>
#include <vector>

using namespace std;

TEST(BinarySearchTreeTest, DefaultConstructor)
{
    BinarySearchTree bst;
    EXPECT_EQ(bst.getSize(), 0);
    EXPECT_TRUE(bst.isEmpty());
}

TEST(BinarySearchTreeTest, CopyConstructor)
{
    BinarySearchTree bst1;
    bst1.insert(50);
    bst1.insert(30);
    bst1.insert(70);
    bst1.insert(20);
    bst1.insert(40);

    BinarySearchTree bst2(bst1);
    EXPECT_EQ(bst2.getSize(), 5);
    EXPECT_FALSE(bst2.isEmpty());

    // Проверка структуры
    EXPECT_TRUE(bst2.search(50));
    EXPECT_TRUE(bst2.search(30));
    EXPECT_TRUE(bst2.search(70));
    EXPECT_TRUE(bst2.search(20));
    EXPECT_TRUE(bst2.search(40));

    // Изменение оригинала не должно влиять на копию
    bst1.remove(30);
    EXPECT_TRUE(bst2.search(30));  // Копия должна содержать 30
}

TEST(BinarySearchTreeTest, AssignmentOperator)
{
    BinarySearchTree bst1;
    bst1.insert(10);
    bst1.insert(5);
    bst1.insert(15);

    BinarySearchTree bst2;
    bst2.insert(100);
    bst2.insert(200);

    bst2 = bst1;
    EXPECT_EQ(bst2.getSize(), 3);
    EXPECT_TRUE(bst2.search(10));
    EXPECT_TRUE(bst2.search(5));
    EXPECT_TRUE(bst2.search(15));

    // Самоприсваивание
    bst2 = bst2;
    EXPECT_EQ(bst2.getSize(), 3);
}

TEST(BinarySearchTreeTest, Insert)
{
    BinarySearchTree bst;

    // Вставка в пустое дерево
    bst.insert(50);
    EXPECT_EQ(bst.getSize(), 1);
    EXPECT_TRUE(bst.search(50));

    // Вставка меньшего значения
    bst.insert(30);
    EXPECT_EQ(bst.getSize(), 2);
    EXPECT_TRUE(bst.search(30));

    // Вставка большего значения
    bst.insert(70);
    EXPECT_EQ(bst.getSize(), 3);
    EXPECT_TRUE(bst.search(70));

    // Вставка дубликата (не должен добавиться)
    bst.insert(50);
    EXPECT_EQ(bst.getSize(), 3);  // Размер не изменился
}

TEST(BinarySearchTreeTest, Search)
{
    BinarySearchTree bst;
    bst.insert(50);
    bst.insert(30);
    bst.insert(70);
    bst.insert(20);
    bst.insert(40);
    bst.insert(60);
    bst.insert(80);

    // Поиск существующих элементов
    EXPECT_TRUE(bst.search(50));
    EXPECT_TRUE(bst.search(30));
    EXPECT_TRUE(bst.search(70));
    EXPECT_TRUE(bst.search(20));
    EXPECT_TRUE(bst.search(40));
    EXPECT_TRUE(bst.search(60));
    EXPECT_TRUE(bst.search(80));

    // Поиск несуществующих элементов
    EXPECT_FALSE(bst.search(10));
    EXPECT_FALSE(bst.search(90));
    EXPECT_FALSE(bst.search(55));
}

TEST(BinarySearchTreeTest, Remove)
{
    BinarySearchTree bst;

    // Создаем дерево
    bst.insert(50);
    bst.insert(30);
    bst.insert(70);
    bst.insert(20);
    bst.insert(40);
    bst.insert(60);
    bst.insert(80);

    EXPECT_EQ(bst.getSize(), 7);

    // Удаление листа
    bst.remove(20);
    EXPECT_EQ(bst.getSize(), 6);
    EXPECT_FALSE(bst.search(20));
    EXPECT_TRUE(bst.search(30));

    // Удаление узла с одним ребенком
    bst.remove(30);  // Теперь у 30 есть только правый ребенок (40)
    EXPECT_EQ(bst.getSize(), 5);
    EXPECT_FALSE(bst.search(30));
    EXPECT_TRUE(bst.search(40));

    // Удаление узла с двумя детьми
    bst.remove(50);  // Корень с двумя детьми
    EXPECT_EQ(bst.getSize(), 4);
    EXPECT_FALSE(bst.search(50));

    // Удаление несуществующего элемента
    bst.remove(999);
    EXPECT_EQ(bst.getSize(), 4);  // Размер не изменился
}

TEST(BinarySearchTreeTest, RemoveRootOnly)
{
    BinarySearchTree bst;
    bst.insert(50);
    EXPECT_EQ(bst.getSize(), 1);
    EXPECT_TRUE(bst.search(50));

    bst.remove(50);
    EXPECT_EQ(bst.getSize(), 0);
    EXPECT_FALSE(bst.search(50));
    EXPECT_TRUE(bst.isEmpty());
}

TEST(BinarySearchTreeTest, Clear)
{
    BinarySearchTree bst;
    bst.insert(50);
    bst.insert(30);
    bst.insert(70);

    EXPECT_EQ(bst.getSize(), 3);
    bst.clear();
    EXPECT_EQ(bst.getSize(), 0);
    EXPECT_TRUE(bst.isEmpty());

    // Повторное использование
    bst.insert(100);
    EXPECT_EQ(bst.getSize(), 1);
    EXPECT_TRUE(bst.search(100));
}

TEST(BinarySearchTreeTest, Traversals)
{
    BinarySearchTree bst;
    bst.insert(50);
    bst.insert(30);
    bst.insert(70);
    bst.insert(20);
    bst.insert(40);
    bst.insert(60);
    bst.insert(80);

    // Проверка обходов (захватываем stdout)
    testing::internal::CaptureStdout();
    bst.printInorder();
    string inorder = testing::internal::GetCapturedStdout();
    EXPECT_TRUE(inorder.find("20 30 40 50 60 70 80") != string::npos);

    testing::internal::CaptureStdout();
    bst.printPreorder();
    string preorder = testing::internal::GetCapturedStdout();
    EXPECT_TRUE(preorder.find("50 30 20 40 70 60 80") != string::npos);

    testing::internal::CaptureStdout();
    bst.printPostorder();
    string postorder = testing::internal::GetCapturedStdout();
    EXPECT_TRUE(postorder.find("20 40 30 60 80 70 50") != string::npos);

    testing::internal::CaptureStdout();
    bst.printLevelOrder();
    string levelorder = testing::internal::GetCapturedStdout();
    EXPECT_TRUE(levelorder.find("50 30 70 20 40 60 80") != string::npos);
}

TEST(BinarySearchTreeTest, PrintTree)
{
    BinarySearchTree bst;
    bst.insert(50);
    bst.insert(30);
    bst.insert(70);

    testing::internal::CaptureStdout();
    bst.printTree();
    string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(output.find("Бинарное дерево поиска") != string::npos);
    EXPECT_TRUE(output.find("Корень: 50") != string::npos);
    EXPECT_TRUE(output.find("50") != string::npos);
    EXPECT_TRUE(output.find("30") != string::npos);
    EXPECT_TRUE(output.find("70") != string::npos);
}

TEST(BinarySearchTreeTest, PrintDetails)
{
    BinarySearchTree bst;
    bst.insert(50);
    bst.insert(30);

    testing::internal::CaptureStdout();
    bst.printDetails();
    string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(output.find("Подробный вывод бинарного дерева") != string::npos);
    EXPECT_TRUE(output.find("Корень: 50") != string::npos);
    EXPECT_TRUE(output.find("Левый: 30") != string::npos);
}

TEST(BinarySearchTreeTest, TextFileSerialization)
{
    BinarySearchTree bst;
    bst.insert(50);
    bst.insert(30);
    bst.insert(70);
    bst.insert(20);
    bst.insert(40);

    const string filename = "test_tree.txt";
    bst.saveToTextFile(filename);

    BinarySearchTree loadedBst;
    loadedBst.loadFromTextFile(filename);

    EXPECT_EQ(loadedBst.getSize(), bst.getSize());

    // Проверка структуры
    EXPECT_TRUE(loadedBst.search(50));
    EXPECT_TRUE(loadedBst.search(30));
    EXPECT_TRUE(loadedBst.search(70));
    EXPECT_TRUE(loadedBst.search(20));
    EXPECT_TRUE(loadedBst.search(40));

    remove(filename.c_str());
}

TEST(BinarySearchTreeTest, BinaryFileSerialization)
{
    BinarySearchTree bst;
    bst.insert(100);
    bst.insert(50);
    bst.insert(150);
    bst.insert(25);
    bst.insert(75);

    const string filename = "test_tree.bin";
    bst.saveToBinaryFile(filename);

    BinarySearchTree loadedBst;
    loadedBst.loadFromBinaryFile(filename);

    EXPECT_EQ(loadedBst.getSize(), bst.getSize());

    // Проверка структуры
    EXPECT_TRUE(loadedBst.search(100));
    EXPECT_TRUE(loadedBst.search(50));
    EXPECT_TRUE(loadedBst.search(150));
    EXPECT_TRUE(loadedBst.search(25));
    EXPECT_TRUE(loadedBst.search(75));

    remove(filename.c_str());
}

TEST(BinarySearchTreeTest, SerializeEmptyTree)
{
    BinarySearchTree bst;
    const string filename_txt = "test_empty_tree.txt";
    const string filename_bin = "test_empty_tree.bin";

    bst.saveToTextFile(filename_txt);
    BinarySearchTree loaded1;
    loaded1.loadFromTextFile(filename_txt);
    EXPECT_EQ(loaded1.getSize(), 0);
    EXPECT_TRUE(loaded1.isEmpty());

    bst.saveToBinaryFile(filename_bin);
    BinarySearchTree loaded2;
    loaded2.loadFromBinaryFile(filename_bin);
    EXPECT_EQ(loaded2.getSize(), 0);
    EXPECT_TRUE(loaded2.isEmpty());

    remove(filename_txt.c_str());
    remove(filename_bin.c_str());
}

TEST(BinarySearchTreeTest, FindMinMax)
{
    BinarySearchTree bst;
    bst.insert(50);
    bst.insert(30);
    bst.insert(70);
    bst.insert(20);
    bst.insert(40);
    bst.insert(60);
    bst.insert(80);

    EXPECT_EQ(bst.findMin(), 20);
    EXPECT_EQ(bst.findMax(), 80);

    // Удаляем минимальный и максимальный
    bst.remove(20);
    bst.remove(80);

    EXPECT_EQ(bst.findMin(), 30);
    EXPECT_EQ(bst.findMax(), 70);
}

TEST(BinarySearchTreeTest, FindMinMaxEmptyTree)
{
    BinarySearchTree bst;
    EXPECT_THROW(bst.findMin(), runtime_error);
    EXPECT_THROW(bst.findMax(), runtime_error);
}

TEST(BinarySearchTreeTest, GetHeight)
{
    BinarySearchTree bst;

    // Пустое дерево
    EXPECT_EQ(bst.getHeight(), 0);

    // Только корень
    bst.insert(50);
    EXPECT_EQ(bst.getHeight(), 1);

    // Сбалансированное дерево высотой 3
    bst.insert(30);
    bst.insert(70);
    EXPECT_EQ(bst.getHeight(), 2);

    bst.insert(20);
    bst.insert(40);
    bst.insert(60);
    bst.insert(80);
    EXPECT_EQ(bst.getHeight(), 3);

    // Вырожденное дерево (высота = количеству элементов)
    BinarySearchTree degenerate;
    for (int i = 1; i <= 5; i++)
    {
        degenerate.insert(i * 10);
    }
    EXPECT_EQ(degenerate.getHeight(), 5);
}

TEST(BinarySearchTreeTest, IsBalanced)
{
    // Сбалансированное дерево
    BinarySearchTree balanced;
    balanced.insert(50);
    balanced.insert(30);
    balanced.insert(70);
    balanced.insert(20);
    balanced.insert(40);
    balanced.insert(60);
    balanced.insert(80);
    EXPECT_TRUE(balanced.isBalanced());

    // Вырожденное дерево
    BinarySearchTree degenerate;
    for (int i = 1; i <= 5; i++)
    {
        degenerate.insert(i * 10);
    }
    EXPECT_FALSE(degenerate.isBalanced());

    // Пустое дерево
    BinarySearchTree empty;
    EXPECT_TRUE(empty.isBalanced());

    // Один элемент
    BinarySearchTree single;
    single.insert(50);
    EXPECT_TRUE(single.isBalanced());
}

TEST(BinarySearchTreeTest, LargeTreeOperations)
{
    BinarySearchTree bst;
    const int count = 1000;

    vector<int> numbers;
    for (int i = 0; i < count; i++)
    {
        numbers.push_back(i);
    }
    random_shuffle(numbers.begin(), numbers.end());

    for (int num : numbers)
    {
        bst.insert(num);
    }

    EXPECT_EQ(bst.getSize(), count);

    // Поиск всех элементов
    for (int i = 0; i < count; i++)
    {
        EXPECT_TRUE(bst.search(i));
    }

    // Удаление половины элементов
    for (int i = 0; i < count; i += 2)
    {
        bst.remove(i);
    }

    EXPECT_EQ(bst.getSize(), count / 2);

    // Проверка оставшихся элементов
    for (int i = 1; i < count; i += 2)
    {
        EXPECT_TRUE(bst.search(i));
    }
    for (int i = 0; i < count; i += 2)
    {
        EXPECT_FALSE(bst.search(i));
    }
}

TEST(BinarySearchTreeTest, BSTProperty)
{
    BinarySearchTree bst;

    // Вставка в случайном порядке
    vector<int> values = {50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 45, 55, 65, 75, 85};

    for (int value : values)
    {
        bst.insert(value);
    }

    // Проверка свойства BST через inorder обход
    testing::internal::CaptureStdout();
    bst.printInorder();
    string inorder = testing::internal::GetCapturedStdout();

    // Inorder обход должен быть отсортированным
    vector<int> sorted = values;
    sort(sorted.begin(), sorted.end());

    string expected;
    for (int val : sorted)
    {
        expected += to_string(val) + " ";
    }

    EXPECT_TRUE(inorder.find(expected) != string::npos);
}

TEST(BinarySearchTreeTest, MemoryManagement)
{
    BinarySearchTree* dynamicBst = new BinarySearchTree();

    for (int i = 0; i < 100; i++)
    {
        dynamicBst->insert(i * 10);
    }

    // Копирование
    BinarySearchTree copy1 = *dynamicBst;
    BinarySearchTree copy2(*dynamicBst);

    // Присваивание
    BinarySearchTree copy3;
    copy3 = *dynamicBst;

    delete dynamicBst;

    // Проверяем, что копии работают
    EXPECT_EQ(copy1.getSize(), 100);
    EXPECT_EQ(copy2.getSize(), 100);
    EXPECT_EQ(copy3.getSize(), 100);

    for (int i = 0; i < 100; i++)
    {
        EXPECT_TRUE(copy1.search(i * 10));
    }
}

TEST(BinarySearchTreeTest, EdgeCases)
{
    BinarySearchTree bst;

    // Вставка отрицательных чисел
    bst.insert(-50);
    bst.insert(-30);
    bst.insert(-70);
    EXPECT_EQ(bst.getSize(), 3);
    EXPECT_TRUE(bst.search(-50));
    EXPECT_TRUE(bst.search(-70));

    // Вставка нуля
    bst.insert(0);
    EXPECT_TRUE(bst.search(0));

    // Большие числа
    bst.insert(1000000);
    bst.insert(-1000000);
    EXPECT_TRUE(bst.search(1000000));
    EXPECT_TRUE(bst.search(-1000000));
}

TEST(BinarySearchTreeTest, ComplexRemovalCases)
{
    // Случай 1: Удаление корня с двумя детьми
    {
        BinarySearchTree bst;
        bst.insert(50);
        bst.insert(30);
        bst.insert(70);
        bst.insert(40);

        bst.remove(50);  // Корень с двумя детьми
        EXPECT_EQ(bst.getSize(), 3);
        EXPECT_FALSE(bst.search(50));
        EXPECT_TRUE(bst.search(30));
        EXPECT_TRUE(bst.search(40));
        EXPECT_TRUE(bst.search(70));
    }

    // Случай 2: Удаление узла, у которого преемник имеет правого ребенка
    {
        BinarySearchTree bst;
        bst.insert(50);
        bst.insert(30);
        bst.insert(70);
        bst.insert(65);
        bst.insert(80);
        bst.insert(60);
        bst.insert(68);

        bst.remove(70);  // Узел 70 имеет преемника 80, у которого есть левый ребенок 65
        EXPECT_FALSE(bst.search(70));
        EXPECT_TRUE(bst.search(65));
        EXPECT_TRUE(bst.search(80));
    }
}

TEST(BinarySearchTreeTest, SerializeFileErrors)
{
    BinarySearchTree bst;
    bst.insert(50);

    EXPECT_THROW(bst.loadFromTextFile("nonexistent.txt"), runtime_error);
    EXPECT_THROW(bst.loadFromBinaryFile("nonexistent.bin"), runtime_error);
}

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}