#ifndef HASH_H
#define HASH_H

#include <cmath>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

// Структура узла хеш-таблицы
struct HashNode
{
    string key;
    string value;
    bool occupied;
    bool deleted;  // Флаг для пометки удаленных элементов

    HashNode() : occupied(false), deleted(false)
    {
    }
    HashNode(const string& k, const string& v) : key(k), value(v), occupied(true), deleted(false)
    {
    }
};

class DoubleHashTable
{
   private:
    vector<HashNode> table;
    int capacity;
    int size;
    int prime;  // Простое число для второй хеш-функции

    // Сложность: O(m) где m - длина ключа
    int hash1(const string& key) const
    {
        unsigned long hash = 5381;
        for (char c : key)
        {
            hash = ((hash << 5) + hash) + c;  // hash * 33 + c
        }
        return hash % capacity;
    }

    // Сложность: O(m) где m - длина ключа
    int hash2(const string& key) const
    {
        unsigned long hash = 0;
        for (char c : key)
        {
            hash = c + (hash << 6) + (hash << 16) - hash;
        }
        return prime - (hash % prime);
    }

    // Сложность: O(√n)
    int findPrime(int n)
    {
        for (int i = n - 1; i >= 2; i--)
        {
            bool isPrime = true;
            for (int j = 2; j * j <= i; j++)
            {
                if (i % j == 0)
                {
                    isPrime = false;
                    break;
                }
            }
            if (isPrime) return i;
        }
        return 7;  // Возвращаем маленькое простое по умолчанию
    }

    // Сложность: O(n) - рехеширование всей таблицы
    void rehash()
    {
        int oldCapacity = capacity;
        capacity = capacity * 2 + 1;
        prime = findPrime(capacity);

        vector<HashNode> oldTable = table;
        table.clear();
        table.resize(capacity);
        size = 0;

        for (int i = 0; i < oldCapacity; i++)
        {
            if (oldTable[i].occupied && !oldTable[i].deleted)
            {
                insert(oldTable[i].key, oldTable[i].value);
            }
        }
    }

   public:
    // Сложность: O(1)
    DoubleHashTable() : capacity(101), size(0)
    {
        table.resize(capacity);
        prime = findPrime(capacity);
    }

    // Сложность: O(1)
    DoubleHashTable(int initialCapacity) : capacity(initialCapacity), size(0)
    {
        if (initialCapacity <= 0)
        {
            throw invalid_argument("Емкость должна быть положительной");
        }
        table.resize(capacity);
        prime = findPrime(capacity);
    }

    // Конструктор копирования: O(n)
    DoubleHashTable(const DoubleHashTable& other)
    {
        capacity = other.capacity;
        size = other.size;
        prime = other.prime;
        table = other.table;  // Глубокое копирование вектора
    }

    // Оператор присваивания: O(n)
    DoubleHashTable& operator=(const DoubleHashTable& other)
    {
        if (this != &other)
        {
            capacity = other.capacity;
            size = other.size;
            prime = other.prime;
            table = other.table;  // Глубокое копирование вектора
        }
        return *this;
    }

    // Сложность: O(1)
    ~DoubleHashTable()
    {
        clear();
    }

    // Сложность: O(1) в среднем случае, O(n) при рехешировании
    void insert(const string& key, const string& value)
    {
        if (size >= capacity * 0.7)
        {
            rehash();
        }

        int index = hash1(key);
        int step = hash2(key);
        int firstDeleted = -1;  // Запоминаем первую удаленную ячейку

        for (int i = 0; i < capacity; i++)
        {
            int current = (index + i * step) % capacity;

            // Если нашли пустую ячейку (никогда не занятую)
            if (!table[current].occupied && !table[current].deleted)
            {
                // Если нашли удаленную ячейку раньше, вставляем туда
                if (firstDeleted != -1)
                {
                    table[firstDeleted] = HashNode(key, value);
                }
                else
                {
                    table[current] = HashNode(key, value);
                }
                size++;
                return;
            }

            // Если нашли удаленную ячейку, запоминаем ее
            if (table[current].deleted && firstDeleted == -1)
            {
                firstDeleted = current;
            }

            // Если нашли тот же ключ, обновляем значение
            else if (table[current].occupied && !table[current].deleted &&
                     table[current].key == key)
            {
                table[current].value = value;
                return;
            }
        }

        // Если дошли сюда и нашли удаленную ячейку, используем ее
        if (firstDeleted != -1)
        {
            table[firstDeleted] = HashNode(key, value);
            size++;
            return;
        }

        // Если таблица полностью заполнена (все занято и нет удаленных)
        rehash();
        insert(key, value);
    }

