// hash_test.cpp
#include "../hash.h"

#include <gtest/gtest.h>

#include <cstdio>
#include <fstream>
#include <unordered_map>

using namespace std;

TEST(DoubleHashTableTest, DefaultConstructor)
{
    DoubleHashTable ht;
    EXPECT_EQ(ht.getSize(), 0);
    EXPECT_EQ(ht.getCapacity(), 101);
    EXPECT_DOUBLE_EQ(ht.getLoadFactor(), 0.0);
}

TEST(DoubleHashTableTest, ParameterizedConstructor)
{
    DoubleHashTable ht(50);
    EXPECT_EQ(ht.getSize(), 0);
    EXPECT_EQ(ht.getCapacity(), 50);

    EXPECT_THROW(DoubleHashTable ht2(0), invalid_argument);
    EXPECT_THROW(DoubleHashTable ht3(-10), invalid_argument);
}

TEST(DoubleHashTableTest, CopyConstructor)
{
    DoubleHashTable ht1;
    ht1.insert("key1", "value1");
    ht1.insert("key2", "value2");
    ht1.insert("key3", "value3");

    DoubleHashTable ht2(ht1);
    EXPECT_EQ(ht2.getSize(), 3);
    EXPECT_EQ(ht2.getCapacity(), ht1.getCapacity());

    // Проверка содержимого
    string value;
    EXPECT_TRUE(ht2.search("key1", value));
    EXPECT_EQ(value, "value1");
    EXPECT_TRUE(ht2.search("key2", value));
    EXPECT_EQ(value, "value2");
    EXPECT_TRUE(ht2.search("key3", value));
    EXPECT_EQ(value, "value3");

    // Изменение оригинала не должно влиять на копию
    ht1.remove("key1");
    EXPECT_TRUE(ht2.search("key1", value));  // Копия должна содержать key1
}

TEST(DoubleHashTableTest, AssignmentOperator)
{
    DoubleHashTable ht1;
    ht1.insert("a", "1");
    ht1.insert("b", "2");
    ht1.insert("c", "3");

    DoubleHashTable ht2;
    ht2.insert("old", "value");
    ht2 = ht1;

    EXPECT_EQ(ht2.getSize(), 3);
    string value;
    EXPECT_TRUE(ht2.search("a", value));
    EXPECT_EQ(value, "1");
    EXPECT_TRUE(ht2.search("b", value));
    EXPECT_EQ(value, "2");
    EXPECT_TRUE(ht2.search("c", value));
    EXPECT_EQ(value, "3");

    // Самоприсваивание
    ht2 = ht2;
    EXPECT_EQ(ht2.getSize(), 3);
}

TEST(DoubleHashTableTest, Insert)
{
    DoubleHashTable ht;

    // Вставка первого элемента
    ht.insert("key1", "value1");
    EXPECT_EQ(ht.getSize(), 1);
    EXPECT_DOUBLE_EQ(ht.getLoadFactor(), 1.0 / ht.getCapacity());

    // Вставка второго элемента
    ht.insert("key2", "value2");
    EXPECT_EQ(ht.getSize(), 2);

    // Обновление существующего ключа
    ht.insert("key1", "new_value");
    EXPECT_EQ(ht.getSize(), 2);  // Размер не должен измениться

    string value;
    ht.search("key1", value);
    EXPECT_EQ(value, "new_value");
}

TEST(DoubleHashTableTest, Search)
{
    DoubleHashTable ht;
    ht.insert("apple", "red");
    ht.insert("banana", "yellow");
    ht.insert("grape", "purple");

    string value;
    EXPECT_TRUE(ht.search("apple", value));
    EXPECT_EQ(value, "red");

    EXPECT_TRUE(ht.search("banana", value));
    EXPECT_EQ(value, "yellow");

    EXPECT_TRUE(ht.search("grape", value));
    EXPECT_EQ(value, "purple");

    // Поиск несуществующего ключа
    EXPECT_FALSE(ht.search("orange", value));
}

