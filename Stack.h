#ifndef STACK_H
#define STACK_H

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

// Структура узла стека
struct StackNode
{
    string data;
    StackNode* next;

    StackNode(const string& val) : data(val), next(nullptr)
    {
    }
    StackNode(const string& val, StackNode* nextNode) : data(val), next(nextNode)
    {
    }
};

class Stack
{
   private:
    StackNode* top;
    int size;

    // Вспомогательная функция для копирования стека
    StackNode* copyStack(StackNode* top)
    {
        if (!top) return nullptr;

        StackNode* newTop = new StackNode(top->data);
        StackNode* current = top->next;
        StackNode* newCurrent = newTop;

        while (current)
        {
            StackNode* newNode = new StackNode(current->data);
            newCurrent->next = newNode;

            newCurrent = newNode;
            current = current->next;
        }

        return newTop;
    }

    // Вспомогательная функция для очистки стека
    void clearStack(StackNode*& stackTop)
    {
        while (stackTop != nullptr)
        {
            StackNode* temp = stackTop;
            stackTop = stackTop->next;
            delete temp;
        }
    }

   public:
    // Сложность: O(1)
    Stack() : top(nullptr), size(0)
    {
    }

    // Конструктор копирования: O(n)
    Stack(const Stack& other)
    {
        top = copyStack(other.top);
        size = other.size;
    }

    // Оператор присваивания: O(n)
    Stack& operator=(const Stack& other)
    {
        if (this != &other)
        {
            clear();
            top = copyStack(other.top);
            size = other.size;
        }
        return *this;
    }

    // Сложность: O(n)
    ~Stack()
    {
        clear();
    }

    // Сложность: O(1)
    void push(const string& value)
    {
        StackNode* newNode = new StackNode(value, top);
        top = newNode;
        size++;
    }

    // Сложность: O(1)
    string pop()
    {
        if (isEmpty())
        {
            throw out_of_range("Стек пуст");
        }

        StackNode* temp = top;
        string value = top->data;
        top = top->next;

        delete temp;
        size--;
        return value;
    }

    // Сложность: O(1)
    string peek() const
    {
        if (isEmpty())
        {
            throw out_of_range("Стек пуст");
        }
        return top->data;
    }

    // Сложность: O(1)
    bool isEmpty() const
    {
        return top == nullptr;
    }

    // Сложность: O(1)
    int getSize() const
    {
        return size;
    }

    // Сложность: O(n)
    void clear()
    {
        clearStack(top);
        size = 0;
    }

    // Сложность: O(n)
    void print() const
    {
        if (isEmpty())
        {
            cout << "Стек пуст" << endl;
            return;
        }

        StackNode* current = top;
        cout << "Вершина -> ";

        while (current != nullptr)
        {
            cout << current->data;
            if (current->next != nullptr)
            {
                cout << " | ";
            }
            current = current->next;
        }
        cout << " <- Основание" << endl;
    }

    // Сложность: O(n)
    void printDetails() const
    {
        if (isEmpty())
        {
            cout << "Стек пуст" << endl;
            return;
        }

        StackNode* current = top;
        int position = 0;
        cout << "Подробный вывод стека:" << endl;
        cout << "Вершина:" << endl;

        while (current != nullptr)
        {
            cout << "Позиция: " << position << " | Адрес: " << current << " | Данные: \""
                 << current->data << "\" | Следующий: " << current->next << endl;
            current = current->next;
            position++;
        }
        cout << "Основание" << endl;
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

        // Используем временный стек для сохранения в правильном порядке
        Stack tempStack;
        StackNode* current = top;

        // Копируем элементы во временный стек
        while (current != nullptr)
        {
            tempStack.push(current->data);
            current = current->next;
        }

        // Записываем элементы из временного стека в файл
        while (!tempStack.isEmpty())
        {
            file << tempStack.pop() << endl;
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

        // Временный стек для сохранения правильного порядка
        Stack tempStack;
        string line;

        for (int i = 0; i < fileSize; i++)
        {
            if (getline(file, line))
            {
                tempStack.push(line);
            }
        }

        // Переносим элементы из временного стека в основной
        while (!tempStack.isEmpty())
        {
            push(tempStack.pop());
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

        // Используем временный стек для сохранения в правильном порядке
        Stack tempStack;
        StackNode* current = top;

        // Копируем элементы во временный стек
        while (current != nullptr)
        {
            tempStack.push(current->data);
            current = current->next;
        }

        // Записываем элементы из временного стека в файл
        while (!tempStack.isEmpty())
        {
            string value = tempStack.pop();
            size_t strSize = value.size();
            file.write(reinterpret_cast<const char*>(&strSize), sizeof(strSize));
            file.write(value.c_str(), strSize);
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

        // Временный стек для сохранения правильного порядка
        Stack tempStack;

        for (int i = 0; i < fileSize; i++)
        {
            size_t strSize;
            file.read(reinterpret_cast<char*>(&strSize), sizeof(strSize));

            string element(strSize, '\0');
            file.read(&element[0], strSize);
            tempStack.push(element);
        }

        // Переносим элементы из временного стека в основной
        while (!tempStack.isEmpty())
        {
            push(tempStack.pop());
        }

        file.close();
    }

    // Оператор вывода в поток
    friend ostream& operator<<(ostream& os, const Stack& stack)
    {
        if (stack.isEmpty())
        {
            os << "Stack is empty";
        }
        else
        {
            StackNode* current = stack.top;
            os << "Top -> ";
            while (current != nullptr)
            {
                os << current->data;
                if (current->next != nullptr)
                {
                    os << " | ";
                }
                current = current->next;
            }
            os << " <- Bottom";
        }
        return os;
    }

    // Оператор сравнения (опционально)
    bool operator==(const Stack& other) const
    {
        if (size != other.size)
        {
            return false;
        }

        StackNode* current1 = top;
        StackNode* current2 = other.top;

        while (current1 != nullptr && current2 != nullptr)
        {
            if (current1->data != current2->data)
            {
                return false;
            }
            current1 = current1->next;
            current2 = current2->next;
        }

        return true;
    }

    bool operator!=(const Stack& other) const
    {
        return !(*this == other);
    }

    // Метод для обмена содержимым двух стеков
    void swap(Stack& other)
    {
        using std::swap;
        swap(top, other.top);
        swap(size, other.size);
    }
};

#endif