    // Сложность: O(1) в среднем случае
    bool search(const string& key, string& value) const
    {
        int index = hash1(key);
        int step = hash2(key);

        for (int i = 0; i < capacity; i++)
        {
            int current = (index + i * step) % capacity;

            // Если ячейка НИКОГДА не была занята, останавливаемся
            if (!table[current].occupied && !table[current].deleted)
            {
                return false;
            }

            // Если ячейка занята и ключ совпадает
            if (table[current].occupied && !table[current].deleted && table[current].key == key)
            {
                value = table[current].value;
                return true;
            }
        }

        return false;
    }

    // Сложность: O(1) в среднем случае
    void remove(const string& key)
    {
        int index = hash1(key);
        int step = hash2(key);

        for (int i = 0; i < capacity; i++)
        {
            int current = (index + i * step) % capacity;

            // Если нашли пустую ячейку (никогда не занятую)
            if (!table[current].occupied && !table[current].deleted)
            {
                return;
            }

            // Если нашли ключ
            if (table[current].occupied && !table[current].deleted && table[current].key == key)
            {
                table[current].deleted = true;
                size--;
                return;
            }
        }
    }

    // Сложность: O(n)
    void clear()
    {
        for (int i = 0; i < capacity; i++)
        {
            table[i] = HashNode();
        }
        size = 0;
    }

    // Сложность: O(1)
    int getSize() const
    {
        return size;
    }

    // Сложность: O(1)
    int getCapacity() const
    {
        return capacity;
    }

    // Сложность: O(1)
    double getLoadFactor() const
    {
        return static_cast<double>(size) / capacity;
    }

    // Сложность: O(n)
    void printDetails() const
    {
        cout << "Double Hash Table Details:" << endl;
        cout << "Size: " << size << endl;
        cout << "Capacity: " << capacity << endl;
        cout << "Load Factor: " << getLoadFactor() << endl;
        cout << "Prime for hash2: " << prime << endl;
        cout << "Occupied slots:" << endl;

        for (int i = 0; i < capacity; i++)
        {
            if (table[i].occupied && !table[i].deleted)
            {
                cout << "  [" << i << "] Key: " << table[i].key << ", Value: " << table[i].value
                     << endl;
            }
            else if (table[i].deleted)
            {
                cout << "  [" << i << "] DELETED" << endl;
            }
        }
    }

    // Сложность: O(n)
    vector<pair<string, string>> getAllElements() const
    {
        vector<pair<string, string>> elements;
        for (int i = 0; i < capacity; i++)
        {
            if (table[i].occupied && !table[i].deleted)
            {
                elements.push_back({table[i].key, table[i].value});
            }
        }
        return elements;
    }

    // Текстовая сериализация: O(n)
    void saveToTextFile(const string& filename) const
    {
        ofstream file(filename);
        if (!file.is_open())
        {
            throw runtime_error("Не удалось открыть файл для записи: " + filename);
        }

        file << capacity << " " << size << " " << prime << endl;
        for (int i = 0; i < capacity; i++)
        {
            if (table[i].occupied && !table[i].deleted)
            {
                file << i << " " << table[i].key << " " << table[i].value << endl;
            }
        }

        file.close();
    }