TEST(DoubleHashTableTest, Remove)
{
    DoubleHashTable ht;
    ht.insert("key1", "value1");
    ht.insert("key2", "value2");
    ht.insert("key3", "value3");

    EXPECT_EQ(ht.getSize(), 3);

    // Удаление существующего ключа
    ht.remove("key2");
    EXPECT_EQ(ht.getSize(), 2);

    string value;
    EXPECT_FALSE(ht.search("key2", value));
    EXPECT_TRUE(ht.search("key1", value));
    EXPECT_TRUE(ht.search("key3", value));

    // Удаление несуществующего ключа
    ht.remove("nonexistent");
    EXPECT_EQ(ht.getSize(), 2);  // Размер не изменился

    // Вставка после удаления (должна работать)
    ht.insert("key4", "value4");
    EXPECT_EQ(ht.getSize(), 3);
    EXPECT_TRUE(ht.search("key4", value));
    EXPECT_EQ(value, "value4");
}

TEST(DoubleHashTableTest, Clear)
{
    DoubleHashTable ht;
    ht.insert("key1", "value1");
    ht.insert("key2", "value2");
    ht.insert("key3", "value3");

    EXPECT_EQ(ht.getSize(), 3);
    ht.clear();
    EXPECT_EQ(ht.getSize(), 0);
    EXPECT_DOUBLE_EQ(ht.getLoadFactor(), 0.0);

    // Повторное использование
    ht.insert("new", "value");
    EXPECT_EQ(ht.getSize(), 1);
    string value;
    EXPECT_TRUE(ht.search("new", value));
    EXPECT_EQ(value, "value");
}

TEST(DoubleHashTableTest, Contains)
{
    DoubleHashTable ht;
    ht.insert("key1", "value1");
    ht.insert("key2", "value2");

    EXPECT_TRUE(ht.contains("key1"));
    EXPECT_TRUE(ht.contains("key2"));
    EXPECT_FALSE(ht.contains("key3"));
}

TEST(DoubleHashTableTest, IndexOperator)
{
    DoubleHashTable ht;

    // Оператор [] для вставки
    ht["key1"] = "value1";
    ht["key2"] = "value2";

    EXPECT_EQ(ht.getSize(), 2);

    // Оператор [] для чтения
    EXPECT_EQ(ht["key1"], "value1");
    EXPECT_EQ(ht["key2"], "value2");

    // Обновление через оператор []
    ht["key1"] = "new_value";
    EXPECT_EQ(ht["key1"], "new_value");
    EXPECT_EQ(ht.getSize(), 2);  // Размер не изменился

    // Автоматическая вставка при чтении несуществующего ключа
    string value = ht["key3"];  // key3 будет вставлен с пустым значением
    EXPECT_EQ(ht.getSize(), 3);
    EXPECT_TRUE(ht.contains("key3"));
}

TEST(DoubleHashTableTest, IndexOperatorConst)
{
    DoubleHashTable ht;
    ht["key1"] = "value1";
    ht["key2"] = "value2";

    const DoubleHashTable& constHt = ht;

    EXPECT_EQ(constHt["key1"], "value1");
    EXPECT_EQ(constHt["key2"], "value2");

    // Попытка доступа к несуществующему ключу должна бросить исключение
    EXPECT_THROW(constHt["nonexistent"], out_of_range);
}

TEST(DoubleHashTableTest, PrintDetails)
{
    DoubleHashTable ht;
    ht.insert("test", "data");
    ht.insert("another", "value");

    testing::internal::CaptureStdout();
    ht.printDetails();
    string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(output.find("Double Hash Table Details") != string::npos);
    EXPECT_TRUE(output.find("Size:") != string::npos);
    EXPECT_TRUE(output.find("Capacity:") != string::npos);
    EXPECT_TRUE(output.find("Load Factor:") != string::npos);
}

TEST(DoubleHashTableTest, GetAllElements)
{
    DoubleHashTable ht;
    ht.insert("a", "1");
    ht.insert("b", "2");
    ht.insert("c", "3");

    vector<pair<string, string>> elements = ht.getAllElements();
    EXPECT_EQ(elements.size(), 3);

    // Преобразуем в unordered_map для удобства проверки
    unordered_map<string, string> elementMap;
    for (const auto& p : elements)
    {
        elementMap[p.first] = p.second;
    }

    EXPECT_EQ(elementMap["a"], "1");
    EXPECT_EQ(elementMap["b"], "2");
    EXPECT_EQ(elementMap["c"], "3");
}

