#ifndef SINGLYLINKEDLIST_H
#define SINGLYLINKEDLIST_H

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

// Структура узла списка
struct Node
{
    string data;
    Node* next;

    Node(const string& val) : data(val), next(nullptr){}
    Node(const string& val, Node* nextNode) : data(val), next(nextNode){}
};

class SinglyLinkedList
{
   private:
    Node* head;
    int size;

    // Вспомогательная рекурсивная функция для вывода в обратном порядке
    void printReverseRecursiveHelper(Node* node) const
    {
        if (node == nullptr) return;
        printReverseRecursiveHelper(node->next);
        cout << node->data;
        if (node != head) cout << " <- ";
    }

    // Вспомогательная функция для копирования списка
    Node* copyList(Node* otherHead)
    {
        if (otherHead == nullptr) return nullptr;

        Node* newHead = new Node(otherHead->data);
        Node* current = newHead;
        Node* otherCurrent = otherHead->next;

        while (otherCurrent != nullptr)
        {
            current->next = new Node(otherCurrent->data);
            current = current->next;
            otherCurrent = otherCurrent->next;
        }

        return newHead;
    }

    // Вспомогательная функция для очистки списка
    void clearList(Node*& listHead)
    {
        while (listHead != nullptr)
        {
            Node* temp = listHead;
            listHead = listHead->next;
            delete temp;
        }
    }

   public:
    // Сложность: O(1)
    SinglyLinkedList() : head(nullptr), size(0)
    {
    }

    // Сложность: O(1)
    SinglyLinkedList(const SinglyLinkedList& other)
    {
        head = copyList(other.head);
        size = other.size;
    }

    // Сложность: O(n)
    SinglyLinkedList& operator=(const SinglyLinkedList& other)
    {
        if (this != &other)
        {
            clear();
            head = copyList(other.head);
            size = other.size;
        }
        return *this;
    }

    // Сложность: O(n) - необходимо удалить все узлы
    ~SinglyLinkedList()
    {
        clear();
    }

    // Сложность: O(1) - вставка в начало
    void pushFront(const string& value)
    {
        Node* newNode = new Node(value, head);
        head = newNode;
        size++;
    }

    // Сложность: O(n)
    void pushBack(const string& value)
    {
        Node* newNode = new Node(value);

        if (head == nullptr)
        {
            head = newNode;
        }
        else
        {
            Node* current = head;
            while (current->next != nullptr)
            {
                current = current->next;
            }
            current->next = newNode;
        }
        size++;
    }

    // Сложность: O(n)
    void pushAfter(int index, const string& value)
    {
        if (index < 0 || index >= size)
        {
            throw out_of_range("Индекс вне диапазона");
        }

        Node* current = head;
        for (int i = 0; i < index; i++)
        {
            current = current->next;
        }

        Node* newNode = new Node(value, current->next);
        current->next = newNode;
        size++;
    }

    // Сложность: O(n)
    void pushBefore(int index, const string& value)
    {
        if (index < 0 || index >= size)
        {
            throw out_of_range("Индекс вне диапазона");
        }

        if (index == 0)
        {
            pushFront(value);
            return;
        }

        Node* current = head;
        for (int i = 0; i < index - 1; i++)
        {
            current = current->next;
        }

        Node* newNode = new Node(value, current->next);
        current->next = newNode;
        size++;
    }

    // Сложность: O(1) - удаление из начала
    void popFront()
    {
        if (head == nullptr)
        {
            throw out_of_range("Список пуст");
        }

        Node* temp = head;
        head = head->next;
        delete temp;
        size--;
    }

    // Сложность: O(n)
    void popBack()
    {
        if (head == nullptr)
        {
            throw out_of_range("Список пуст");
        }

        if (head->next == nullptr)
        {
            delete head;
            head = nullptr;
        }
        else
        {
            Node* current = head;
            while (current->next->next != nullptr)
            {
                current = current->next;
            }
            delete current->next;
            current->next = nullptr;
        }
        size--;
    }

    // Сложность: O(n)
    void popAfter(int index)
    {
        if (index < 0 || index >= size - 1)
        {
            throw out_of_range("Индекс вне диапазона или нет следующего элемента");
        }

        Node* current = head;
        for (int i = 0; i < index; i++)
        {
            current = current->next;
        }

        Node* temp = current->next;
        current->next = temp->next;
        delete temp;
        size--;
    }

    // Сложность: O(n)
    void popAtIndex(int index)
    {
        if (index < 0 || index >= size)
        {
            throw out_of_range("Индекс вне диапазона");
        }

        if (index == 0)
        {
            popFront();
            return;
        }

        Node* current = head;
        for (int i = 0; i < index - 1; i++)
        {
            current = current->next;
        }

        Node* temp = current->next;
        current->next = temp->next;
        delete temp;
        size--;
    }

