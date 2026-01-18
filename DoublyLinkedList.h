#ifndef DOUBLYLINKEDLIST_H
#define DOUBLYLINKEDLIST_H

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

// Структура узла двусвязного списка
struct DNode
{
    string data;
    DNode* prev;
    DNode* next;

    DNode(const string& val) : data(val), prev(nullptr), next(nullptr){}
    DNode(const string& val, DNode* prevNode, DNode* nextNode)
        : data(val), prev(prevNode), next(nextNode){}
};

class DoublyLinkedList
{
   private:
    DNode* head;
    DNode* tail;
    int size;

    // Вспомогательная функция для копирования списка
    DNode* copyList(DNode* head)
    {
        if (!head) return nullptr;

        DNode* newHead = new DNode(head->data);
        DNode* current = head->next;
        DNode* newCurrent = newHead;

        while (current)
        {
            DNode* newNode = new DNode(current->data);
            newCurrent->next = newNode;
            newNode->prev = newCurrent;

            newCurrent = newNode;
            current = current->next;
        }

        return newHead;
    }

    // Вспомогательная функция для поиска хвоста
    DNode* findTail(DNode* node)
    {
        if (node == nullptr) return nullptr;

        while (node->next != nullptr)
        {
            node = node->next;
        }
        return node;
    }

    // Вспомогательная функция для очистки списка
    void clearList(DNode*& listHead, DNode*& listTail)
    {
        while (listHead != nullptr)
        {
            DNode* temp = listHead;
            listHead = listHead->next;
            delete temp;
        }
        listTail = nullptr;
    }

    // Вспомогательная функция для получения узла по индексу
    DNode* getNodeAtIndex(int index) const
    {
        if (index < 0 || index >= size)
        {
            return nullptr;
        }

        DNode* current = head;
        for (int i = 0; i < index; i++)
        {
            current = current->next;
        }
        return current;
    }

   public:
    // Сложность: O(1)
    DoublyLinkedList() : head(nullptr), tail(nullptr), size(0)
    {
    }

    // Конструктор копирования: O(n)
    DoublyLinkedList(const DoublyLinkedList& other)
    {
        head = copyList(other.head);
        tail = findTail(head);
        size = other.size;
    }

    // Оператор присваивания: O(n)
    DoublyLinkedList& operator=(const DoublyLinkedList& other)
    {
        if (this != &other)
        {
            clear();
            head = copyList(other.head);
            tail = findTail(head);
            size = other.size;
        }
        return *this;
    }

    // Сложность: O(n)
    ~DoublyLinkedList()
    {
        clear();
    }

    // Сложность: O(1)
    void pushFront(const string& value)
    {
        DNode* newNode = new DNode(value, nullptr, head);

        if (head != nullptr)
        {
            head->prev = newNode;
        }

        head = newNode;

        if (tail == nullptr)
        {
            tail = newNode;
        }

        size++;
    }

    // Сложность: O(1)
    void pushBack(const string& value)
    {
        DNode* newNode = new DNode(value, tail, nullptr);

        if (tail != nullptr)
        {
            tail->next = newNode;
        }

        tail = newNode;

        if (head == nullptr)
        {
            head = newNode;
        }

        size++;
    }

    // Сложность: O(n)
    void pushBefore(int index, const string& value)
    {
        if (index < 0 || index > size)
        {
            throw out_of_range("Индекс вне диапазона");
        }

        if (index == 0)
        {
            pushFront(value);
            return;
        }

        if (index == size)
        {
            pushBack(value);
            return;
        }

        DNode* current = getNodeAtIndex(index);
        if (current == nullptr)
        {
            throw out_of_range("Индекс вне диапазона");
        }

        DNode* newNode = new DNode(value, current->prev, current);
        current->prev->next = newNode;
        current->prev = newNode;

        size++;
    }

    // Сложность: O(n)
    void pushAfter(int index, const string& value)
    {
        if (index < -1 || index >= size)
        {
            throw out_of_range("Индекс вне диапазона");
        }

        if (index == -1)
        {  // Вставка перед первым элементом
            pushFront(value);
            return;
        }

        if (index == size - 1)
        {
            pushBack(value);
            return;
        }

        DNode* current = getNodeAtIndex(index);
        if (current == nullptr)
        {
            throw out_of_range("Индекс вне диапазона");
        }

        DNode* newNode = new DNode(value, current, current->next);

        if (current->next != nullptr)
        {
            current->next->prev = newNode;
        }

        current->next = newNode;

        if (current == tail)
        {
            tail = newNode;
        }

        size++;
    }