TEST(DoubleHashTableTest, TextFileSerialization)
{
    DoubleHashTable ht;
    ht.insert("name", "John");
    ht.insert("age", "30");
    ht.insert("city", "New York");
    ht.insert("job", "Engineer");

    const string filename = "test_hash.txt";
    ht.saveToTextFile(filename);

    DoubleHashTable loadedHt;
    loadedHt.loadFromTextFile(filename);

    EXPECT_EQ(loadedHt.getSize(), ht.getSize());

    vector<pair<string, string>> original = ht.getAllElements();
    vector<pair<string, string>> loaded = loadedHt.getAllElements();

    // Сортируем для сравнения
    sort(original.begin(), original.end());
    sort(loaded.begin(), loaded.end());

    EXPECT_EQ(original, loaded);

    remove(filename.c_str());
}

TEST(DoubleHashTableTest, BinaryFileSerialization)
{
    DoubleHashTable ht;
    ht.insert("username", "alice");
    ht.insert("email", "alice@example.com");
    ht.insert("score", "100");
    ht.insert("level", "5");

    const string filename = "test_hash.bin";
    ht.saveToBinaryFile(filename);

    DoubleHashTable loadedHt;
    loadedHt.loadFromBinaryFile(filename);

    EXPECT_EQ(loadedHt.getSize(), ht.getSize());

    // Проверка содержимого
    EXPECT_EQ(loadedHt["username"], "alice");
    EXPECT_EQ(loadedHt["email"], "alice@example.com");
    EXPECT_EQ(loadedHt["score"], "100");
    EXPECT_EQ(loadedHt["level"], "5");

    remove(filename.c_str());
}

TEST(DoubleHashTableTest, SerializeEmptyTable)
{
    DoubleHashTable ht;
    const string filename_txt = "test_empty_hash.txt";
    const string filename_bin = "test_empty_hash.bin";

    ht.saveToTextFile(filename_txt);
    DoubleHashTable loaded1;
    loaded1.loadFromTextFile(filename_txt);
    EXPECT_EQ(loaded1.getSize(), 0);
    EXPECT_DOUBLE_EQ(loaded1.getLoadFactor(), 0.0);

    ht.saveToBinaryFile(filename_bin);
    DoubleHashTable loaded2;
    loaded2.loadFromBinaryFile(filename_bin);
    EXPECT_EQ(loaded2.getSize(), 0);
    EXPECT_DOUBLE_EQ(loaded2.getLoadFactor(), 0.0);

    remove(filename_txt.c_str());
    remove(filename_bin.c_str());
}

TEST(DoubleHashTableTest, CollisionHandling)
{
    DoubleHashTable ht(10);  // Маленькая емкость для создания коллизий

    // Вставка элементов, которые могут вызвать коллизии
    ht.insert("abc", "value1");
    ht.insert("bac", "value2");
    ht.insert("cba", "value3");

    EXPECT_EQ(ht.getSize(), 3);

    // Проверка, что все элементы доступны
    EXPECT_EQ(ht["abc"], "value1");
    EXPECT_EQ(ht["bac"], "value2");
    EXPECT_EQ(ht["cba"], "value3");

    // Удаление и повторная вставка
    ht.remove("bac");
    EXPECT_EQ(ht.getSize(), 2);
    EXPECT_FALSE(ht.contains("bac"));

    ht.insert("new", "value4");
    EXPECT_EQ(ht.getSize(), 3);
    EXPECT_EQ(ht["new"], "value4");
}

TEST(DoubleHashTableTest, Rehashing)
{
    DoubleHashTable ht(5);  // Очень маленькая начальная емкость

    int initialCapacity = ht.getCapacity();

    // Вставка элементов для запуска rehash
    for (int i = 0; i < 10; i++)
    {
        ht.insert("key" + to_string(i), "value" + to_string(i));
    }

    // После rehash емкость должна увеличиться
    EXPECT_GT(ht.getCapacity(), initialCapacity);
    EXPECT_EQ(ht.getSize(), 10);

    // Проверка, что все элементы доступны после rehash
    for (int i = 0; i < 10; i++)
    {
        EXPECT_EQ(ht["key" + to_string(i)], "value" + to_string(i));
    }

    // Проверка load factor
    EXPECT_LT(ht.getLoadFactor(), 0.7);  // После rehash load factor должен быть < 0.7
}