    // Сложность: O(n)
    void popBefore(int index)
    {
        if (index < 1 || index >= size)
        {
            throw out_of_range("Индекс вне диапазона или нет предыдущего элемента");
        }

        if (index == 1)
        {
            popFront();
            return;
        }

        Node* current = head;
        for (int i = 0; i < index - 2; i++)
        {
            current = current->next;
        }

        Node* temp = current->next;
        current->next = temp->next;
        delete temp;
        size--;
    }

    // Сложность: O(n)
    void removeByValue(const string& value)
    {
        if (head == nullptr) return;

        // Удаляем элементы с начала списка
        while (head != nullptr && head->data == value)
        {
            popFront();
        }

        if (head == nullptr) return;

        // Удаляем элементы в середине списка
        Node* current = head;
        while (current->next != nullptr)
        {
            if (current->next->data == value)
            {
                Node* temp = current->next;
                current->next = temp->next;
                delete temp;
                size--;
            }
            else
            {
                current = current->next;
            }
        }
    }

    // Сложность: O(n)
    vector<int> findValue(const string& value) const
    {
        vector<int> indices;
        Node* current = head;
        int index = 0;

        while (current != nullptr)
        {
            if (current->data == value)
            {
                indices.push_back(index);
            }
            current = current->next;
            index++;
        }

        return indices;
    }

    // Сложность: O(n)
    string findByIndex(int index) const
    {
        if (index < 0 || index >= size)
        {
            throw out_of_range("Индекс вне диапазона");
        }

        Node* current = head;
        for (int i = 0; i < index; i++)
        {
            current = current->next;
        }

        return current->data;
    }

    // Сложность: O(n)
    void printForward() const
    {
        Node* current = head;
        cout << "[";
        while (current != nullptr)
        {
            cout << current->data;
            if (current->next != nullptr)
            {
                cout << " -> ";
            }
            current = current->next;
        }
        cout << "]" << endl;
    }

    // Сложность: O(n)
    void printReverse() const
    {
        cout << "[";
        printReverseRecursiveHelper(head);
        cout << "]" << endl;
    }

    // Сложность: O(n)
    void printDetails() const
    {
        Node* current = head;
        int index = 0;
        cout << "Подробный вывод списка:" << endl;

        while (current != nullptr)
        {
            cout << "Индекс: " << index << " | Адрес: " << current << " | Данные: \""
                 << current->data << "\" | Следующий: " << current->next << endl;
            current = current->next;
            index++;
        }

        if (size == 0)
        {
            cout << "Список пуст" << endl;
        }
    }

    // Сложность: O(1)
    int getSize() const
    {
        return size;
    }

    // Сложность: O(n)
    void clear()
    {
        clearList(head);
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
        Node* current = head;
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
                pushBack(line);
            }
        }

        file.close();
    }

    // Бинарная сериализация с преобразованием строк в числа: O(n)
    void saveToBinaryFile(const string& filename) const
    {
        ofstream file(filename, ios::binary | ios::trunc);

        if (!file.is_open())
        {
            throw runtime_error("Не удалось открыть файл для записи");
        }

        // Сохраняем размер списка
        file.write(reinterpret_cast<const char*>(&size), sizeof(size));

        Node* current = head;
        while (current != nullptr)
        {
            // Пытаемся преобразовать строку в число
            int numValue;
            try
            {
                numValue = stoi(current->data);
            }
            catch (...)
            {
                // Если не число, сохраняем как 0
                numValue = 0;
            }

            // Сохраняем как число (4 байта)
            file.write(reinterpret_cast<const char*>(&numValue), sizeof(int));

            current = current->next;
        }

        file.close();
    }

    // Бинарная десериализация с преобразованием чисел в строки: O(n)
    void loadFromBinaryFile(const string& filename)
    {
        ifstream file(filename, ios::binary);

        if (!file.is_open())
        {
            throw runtime_error("Не удалось открыть файл для чтения");
        }

        clear();

        // Читаем размер списка
        int fileSize;
        file.read(reinterpret_cast<char*>(&fileSize), sizeof(fileSize));

        for (int i = 0; i < fileSize; i++)
        {
            // Читаем число
            int numValue;
            file.read(reinterpret_cast<char*>(&numValue), sizeof(int));

            // Преобразуем число в строку
            pushBack(to_string(numValue));
        }

        file.close();
    }

    // Проверка на пустоту: O(1)
    bool isEmpty() const
    {
        return size == 0;
    }

    // Получение первого элемента: O(1)
    string getFront() const
    {
        if (head == nullptr)
        {
            throw out_of_range("Список пуст");
        }
        return head->data;
    }

    // Получение последнего элемента: O(n)
    string getBack() const
    {
        if (head == nullptr)
        {
            throw out_of_range("Список пуст");
        }

        Node* current = head;
        while (current->next != nullptr)
        {
            current = current->next;
        }

        return current->data;
    }
};

#endif