    // Сложность: O(1)
    void popFront()
    {
        if (head == nullptr)
        {
            throw out_of_range("Список пуст");
        }

        DNode* temp = head;

        if (head == tail)
        {
            head = tail = nullptr;
        }
        else
        {
            head = head->next;
            head->prev = nullptr;
        }

        delete temp;
        size--;
    }

    // Сложность: O(1)
    void popBack()
    {
        if (tail == nullptr)
        {
            throw out_of_range("Список пуст");
        }

        DNode* temp = tail;

        if (head == tail)
        {
            head = tail = nullptr;
        }
        else
        {
            tail = tail->prev;
            tail->next = nullptr;
        }

        delete temp;
        size--;
    }

    // Сложность: O(n)
    void popBefore(int index)
    {
        if (index <= 0 || index >= size)
        {
            throw out_of_range("Невозможно удалить элемент перед указанным индексом");
        }

        DNode* current = getNodeAtIndex(index);
        if (current == nullptr || current->prev == nullptr)
        {
            throw out_of_range("Элемент перед указанным индексом не существует");
        }

        DNode* temp = current->prev;

        if (temp == head)
        {
            popFront();
        }
        else
        {
            temp->prev->next = current;
            current->prev = temp->prev;
            delete temp;
            size--;
        }
    }

    // Сложность: O(n)
    void popAfter(int index)
    {
        if (index < 0 || index >= size - 1)
        {
            throw out_of_range("Невозможно удалить элемент после указанного индекса");
        }

        DNode* current = getNodeAtIndex(index);
        if (current == nullptr || current->next == nullptr)
        {
            throw out_of_range("Элемент после указанного индекса не существует");
        }

        DNode* temp = current->next;

        if (temp == tail)
        {
            popBack();
        }
        else
        {
            current->next = temp->next;
            temp->next->prev = current;
            delete temp;
            size--;
        }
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

        if (index == size - 1)
        {
            popBack();
            return;
        }

        DNode* current = getNodeAtIndex(index);
        if (current == nullptr)
        {
            throw out_of_range("Индекс вне диапазона");
        }

        current->prev->next = current->next;
        current->next->prev = current->prev;
        delete current;
        size--;
    }

    // Сложность: O(n)
    void removeByValue(const string& value)
    {
        DNode* current = head;

        while (current != nullptr)
        {
            if (current->data == value)
            {
                DNode* temp = current;

                if (current == head)
                {
                    popFront();
                    current = head;
                }
                else if (current == tail)
                {
                    popBack();
                    current = nullptr;
                }
                else
                {
                    current->prev->next = current->next;
                    current->next->prev = current->prev;
                    current = current->next;
                    delete temp;
                    size--;
                }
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
        DNode* current = head;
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

        DNode* current = getNodeAtIndex(index);
        if (current == nullptr)
        {
            throw out_of_range("Индекс вне диапазона");
        }

        return current->data;
    }

    // Сложность: O(n)
    void printForward() const
    {
        DNode* current = head;
        cout << "[";
        while (current != nullptr)
        {
            cout << current->data;
            if (current->next != nullptr)
            {
                cout << " <-> ";
            }
            current = current->next;
        }
        cout << "]" << endl;
    }

    // Сложность: O(n)
    void printBackward() const
    {
        DNode* current = tail;
        cout << "[";
        while (current != nullptr)
        {
            cout << current->data;
            if (current->prev != nullptr)
            {
                cout << " <-> ";
            }
            current = current->prev;
        }
        cout << "]" << endl;
    }

    // Сложность: O(n)
    void printDetails() const
    {
        DNode* current = head;
        int index = 0;
        cout << "Подробный вывод двусвязного списка:" << endl;

        while (current != nullptr)
        {
            cout << "Индекс: " << index << " | Адрес: " << current << " | Данные: \""
                 << current->data << "\" | Предыдущий: " << current->prev
                 << " | Следующий: " << current->next << endl;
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

    // Сложность: O(1)
    bool isEmpty() const
    {
        return size == 0;
    }

    // Сложность: O(1)
    string getFront() const
    {
        if (head == nullptr)
        {
            throw out_of_range("Список пуст");
        }
        return head->data;
    }

    // Сложность: O(1)
    string getBack() const
    {
        if (tail == nullptr)
        {
            throw out_of_range("Список пуст");
        }
        return tail->data;
    }

    // Сложность: O(n)
    void clear()
    {
        clearList(head, tail);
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
        DNode* current = head;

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

    // Бинарная сериализация: O(n)
    void saveToBinaryFile(const string& filename) const
    {
        ofstream file(filename, ios::binary);

        if (!file.is_open())
        {
            throw runtime_error("Не удалось открыть файл для записи");
        }

        file.write(reinterpret_cast<const char*>(&size), sizeof(size));

        DNode* current = head;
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
            pushBack(element);
        }

        file.close();
    }
};

#endif