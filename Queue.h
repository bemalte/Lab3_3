#ifndef QUEUE_H
#define QUEUE_H

#include <fstream>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

using namespace std;

// Структура узла очереди
struct QueueNode
{
    string data;
    QueueNode* next;

    QueueNode(const string& val) : data(val), next(nullptr)
    {
    }
    QueueNode(const string& val, QueueNode* nextNode) : data(val), next(nextNode)
    {
    }
};

class Queue
{
   private:
    QueueNode* front;
    QueueNode* rear;
    int size;

    // Вспомогательная функция для копирования очереди
    QueueNode* copyQueue(QueueNode* otherFront)
    {
        if (otherFront == nullptr)
        {
            return nullptr;
        }

        QueueNode* newFront = new QueueNode(otherFront->data);
        QueueNode* current = newFront;
        QueueNode* otherCurrent = otherFront->next;

        while (otherCurrent != nullptr)
        {
            current->next = new QueueNode(otherCurrent->data);
            current = current->next;
            otherCurrent = otherCurrent->next;
        }

        return newFront;
    }

    // Вспомогательная функция для поиска конца очереди
    QueueNode* findRear(QueueNode* node)
    {
        if (node == nullptr) return nullptr;

        while (node->next != nullptr)
        {
            node = node->next;
        }
        return node;
    }

    // Вспомогательная функция для очистки очереди
    void clearQueue(QueueNode*& queueFront, QueueNode*& queueRear)
    {
        while (queueFront != nullptr)
        {
            QueueNode* temp = queueFront;
            queueFront = queueFront->next;
            delete temp;
        }
        queueRear = nullptr;
    }

   public:
    // Сложность: O(1)
    Queue() : front(nullptr), rear(nullptr), size(0)
    {
    }

    // Конструктор копирования: O(n)
    Queue(const Queue& other)
    {
        front = copyQueue(other.front);
        rear = findRear(front);
        size = other.size;
    }

    // Оператор присваивания: O(n)
    Queue& operator=(const Queue& other)
    {
        if (this != &other)
        {
            clear();
            front = copyQueue(other.front);
            rear = findRear(front);
            size = other.size;
        }
        return *this;
    }

    // Сложность: O(n)
    ~Queue()
    {
        clear();
    }

    // Сложность: O(1)
    void enqueue(const string& value)
    {
        QueueNode* newNode = new QueueNode(value);

        if (rear == nullptr)
        {
            front = rear = newNode;
        }
        else
        {
            rear->next = newNode;
            rear = newNode;
        }
        size++;
    }

    // Сложность: O(1)
    string dequeue()
    {
        if (isEmpty())
        {
            throw out_of_range("Очередь пуста");
        }

        QueueNode* temp = front;
        string value = front->data;

        if (front == rear)
        {
            front = rear = nullptr;
        }
        else
        {
            front = front->next;
        }

        delete temp;
        size--;
        return value;
    }

    // Сложность: O(1)
    string peek() const
    {
        if (isEmpty())
        {
            throw out_of_range("Очередь пуста");
        }
        return front->data;
    }

    // Сложность: O(1) - проверка указателя на начало
    bool isEmpty() const
    {
        return front == nullptr;
    }

    // Сложность: O(1)
    int getSize() const
    {
        return size;
    }

    // Сложность: O(n)
    void clear()
    {
        clearQueue(front, rear);
        size = 0;
    }

    // Сложность: O(n)
    void print() const
    {
        if (isEmpty())
        {
            cout << "Очередь пуста" << endl;
            return;
        }

        QueueNode* current = front;
        cout << "Начало -> ";

        while (current != nullptr)
        {
            cout << current->data;
            if (current->next != nullptr)
            {
                cout << " -> ";
            }
            current = current->next;
        }
        cout << "  - Конец" << endl;
    }

    // Сложность: O(n)
    void printDetails() const
    {
        if (isEmpty())
        {
            cout << "Очередь пуста" << endl;
            return;
        }

        QueueNode* current = front;
        int position = 0;
        cout << "Подробный вывод очереди:" << endl;
        cout << "Начало:" << endl;

        while (current != nullptr)
        {
            cout << "Позиция: " << position << " | Адрес: " << current << " | Данные: \""
                 << current->data << "\" | Следующий: " << current->next << endl;
            current = current->next;
            position++;
        }
        cout << "Конец" << endl;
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
        QueueNode* current = front;

        while (current != nullptr)
        {
            file << current->data << endl;
            current = current->next;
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
                enqueue(line);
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

        QueueNode* current = front;
        while (current != nullptr)
        {
            size_t strSize = current->data.size();
            file.write(reinterpret_cast<const char*>(&strSize), sizeof(strSize));
            file.write(current->data.c_str(), strSize);
            current = current->next;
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
            enqueue(element);
        }

        file.close();
    }

    // Оператор вывода в поток (для удобства отладки)
    friend ostream& operator<<(ostream& os, const Queue& queue)
    {
        if (queue.isEmpty())
        {
            os << "Queue is empty";
        }
        else
        {
            QueueNode* current = queue.front;
            os << "Front -> ";
            while (current != nullptr)
            {
                os << current->data;
                if (current->next != nullptr)
                {
                    os << " -> ";
                }
                current = current->next;
            }
            os << " <- Rear";
        }
        return os;
    }

    // Потоковый ввод (для удобства тестирования)
    friend istream& operator>>(istream& is, Queue& queue)
    {
        string line;
        if (getline(is, line))
        {
            queue.enqueue(line);
        }
        return is;
    }
};

#endif