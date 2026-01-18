#ifndef ARRAY_H
#define ARRAY_H

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

class Array
{
   private:
    string* data;  // Указатель на массив элементов
    int size;      // Текущее количество элементов
    int capacity;  // Текущая емкость массива

    // Сложность: O(n)
    void resize(int newCapacity)
    {
        capacity = newCapacity;
        string* newData = new string[capacity];

        for (int i = 0; i < size; i++)
        {
            newData[i] = data[i];
        }

        delete[] data;
        data = newData;
    }

   public:
    // Сложность: O(1)
    Array()
    {
        capacity = 10;
        data = new string[capacity];
        size = 0;
    }

    // Сложность: O(1)
    Array(int initialCapacity)
    {
        if (initialCapacity <= 0)
        {
            throw invalid_argument("Емкость должна быть положительной");
        }
        capacity = initialCapacity;
        data = new string[capacity];
        size = 0;
    }

    // Конструктор копирования: O(n)
    Array(const Array& other)
    {
        capacity = other.capacity;
        size = other.size;
        data = new string[capacity];

        for (int i = 0; i < size; i++)
        {
            data[i] = other.data[i];
        }
    }

    // Оператор присваивания: O(n)
    Array& operator=(const Array& other)
    {
        if (this != &other)
        {
            delete[] data;

            capacity = other.capacity;
            size = other.size;
            data = new string[capacity];

            for (int i = 0; i < size; i++)
            {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    // Сложность: O(1)
    ~Array()
    {
        delete[] data;
    }

    // Сложность: O(1) в среднем случае, O(n) при расширении
    void pushEnd(const string& value)
    {

        if (size >= capacity)
        {
            resize(capacity * 2);
        }

        data[size] = value;
        size++;
    }

    // Сложность: O(n)
    void push(int index, const string& value)
    {
        if (index < 0 || index > size)
        {
            throw out_of_range("Индекс вне диапазона");
        }

        if (size >= capacity)
        {
            resize(capacity * 2);
        }

        for (int i = size; i > index; i--)
        {
            data[i] = data[i - 1];
        }

        data[index] = value;
        size++;
    }

    // Сложность: O(1)
    string get(int index) const
    {
        if (index < 0 || index >= size)
        {
            throw out_of_range("Индекс вне диапазона");
        }
        return data[index];
    }

    // Сложность: O(n)
    void pop(int index)
    {
        if (index < 0 || index >= size)
        {
            throw out_of_range("Индекс вне диапазона");
        }

        for (int i = index; i < size - 1; i++)
        {
            data[i] = data[i + 1];
        }
        size--;
    }

    // Сложность: O(1)
    void replace(int index, const string& value)
    {
        if (index < 0 || index >= size)
        {
            throw out_of_range("Индекс вне диапазона");
        }
        data[index] = value;
    }

    // Сложность: O(1)
    int length() const
    {
        return size;
    }

    // Сложность: O(1)
    int getCapacity() const
    {
        return capacity;
    }

    // Сложность: O(n)
    void display() const
    {
        cout << "[";

        for (int i = 0; i < size; i++)
        {
            cout << data[i];

            if (i < size - 1)
            {
                cout << ", ";
            }
        }

        cout << "]" << endl;
    }

    // Сложность: O(1)
    void clear()
    {
        size = 0;
    }

    // Текстовая сериализация: O(n)
    void saveToTextFile(const string& filename) const
    {
        ofstream file(filename);

        if (!file.is_open())
        {
            throw runtime_error("Не удалось открыть файл для записи");
        }

        file << size << endl;
        for (int i = 0; i < size; i++)
        {
            file << data[i] << endl;
        }

        file.close();
    }

    // Текстовая десериализация: O(n)
    void loadFromTextFile(const string& filename)
    {
        ifstream file(filename);

        if (!file.is_open())
        {
            throw runtime_error("Не удалось открыть файл для чтения");
        }

        clear();
        int fileSize;
        file >> fileSize;
        file.ignore();  // Пропустить символ новой строки

        string line;
        for (int i = 0; i < fileSize; i++)
        {
            if (getline(file, line))
            {
                pushEnd(line);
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
            throw runtime_error("Не удалось открыть файл для записи");
        }

        file.write(reinterpret_cast<const char*>(&size), sizeof(size));

        for (int i = 0; i < size; i++)
        {
            size_t strSize = data[i].size();
            file.write(reinterpret_cast<const char*>(&strSize), sizeof(strSize));
            file.write(data[i].c_str(), strSize);
        }

        file.close();
    }

    // Бинарная десериализация: O(n)
    void loadFromBinaryFile(const string& filename)
    {
        ifstream file(filename, ios::binary);

        if (!file.is_open())
        {
            throw runtime_error("Не удалось открыть файл для чтения");
        }

        clear();
        int fileSize;
        file.read(reinterpret_cast<char*>(&fileSize), sizeof(fileSize));

        for (int i = 0; i < fileSize; i++)
        {
            size_t strSize;
            file.read(reinterpret_cast<char*>(&strSize), sizeof(strSize));

            string element(strSize, '\0');
            file.read(&element[0], strSize);
            pushEnd(element);
        }

        file.close();
    }

    // Оператор доступа по индексу: O(1)
    string& operator[](int index)
    {
        if (index < 0 || index >= size)
        {
            throw out_of_range("Индекс вне диапазона");
        }
        return data[index];
    }

    // Константный оператор доступа по индексу: O(1)
    const string& operator[](int index) const
    {
        if (index < 0 || index >= size)
        {
            throw out_of_range("Индекс вне диапазона");
        }
        return data[index];
    }
};

#endif