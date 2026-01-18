#include <algorithm>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "Array.h"
#include "DoublyLinkedList.h"
#include "Queue.h"
#include "SinglyLinkedList.h"
#include "Stack.h"
#include "hash.h"
#include "tree.h"

using namespace std;

// Функция для вывода справки
void printHelp()
{
    cout << "\n=== ARRAY COMMANDS ===" << endl;
    cout << "MPUSH_T <значение> - Добавить элемент в конец" << endl;
    cout << "MPUSH_ID <индекс> <значение> - Добавить элемент по индексу" << endl;
    cout << "MPOP_ID <индекс> - Удалить элемент по индексу" << endl;
    cout << "MGET <индекс> - Получить элемент по индексу" << endl;
    cout << "MREP <индекс> <значение> - Заменить элемент по индексу" << endl;
    cout << "MPRINT - Вывести массив" << endl;
    cout << "MSIZE - Размер массива" << endl;
    cout << "MREAD_TXT <имя_файла> - Чтение из текстового файла" << endl;
    cout << "MWRITE_TXT <имя_файла> - Запись в текстовый файл" << endl;
    cout << "MREAD_BIN <имя_файла> - Чтение из бинарного файла" << endl;
    cout << "MWRITE_BIN <имя_файла> - Запись в бинарный файл" << endl;
    cout << "MCLEAR - Очистить массив" << endl;

    cout << "\n=== SINGLY LINKED LIST COMMANDS ===" << endl;
    cout << "LPUSH_FRONT <значение> - вставка в начало списка" << endl;
    cout << "LPUSH_BACK <значение> - вставка в конец списка" << endl;
    cout << "LPUSH_AFTER <индекс> <значение> - вставка после индекса" << endl;
    cout << "LPUSH_BEFORE <индекс> <значение> - вставка перед индексом" << endl;
    cout << "LPOP_FRONT - удалить с начала" << endl;
    cout << "LPOP_BACK - удалить с конца" << endl;
    cout << "LPOP_AFTER <индекс> - удалить после индекса" << endl;
    cout << "LPOP_BEFORE <индекс> - удалить перед индексом" << endl;
    cout << "LPOP_INDEX <индекс> - удалить по индексу" << endl;
    cout << "LREMOVE_VALUE <значение> - удалить по значению" << endl;
    cout << "LFIND_VALUE <значение> - поиск по значению" << endl;
    cout << "LFIND_INDEX <индекс> - поиск по индексу" << endl;
    cout << "LPRINT_FORWARD - Вывод списка в прямом порядке" << endl;
    cout << "LPRINT_REVERSE - Вывод списка в обратном порядке" << endl;
    cout << "LPRINT_DETAILS - Подробный вывод списка с адресами" << endl;
    cout << "LSIZE - размер списка" << endl;
    cout << "LREAD_TXT <имя_файла> - чтение из текстового файла" << endl;
    cout << "LWRITE_TXT <имя_файла> - запись в текстовый файл" << endl;
    cout << "LREAD_BIN <имя_файла> - чтение из бинарного файла" << endl;
    cout << "LWRITE_BIN <имя_файла> - запись в бинарный файл" << endl;
    cout << "LCLEAR - очистить список" << endl;

    cout << "\n=== DOUBLY LINKED LIST COMMANDS ===" << endl;
    cout << "DPUSH_FRONT <значение> - вставка в начало" << endl;
    cout << "DPUSH_BACK <значение> - вставка в конец" << endl;
    cout << "DPUSH_BEFORE <индекс> <значение> - вставка перед индексом" << endl;
    cout << "DPUSH_AFTER <индекс> <значение> - вставка после индекса" << endl;
    cout << "DPOP_FRONT - удалить с начала" << endl;
    cout << "DPOP_BACK - удалить с конца" << endl;
    cout << "DPOP_BEFORE <индекс> - удалить перед индексом" << endl;
    cout << "DPOP_AFTER <индекс> - удалить после индекса" << endl;
    cout << "DPOP_INDEX <индекс> - удалить по индексу" << endl;
    cout << "DREMOVE_VALUE <значение> - удалить по значению" << endl;
    cout << "DFIND_VALUE <значение> - поиск по значению" << endl;
    cout << "DFIND_INDEX <индекс> - поиск по индексу" << endl;
    cout << "DPRINT_FORWARD - вывод в прямом порядке" << endl;
    cout << "DPRINT_BACKWARD - вывод в обратном порядке" << endl;
    cout << "DPRINT_DETAILS - подробный вывод с адресами" << endl;
    cout << "DSIZE - размер списка" << endl;
    cout << "DREAD_TXT <имя_файла> - чтение из текстового файла" << endl;
    cout << "DWRITE_TXT <имя_файла> - запись в текстовый файл" << endl;
    cout << "DREAD_BIN <имя_файла> - чтение из бинарного файла" << endl;
    cout << "DWRITE_BIN <имя_файла> - запись в бинарный файл" << endl;
    cout << "DCLEAR - очистить список" << endl;

    cout << "\n=== STACK COMMANDS ===" << endl;
    cout << "SPUSH <значение> - добавление элемента в стек" << endl;
    cout << "SPOP - удаление элемента из стека" << endl;
    cout << "SPRINT - вывод стека" << endl;
    cout << "SPRINT_DETAILS - подробный вывод стека с адресами" << endl;
    cout << "SSIZE - размер стека" << endl;
    cout << "SREAD_TXT <имя_файла> - чтение из текстового файла" << endl;
    cout << "SWRITE_TXT <имя_файла> - запись в текстовый файл" << endl;
    cout << "SREAD_BIN <имя_файла> - чтение из бинарного файла" << endl;
    cout << "SWRITE_BIN <имя_файла> - запись в бинарный файл" << endl;
    cout << "SCLEAR - очистить стек" << endl;

    cout << "\n=== QUEUE COMMANDS ===" << endl;
    cout << "QPUSH <значение> - добавление элемента в очередь" << endl;
    cout << "QPOP - удаление элемента из очереди" << endl;
    cout << "QPRINT - вывод очереди" << endl;
    cout << "QPRINT_DETAILS - подробный вывод очереди с адресами" << endl;
    cout << "QSIZE - размер очереди" << endl;
    cout << "QREAD_TXT <имя_файла> - чтение из текстового файла" << endl;
    cout << "QWRITE_TXT <имя_файла> - запись в текстовый файл" << endl;
    cout << "QREAD_BIN <имя_файла> - чтение из бинарного файла" << endl;
    cout << "QWRITE_BIN <имя_файла> - запись в бинарный файл" << endl;
    cout << "QCLEAR - очистить очередь" << endl;

    cout << "\n=== BINARY SEARCH TREE COMMANDS ===" << endl;
    cout << "TINSERT <значение> - добавление элемента в дерево" << endl;
    cout << "TSEARCH <значение> - поиск элемента в дереве" << endl;
    cout << "TREMOVE <значение> - удаление элемента из дерева" << endl;
    cout << "TPRINT - вывод дерева (графический вид)" << endl;
    cout << "TPRINT_DETAILS - подробный вывод дерева с адресами" << endl;
    cout << "TSIZE - размер дерева" << endl;
    cout << "TREAD_TXT <имя_файла> - чтение из текстового файла" << endl;
    cout << "TWRITE_TXT <имя_файла> - запись в текстовый файл" << endl;
    cout << "TREAD_BIN <имя_файла> - чтение из бинарного файла" << endl;
    cout << "TWRITE_BIN <имя_файла> - запись в бинарный файл" << endl;
    cout << "TCLEAR - очистить дерево" << endl;

    cout << "\n=== HASH TABLE COMMANDS ===" << endl;
    cout << "HINSERT <ключ> <значение> - добавление элемента в хеш-таблицу" << endl;
    cout << "HSEARCH <ключ> - поиск элемента в хеш-таблице" << endl;
    cout << "HREMOVE <ключ> - удаление элемента из хеш-таблицы" << endl;
    cout << "HPRINT - вывод хеш-таблицы" << endl;
    cout << "HSIZE - размер хеш-таблицы" << endl;
    cout << "HREAD_TXT <имя_файла> - чтение из текстового файла" << endl;
    cout << "HWRITE_TXT <имя_файла> - запись в текстовый файл" << endl;
    cout << "HREAD_BIN <имя_файла> - чтение из бинарного файла" << endl;
    cout << "HWRITE_BIN <имя_файла> - запись в бинарный файл" << endl;
    cout << "HCLEAR - очистить хеш-таблицу" << endl;

    cout << "\n=== GENERAL COMMANDS ===" << endl;
    cout << "HELP - Справка по командам" << endl;
    cout << "EXIT - Выход" << endl;
}