    // Текстовая десериализация: O(n)
    void loadFromTextFile(const string& filename)
    {
        ifstream file(filename);
        if (!file.is_open())
        {
            throw runtime_error("Не удалось открыть файл для чтения: " + filename);
        }

        clear();
        file >> capacity >> size >> prime;
        table.resize(capacity);

        int index;
        string key, value;
        while (file >> index >> key >> value)
        {
            if (index >= 0 && index < capacity)
            {
                table[index] = HashNode(key, value);
            }
        }

        file.close();
    }

    // Бинарная сериализация: O(n)
    void saveToBinaryFile(const string& filename) const
    {
        ofstream file(filename, ios::binary);
        if (!file.is_open())
        {
            throw runtime_error("Не удалось открыть файл для записи: " + filename);
        }

        file.write(reinterpret_cast<const char*>(&capacity), sizeof(capacity));
        file.write(reinterpret_cast<const char*>(&size), sizeof(size));
        file.write(reinterpret_cast<const char*>(&prime), sizeof(prime));

        for (int i = 0; i < capacity; i++)
        {
            if (table[i].occupied && !table[i].deleted)
            {
                file.write(reinterpret_cast<const char*>(&i), sizeof(i));

                size_t keySize = table[i].key.size();
                file.write(reinterpret_cast<const char*>(&keySize), sizeof(keySize));
                file.write(table[i].key.c_str(), keySize);

                size_t valueSize = table[i].value.size();
                file.write(reinterpret_cast<const char*>(&valueSize), sizeof(valueSize));
                file.write(table[i].value.c_str(), valueSize);
            }
        }

        // Маркер конца данных
        int endMarker = -1;
        file.write(reinterpret_cast<const char*>(&endMarker), sizeof(endMarker));

        file.close();
    }

    // Бинарная десериализация: O(n)
    void loadFromBinaryFile(const string& filename)
    {
        ifstream file(filename, ios::binary);
        if (!file.is_open())
        {
            throw runtime_error("Не удалось открыть файл для чтения: " + filename);
        }

        clear();
        file.read(reinterpret_cast<char*>(&capacity), sizeof(capacity));
        file.read(reinterpret_cast<char*>(&size), sizeof(size));
        file.read(reinterpret_cast<char*>(&prime), sizeof(prime));

        table.resize(capacity);

        int index;
        while (file.read(reinterpret_cast<char*>(&index), sizeof(index)) && index != -1)
        {
            if (index >= 0 && index < capacity)
            {
                size_t keySize;
                file.read(reinterpret_cast<char*>(&keySize), sizeof(keySize));
                string key(keySize, '\0');
                file.read(&key[0], keySize);

                size_t valueSize;
                file.read(reinterpret_cast<char*>(&valueSize), sizeof(valueSize));
                string value(valueSize, '\0');
                file.read(&value[0], valueSize);

                table[index] = HashNode(key, value);
            }
        }

        file.close();
    }

    // Проверка наличия ключа: O(1) в среднем случае
    bool contains(const string& key) const
    {
        string dummy;
        return search(key, dummy);
    }

    // Оператор доступа по ключу: O(1) в среднем случае
    string& operator[](const string& key)
    {
        string value;
        if (!search(key, value))
        {
            insert(key, "");
        }

        // Находим элемент и возвращаем ссылку на значение
        int index = hash1(key);
        int step = hash2(key);

        for (int i = 0; i < capacity; i++)
        {
            int current = (index + i * step) % capacity;
            if (table[current].occupied && !table[current].deleted && table[current].key == key)
            {
                return table[current].value;
            }
        }

        throw runtime_error("Элемент не найден после вставки");
    }

    // Константный оператор доступа: O(1) в среднем случае
    const string& operator[](const string& key) const
    {
        string value;
        if (!search(key, value))
        {
            throw out_of_range("Ключ не найден: " + key);
        }

        int index = hash1(key);
        int step = hash2(key);

        for (int i = 0; i < capacity; i++)
        {
            int current = (index + i * step) % capacity;
            if (table[current].occupied && !table[current].deleted && table[current].key == key)
            {
                return table[current].value;
            }
        }

        throw runtime_error("Элемент не найден после поиска");
    }
};

#endif