TEST(DoubleHashTableTest, LargeTableOperations)
{
    DoubleHashTable ht;
    const int count = 1000;

    for (int i = 0; i < count; i++)
    {
        ht.insert("key_" + to_string(i), "value_" + to_string(i));
    }

    EXPECT_EQ(ht.getSize(), count);

    // Проверка всех элементов
    for (int i = 0; i < count; i++)
    {
        string key = "key_" + to_string(i);
        string expected = "value_" + to_string(i);
        EXPECT_EQ(ht[key], expected);
    }

    // Удаление половины элементов
    for (int i = 0; i < count; i += 2)
    {
        ht.remove("key_" + to_string(i));
    }

    EXPECT_EQ(ht.getSize(), count / 2);

    // Проверка оставшихся элементов
    for (int i = 1; i < count; i += 2)
    {
        string key = "key_" + to_string(i);
        string expected = "value_" + to_string(i);
        EXPECT_EQ(ht[key], expected);
    }
}

TEST(DoubleHashTableTest, MemoryManagement)
{
    DoubleHashTable* dynamicHt = new DoubleHashTable();

    for (int i = 0; i < 100; i++)
    {
        dynamicHt->insert("dynamic_key_" + to_string(i), "dynamic_value_" + to_string(i));
    }

    // Копирование
    DoubleHashTable copy1 = *dynamicHt;
    DoubleHashTable copy2(*dynamicHt);

    // Присваивание
    DoubleHashTable copy3;
    copy3 = *dynamicHt;

    delete dynamicHt;

    // Проверяем, что копии работают
    EXPECT_EQ(copy1.getSize(), 100);
    EXPECT_EQ(copy2.getSize(), 100);
    EXPECT_EQ(copy3.getSize(), 100);

    for (int i = 0; i < 100; i++)
    {
        string key = "dynamic_key_" + to_string(i);
        string expected = "dynamic_value_" + to_string(i);
        EXPECT_EQ(copy1[key], expected);
    }
}

TEST(DoubleHashTableTest, EdgeCases)
{
    DoubleHashTable ht;

    // Пустые ключи и значения
    ht.insert("", "empty_key");
    ht.insert("empty_value", "");
    EXPECT_EQ(ht.getSize(), 2);
    EXPECT_EQ(ht[""], "empty_key");
    EXPECT_EQ(ht["empty_value"], "");

    // Специальные символы в ключах и значениях
    ht.insert("key with spaces", "value with spaces");
    ht.insert("key\nwith\nnewlines", "value\nwith\nnewlines");
    ht.insert("key\twith\ttabs", "value\twith\ttabs");

    EXPECT_EQ(ht["key with spaces"], "value with spaces");
    EXPECT_EQ(ht["key\nwith\nnewlines"], "value\nwith\nnewlines");
    EXPECT_EQ(ht["key\twith\ttabs"], "value\twith\ttabs");

    // Длинные ключи и значения
    string longKey(1000, 'a');
    string longValue(1000, 'b');
    ht.insert(longKey, longValue);
    EXPECT_EQ(ht[longKey], longValue);
}

TEST(DoubleHashTableTest, TombstoneFunctionality)
{
    DoubleHashTable ht(5);

    // Вставляем элементы
    ht.insert("a", "1");
    ht.insert("b", "2");
    ht.insert("c", "3");

    // Удаляем элемент (становится tombstone)
    ht.remove("b");
    EXPECT_EQ(ht.getSize(), 2);
    EXPECT_FALSE(ht.contains("b"));

    // Вставляем новый элемент - должен занять место tombstone
    ht.insert("d", "4");
    EXPECT_EQ(ht.getSize(), 3);
    EXPECT_TRUE(ht.contains("d"));

    // Проверяем, что другие элементы доступны
    EXPECT_TRUE(ht.contains("a"));
    EXPECT_TRUE(ht.contains("c"));
    EXPECT_EQ(ht["a"], "1");
    EXPECT_EQ(ht["c"], "3");
    EXPECT_EQ(ht["d"], "4");
}

TEST(DoubleHashTableTest, SerializeFileErrors)
{
    DoubleHashTable ht;
    ht.insert("test", "data");

    EXPECT_THROW(ht.loadFromTextFile("nonexistent.txt"), runtime_error);
    EXPECT_THROW(ht.loadFromBinaryFile("nonexistent.bin"), runtime_error);
}

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}