int main()
{
    // Инициализация структур данных
    Array array;
    SinglyLinkedList sList;
    DoublyLinkedList dList;
    Stack stack;
    Queue queue;
    BinarySearchTree tree;
    DoubleHashTable hashTable;

    cout << "Добро пожаловать в систему управления структурами данных!" << endl;
    cout << "Для просмотра доступных команд введите HELP" << endl;
    cout << "Для выхода введите EXIT" << endl;

    string command;
    while (true)
    {
        cout << "\n> ";
        getline(cin, command);

        if (command.empty()) continue;

        // Преобразование команды в верхний регистр
        string cmdUpper = command;
        transform(cmdUpper.begin(), cmdUpper.end(), cmdUpper.begin(), ::toupper);

        stringstream ss(command);
        string cmd;
        ss >> cmd;

        transform(cmd.begin(), cmd.end(), cmd.begin(), ::toupper);

        if (cmd == "EXIT")
        {
            cout << "Выход из программы..." << endl;
            break;
        }
        else if (cmd == "HELP")
        {
            printHelp();
        }

        // команды массива
        else if (cmd == "MPUSH_T")
        {
            string value;
            getline(ss, value);
            if (!value.empty() && value[0] == ' ') value = value.substr(1);
            if (!value.empty())
            {
                array.pushEnd(value);
                cout << "Элемент добавлен в массив" << endl;
            }
            else
            {
                cout << "Ошибка: укажите значение" << endl;
            }
        }
        else if (cmd == "MPUSH_ID")
        {
            int index;
            string value;
            if (ss >> index)
            {
                getline(ss, value);
                if (!value.empty() && value[0] == ' ') value = value.substr(1);
                if (!value.empty())
                {
                    try
                    {
                        array.push(index, value);
                        cout << "Элемент добавлен в массив по индексу " << index << endl;
                    }
                    catch (const exception& e)
                    {
                        cout << "Ошибка: " << e.what() << endl;
                    }
                }
                else
                {
                    cout << "Ошибка: укажите значение" << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите индекс и значение" << endl;
            }
        }
        else if (cmd == "MPOP_ID")
        {
            int index;
            if (ss >> index)
            {
                try
                {
                    array.pop(index);
                    cout << "Элемент удален из массива по индексу " << index << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите индекс" << endl;
            }
        }
        else if (cmd == "MGET")
        {
            int index;
            if (ss >> index)
            {
                try
                {
                    string value = array.get(index);
                    cout << "Элемент по индексу " << index << ": " << value << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите индекс" << endl;
            }
        }
        else if (cmd == "MREP")
        {
            int index;
            string value;
            if (ss >> index)
            {
                getline(ss, value);
                if (!value.empty() && value[0] == ' ') value = value.substr(1);
                if (!value.empty())
                {
                    try
                    {
                        array.replace(index, value);
                        cout << "Элемент по индексу " << index << " заменен" << endl;
                    }
                    catch (const exception& e)
                    {
                        cout << "Ошибка: " << e.what() << endl;
                    }
                }
                else
                {
                    cout << "Ошибка: укажите значение" << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите индекс и значение" << endl;
            }
        }
        else if (cmd == "MPRINT")
        {
            array.display();
        }
        else if (cmd == "MSIZE")
        {
            cout << "Размер массива: " << array.length() << endl;
            cout << "Емкость массива: " << array.getCapacity() << endl;
        }
        else if (cmd == "MREAD_TXT")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    array.loadFromTextFile(filename);
                    cout << "Массив загружен из текстового файла " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "MWRITE_TXT")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    array.saveToTextFile(filename);
                    cout << "Массив сохранен в текстовый файл " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "MREAD_BIN")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    array.loadFromBinaryFile(filename);
                    cout << "Массив загружен из бинарного файла " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "MWRITE_BIN")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    array.saveToBinaryFile(filename);
                    cout << "Массив сохранен в бинарный файл " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "MCLEAR")
        {
            array.clear();
            cout << "Массив очищен" << endl;
        }

        // команды односвязного списка
        else if (cmd == "LPUSH_FRONT")
        {
            string value;
            getline(ss, value);
            if (!value.empty() && value[0] == ' ') value = value.substr(1);
            if (!value.empty())
            {
                sList.pushFront(value);
                cout << "Элемент добавлен в начало списка" << endl;
            }
            else
            {
                cout << "Ошибка: укажите значение" << endl;
            }
        }
        else if (cmd == "LPUSH_BACK")
        {
            string value;
            getline(ss, value);
            if (!value.empty() && value[0] == ' ') value = value.substr(1);
            if (!value.empty())
            {
                sList.pushBack(value);
                cout << "Элемент добавлен в конец списка" << endl;
            }
            else
            {
                cout << "Ошибка: укажите значение" << endl;
            }
        }
        else if (cmd == "LPUSH_AFTER")
        {
            int index;
            string value;
            if (ss >> index)
            {
                getline(ss, value);
                if (!value.empty() && value[0] == ' ') value = value.substr(1);
                if (!value.empty())
                {
                    try
                    {
                        sList.pushAfter(index, value);
                        cout << "Элемент добавлен после индекса " << index << endl;
                    }
                    catch (const exception& e)
                    {
                        cout << "Ошибка: " << e.what() << endl;
                    }
                }
                else
                {
                    cout << "Ошибка: укажите значение" << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите индекс и значение" << endl;
            }
        }
        else if (cmd == "LPUSH_BEFORE")
        {
            int index;
            string value;
            if (ss >> index)
            {
                getline(ss, value);
                if (!value.empty() && value[0] == ' ') value = value.substr(1);
                if (!value.empty())
                {
                    try
                    {
                        sList.pushBefore(index, value);
                        cout << "Элемент добавлен перед индексом " << index << endl;
                    }
                    catch (const exception& e)
                    {
                        cout << "Ошибка: " << e.what() << endl;
                    }
                }
                else
                {
                    cout << "Ошибка: укажите значение" << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите индекс и значение" << endl;
            }
        }
        else if (cmd == "LPOP_FRONT")
        {
            try
            {
                sList.popFront();
                cout << "Элемент удален из начала списка" << endl;
            }
            catch (const exception& e)
            {
                cout << "Ошибка: " << e.what() << endl;
            }
        }
        else if (cmd == "LPOP_BACK")
        {
            try
            {
                sList.popBack();
                cout << "Элемент удален с конца списка" << endl;
            }
            catch (const exception& e)
            {
                cout << "Ошибка: " << e.what() << endl;
            }
        }
        else if (cmd == "LPOP_AFTER")
        {
            int index;
            if (ss >> index)
            {
                try
                {
                    sList.popAfter(index);
                    cout << "Элемент удален после индекса " << index << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите индекс" << endl;
            }
        }
        else if (cmd == "LPOP_BEFORE")
        {
            int index;
            if (ss >> index)
            {
                try
                {
                    sList.popBefore(index);
                    cout << "Элемент удален перед индексом " << index << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите индекс" << endl;
            }
        }
        else if (cmd == "LPOP_INDEX")
        {
            int index;
            if (ss >> index)
            {
                try
                {
                    sList.popAtIndex(index);
                    cout << "Элемент удален по индексу " << index << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите индекс" << endl;
            }
        }
        else if (cmd == "LREMOVE_VALUE")
        {
            string value;
            getline(ss, value);
            if (!value.empty() && value[0] == ' ') value = value.substr(1);
            if (!value.empty())
            {
                sList.removeByValue(value);
                cout << "Элементы со значением \"" << value << "\" удалены" << endl;
            }
            else
            {
                cout << "Ошибка: укажите значение" << endl;
            }
        }
        else if (cmd == "LFIND_VALUE")
        {
            string value;
            getline(ss, value);
            if (!value.empty() && value[0] == ' ') value = value.substr(1);
            if (!value.empty())
            {
                vector<int> indices = sList.findValue(value);
                if (!indices.empty())
                {
                    cout << "Элемент \"" << value << "\" найден по индексам: ";
                    for (size_t i = 0; i < indices.size(); i++)
                    {
                        cout << indices[i];
                        if (i < indices.size() - 1) cout << ", ";
                    }
                    cout << endl;
                }
                else
                {
                    cout << "Элемент \"" << value << "\" не найден" << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите значение" << endl;
            }
        }
        else if (cmd == "LFIND_INDEX")
        {
            int index;
            if (ss >> index)
            {
                try
                {
                    string value = sList.findByIndex(index);
                    cout << "Элемент по индексу " << index << ": \"" << value << "\"" << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите индекс" << endl;
            }
        }
        else if (cmd == "LPRINT_FORWARD")
        {
            sList.printForward();
        }
        else if (cmd == "LPRINT_REVERSE")
        {
            sList.printReverse();
        }
        else if (cmd == "LPRINT_DETAILS")
        {
            sList.printDetails();
        }
        else if (cmd == "LSIZE")
        {
            cout << "Размер списка: " << sList.getSize() << endl;
        }
        else if (cmd == "LREAD_TXT")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    sList.loadFromTextFile(filename);
                    cout << "Список загружен из текстового файла " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "LWRITE_TXT")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    sList.saveToTextFile(filename);
                    cout << "Список сохранен в текстовый файл " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "LREAD_BIN")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    sList.loadFromBinaryFile(filename);
                    cout << "Список загружен из бинарного файла " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "LWRITE_BIN")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    sList.saveToBinaryFile(filename);
                    cout << "Список сохранен в бинарный файл " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "LCLEAR")
        {
            sList.clear();
            cout << "Список очищен" << endl;
        }

        // команды двусвязного списка
        else if (cmd == "DPUSH_FRONT")
        {
            string value;
            getline(ss, value);
            if (!value.empty() && value[0] == ' ') value = value.substr(1);
            if (!value.empty())
            {
                dList.pushFront(value);
                cout << "Элемент добавлен в начало двусвязного списка" << endl;
            }
            else
            {
                cout << "Ошибка: укажите значение" << endl;
            }
        }
        else if (cmd == "DPUSH_BACK")
        {
            string value;
            getline(ss, value);
            if (!value.empty() && value[0] == ' ') value = value.substr(1);
            if (!value.empty())
            {
                dList.pushBack(value);
                cout << "Элемент добавлен в конец двусвязного списка" << endl;
            }
            else
            {
                cout << "Ошибка: укажите значение" << endl;
            }
        }
        else if (cmd == "DPUSH_BEFORE")
        {
            int index;
            string value;
            if (ss >> index)
            {
                getline(ss, value);
                if (!value.empty() && value[0] == ' ') value = value.substr(1);
                if (!value.empty())
                {
                    try
                    {
                        dList.pushBefore(index, value);
                        cout << "Элемент добавлен перед индексом " << index << endl;
                    }
                    catch (const exception& e)
                    {
                        cout << "Ошибка: " << e.what() << endl;
                    }
                }
                else
                {
                    cout << "Ошибка: укажите значение" << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите индекс и значение" << endl;
            }
        }
        else if (cmd == "DPUSH_AFTER")
        {
            int index;
            string value;
            if (ss >> index)
            {
                getline(ss, value);
                if (!value.empty() && value[0] == ' ') value = value.substr(1);
                if (!value.empty())
                {
                    try
                    {
                        dList.pushAfter(index, value);
                        cout << "Элемент добавлен после индекса " << index << endl;
                    }
                    catch (const exception& e)
                    {
                        cout << "Ошибка: " << e.what() << endl;
                    }
                }
                else
                {
                    cout << "Ошибка: укажите значение" << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите индекс и значение" << endl;
            }
        }
        else if (cmd == "DPOP_FRONT")
        {
            try
            {
                dList.popFront();
                cout << "Элемент удален из начала двусвязного списка" << endl;
            }
            catch (const exception& e)
            {
                cout << "Ошибка: " << e.what() << endl;
            }
        }
        else if (cmd == "DPOP_BACK")
        {
            try
            {
                dList.popBack();
                cout << "Элемент удален с конца двусвязного списка" << endl;
            }
            catch (const exception& e)
            {
                cout << "Ошибка: " << e.what() << endl;
            }
        }
        else if (cmd == "DPOP_BEFORE")
        {
            int index;
            if (ss >> index)
            {
                try
                {
                    dList.popBefore(index);
                    cout << "Элемент удален перед индексом " << index << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите индекс" << endl;
            }
        }
        else if (cmd == "DPOP_AFTER")
        {
            int index;
            if (ss >> index)
            {
                try
                {
                    dList.popAfter(index);
                    cout << "Элемент удален после индекса " << index << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите индекс" << endl;
            }
        }
        else if (cmd == "DPOP_INDEX")
        {
            int index;
            if (ss >> index)
            {
                try
                {
                    dList.popAtIndex(index);
                    cout << "Элемент удален по индексу " << index << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите индекс" << endl;
            }
        }
        else if (cmd == "DREMOVE_VALUE")
        {
            string value;
            getline(ss, value);
            if (!value.empty() && value[0] == ' ') value = value.substr(1);
            if (!value.empty())
            {
                dList.removeByValue(value);
                cout << "Элементы со значением \"" << value << "\" удалены" << endl;
            }
            else
            {
                cout << "Ошибка: укажите значение" << endl;
            }
        }
        else if (cmd == "DFIND_VALUE")
        {
            string value;
            getline(ss, value);
            if (!value.empty() && value[0] == ' ') value = value.substr(1);
            if (!value.empty())
            {
                vector<int> indices = dList.findValue(value);
                if (!indices.empty())
                {
                    cout << "Элемент \"" << value << "\" найден по индексам: ";
                    for (size_t i = 0; i < indices.size(); i++)
                    {
                        cout << indices[i];
                        if (i < indices.size() - 1) cout << ", ";
                    }
                    cout << endl;
                }
                else
                {
                    cout << "Элемент \"" << value << "\" не найден" << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите значение" << endl;
            }
        }
        else if (cmd == "DFIND_INDEX")
        {
            int index;
            if (ss >> index)
            {
                try
                {
                    string value = dList.findByIndex(index);
                    cout << "Элемент по индексу " << index << ": \"" << value << "\"" << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите индекс" << endl;
            }
        }
        else if (cmd == "DPRINT_FORWARD")
        {
            dList.printForward();
        }
        else if (cmd == "DPRINT_BACKWARD")
        {
            dList.printBackward();
        }
        else if (cmd == "DPRINT_DETAILS")
        {
            dList.printDetails();
        }
        else if (cmd == "DSIZE")
        {
            cout << "Размер двусвязного списка: " << dList.getSize() << endl;
        }
        else if (cmd == "DREAD_TXT")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    dList.loadFromTextFile(filename);
                    cout << "Двусвязный список загружен из текстового файла " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "DWRITE_TXT")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    dList.saveToTextFile(filename);
                    cout << "Двусвязный список сохранен в текстовый файл " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "DREAD_BIN")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    dList.loadFromBinaryFile(filename);
                    cout << "Двусвязный список загружен из бинарного файла " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "DWRITE_BIN")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    dList.saveToBinaryFile(filename);
                    cout << "Двусвязный список сохранен в бинарный файл " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "DCLEAR")
        {
            dList.clear();
            cout << "Двусвязный список очищен" << endl;
        }

        // команды стека
        else if (cmd == "SPUSH")
        {
            string value;
            getline(ss, value);
            if (!value.empty() && value[0] == ' ') value = value.substr(1);
            if (!value.empty())
            {
                stack.push(value);
                cout << "Элемент добавлен в стек" << endl;
            }
            else
            {
                cout << "Ошибка: укажите значение" << endl;
            }
        }
        else if (cmd == "SPOP")
        {
            try
            {
                string value = stack.pop();
                cout << "Элемент удален из стека: \"" << value << "\"" << endl;
            }
            catch (const exception& e)
            {
                cout << "Ошибка: " << e.what() << endl;
            }
        }
        else if (cmd == "SPRINT")
        {
            stack.print();
        }
        else if (cmd == "SPRINT_DETAILS")
        {
            stack.printDetails();
        }
        else if (cmd == "SSIZE")
        {
            cout << "Размер стека: " << stack.getSize() << endl;
        }
        else if (cmd == "SREAD_TXT")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    stack.loadFromTextFile(filename);
                    cout << "Стек загружен из текстового файла " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "SWRITE_TXT")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    stack.saveToTextFile(filename);
                    cout << "Стек сохранен в текстовый файл " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "SREAD_BIN")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    stack.loadFromBinaryFile(filename);
                    cout << "Стек загружен из бинарного файла " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "SWRITE_BIN")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    stack.saveToBinaryFile(filename);
                    cout << "Стек сохранен в бинарный файл " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "SCLEAR")
        {
            stack.clear();
            cout << "Стек очищен" << endl;
        }

        // команды очереди
        else if (cmd == "QPUSH")
        {
            string value;
            getline(ss, value);
            if (!value.empty() && value[0] == ' ') value = value.substr(1);
            if (!value.empty())
            {
                queue.enqueue(value);
                cout << "Элемент добавлен в очередь" << endl;
            }
            else
            {
                cout << "Ошибка: укажите значение" << endl;
            }
        }
        else if (cmd == "QPOP")
        {
            try
            {
                string value = queue.dequeue();
                cout << "Элемент удален из очереди: \"" << value << "\"" << endl;
            }
            catch (const exception& e)
            {
                cout << "Ошибка: " << e.what() << endl;
            }
        }
        else if (cmd == "QPRINT")
        {
            queue.print();
        }
        else if (cmd == "QPRINT_DETAILS")
        {
            queue.printDetails();
        }
        else if (cmd == "QSIZE")
        {
            cout << "Размер очереди: " << queue.getSize() << endl;
        }
        else if (cmd == "QREAD_TXT")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    queue.loadFromTextFile(filename);
                    cout << "Очередь загружена из текстового файла " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "QWRITE_TXT")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    queue.saveToTextFile(filename);
                    cout << "Очередь сохранена в текстовый файл " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "QREAD_BIN")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    queue.loadFromBinaryFile(filename);
                    cout << "Очередь загружена из бинарного файла " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "QWRITE_BIN")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    queue.saveToBinaryFile(filename);
                    cout << "Очередь сохранена в бинарный файл " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "QCLEAR")
        {
            queue.clear();
            cout << "Очередь очищена" << endl;
        }

        // команды бинарного дерева поиска
        else if (cmd == "TINSERT")
        {
            int value;
            if (ss >> value)
            {
                tree.insert(value);
                cout << "Элемент " << value << " добавлен в дерево" << endl;
            }
            else
            {
                cout << "Ошибка: укажите целочисленное значение" << endl;
            }
        }
        else if (cmd == "TSEARCH")
        {
            int value;
            if (ss >> value)
            {
                if (tree.search(value))
                {
                    cout << "Элемент " << value << " найден в дереве" << endl;
                }
                else
                {
                    cout << "Элемент " << value << " не найден в дереве" << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите целочисленное значение" << endl;
            }
        }
        else if (cmd == "TREMOVE")
        {
            int value;
            if (ss >> value)
            {
                if (tree.search(value))
                {
                    tree.remove(value);
                    cout << "Элемент " << value << " удален из дерева" << endl;
                }
                else
                {
                    cout << "Элемент " << value << " не найден в дереве" << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите целочисленное значение" << endl;
            }
        }
        else if (cmd == "TPRINT")
        {
            tree.printTree();
        }
        else if (cmd == "TPRINT_DETAILS")
        {
            tree.printDetails();
        }
        else if (cmd == "TSIZE")
        {
            cout << "Размер дерева: " << tree.getSize() << endl;
        }
        else if (cmd == "TREAD_TXT")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    tree.loadFromTextFile(filename);
                    cout << "Дерево загружено из текстового файла " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "TWRITE_TXT")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    tree.saveToTextFile(filename);
                    cout << "Дерево сохранено в текстовый файл " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "TREAD_BIN")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    tree.loadFromBinaryFile(filename);
                    cout << "Дерево загружено из бинарного файла " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "TWRITE_BIN")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    tree.saveToBinaryFile(filename);
                    cout << "Дерево сохранено в бинарный файл " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "TCLEAR")
        {
            tree.clear();
            cout << "Дерево очищено" << endl;
        }

        // команды хеш таблицы
        else if (cmd == "HINSERT")
        {
            string key, value;
            if (ss >> key)
            {
                getline(ss, value);
                if (!value.empty() && value[0] == ' ') value = value.substr(1);
                if (!value.empty())
                {
                    hashTable.insert(key, value);
                    cout << "Элемент добавлен в хеш-таблицу: ключ=\"" << key << "\", значение=\""
                         << value << "\"" << endl;
                }
                else
                {
                    cout << "Ошибка: укажите значение" << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите ключ и значение" << endl;
            }
        }
        else if (cmd == "HSEARCH")
        {
            string key;
            ss >> key;
            if (!key.empty())
            {
                string value;
                if (hashTable.search(key, value))
                {
                    cout << "Элемент найден: ключ=\"" << key << "\", значение=\"" << value << "\""
                         << endl;
                }
                else
                {
                    cout << "Элемент с ключом \"" << key << "\" не найден" << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите ключ" << endl;
            }
        }
        else if (cmd == "HREMOVE")
        {
            string key;
            ss >> key;
            if (!key.empty())
            {
                hashTable.remove(key);
                cout << "Элемент с ключом \"" << key << "\" удален из хеш-таблицы" << endl;
            }
            else
            {
                cout << "Ошибка: укажите ключ" << endl;
            }
        }
        else if (cmd == "HPRINT")
        {
            hashTable.printDetails();
        }
        else if (cmd == "HSIZE")
        {
            cout << "Размер хеш-таблицы: " << hashTable.getSize() << endl;
            cout << "Емкость хеш-таблицы: " << hashTable.getCapacity() << endl;
            cout << "Коэффициент загрузки: " << hashTable.getLoadFactor() << endl;
        }
        else if (cmd == "HREAD_TXT")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    hashTable.loadFromTextFile(filename);
                    cout << "Хеш-таблица загружена из текстового файла " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "HWRITE_TXT")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    hashTable.saveToTextFile(filename);
                    cout << "Хеш-таблица сохранена в текстовый файл " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "HREAD_BIN")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    hashTable.loadFromBinaryFile(filename);
                    cout << "Хеш-таблица загружена из бинарного файла " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "HWRITE_BIN")
        {
            string filename;
            ss >> filename;
            if (!filename.empty())
            {
                try
                {
                    hashTable.saveToBinaryFile(filename);
                    cout << "Хеш-таблица сохранена в бинарный файл " << filename << endl;
                }
                catch (const exception& e)
                {
                    cout << "Ошибка: " << e.what() << endl;
                }
            }
            else
            {
                cout << "Ошибка: укажите имя файла" << endl;
            }
        }
        else if (cmd == "HCLEAR")
        {
            hashTable.clear();
            cout << "Хеш-таблица очищена" << endl;
        }

        else
        {
            cout << "Неизвестная команда. Введите HELP для просмотра доступных команд." << endl;
        }
    }

    return 0;
}