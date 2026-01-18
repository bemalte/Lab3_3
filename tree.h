#ifndef BINARYSEARCHTREE_H
#define BINARYSEARCHTREE_H

#include <fstream>
#include <iostream>
#include <queue>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

// Структура узла дерева
struct TreeNode
{
    int data;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int value) : data(value), left(nullptr), right(nullptr)
    {
    }
    TreeNode(int value, TreeNode* leftNode, TreeNode* rightNode)
        : data(value), left(leftNode), right(rightNode)
    {
    }
};

class BinarySearchTree
{
   private:
    TreeNode* root;
    int size;

    // Рекурсивная вставка
    TreeNode* insertRecursive(TreeNode* node, int value)
    {
        if (node == nullptr)
        {
            return new TreeNode(value);
        }
        if (value < node->data)
        {
            node->left = insertRecursive(node->left, value);
        }
        else if (value > node->data)
        {
            node->right = insertRecursive(node->right, value);
        }
        return node;
    }

    // Рекурсивный поиск
    TreeNode* searchRecursive(TreeNode* node, int value) const
    {
        if (node == nullptr || node->data == value)
        {
            return node;
        }
        if (value < node->data)
        {
            return searchRecursive(node->left, value);
        }
        else
        {
            return searchRecursive(node->right, value);
        }
    }

    // Поиск минимального узла
    TreeNode* findMin(TreeNode* node) const
    {
        while (node != nullptr && node->left != nullptr)
        {
            node = node->left;
        }
        return node;
    }

    // Рекурсивное удаление
    TreeNode* removeRecursive(TreeNode* node, int value)
    {
        if (node == nullptr)
        {
            return nullptr;
        }

        if (value < node->data)
        {
            node->left = removeRecursive(node->left, value);
        }
        else if (value > node->data)
        {
            node->right = removeRecursive(node->right, value);
        }
        else
        {
            // Узел найден
            if (node->left == nullptr)
            {
                TreeNode* temp = node->right;
                delete node;
                return temp;
            }
            else if (node->right == nullptr)
            {
                TreeNode* temp = node->left;
                delete node;
                return temp;
            }

            // Узел с двумя детьми
            TreeNode* temp = findMin(node->right);
            node->data = temp->data;
            node->right = removeRecursive(node->right, temp->data);
        }
        return node;
    }

    // Рекурсивная очистка
    void clearRecursive(TreeNode* node)
    {
        if (node != nullptr)
        {
            clearRecursive(node->left);
            clearRecursive(node->right);
            delete node;
        }
    }

    // Рекурсивный обход для печати
    void printTreeRecursive(TreeNode* node, int level) const
    {
        if (node != nullptr)
        {
            string indent(level * 4, ' ');

            // Выводим отступ и данные узла
            cout << indent << node->data;

            // Выводим информацию о детях узла
            if (node->left != nullptr || node->right != nullptr)
            {
                cout << " -> (";
                if (node->left != nullptr)
                {
                    cout << "левый: " << node->left->data;
                }
                else
                {
                    cout << "левый: null";
                }
                cout << ", ";
                if (node->right != nullptr)
                {
                    cout << "правый: " << node->right->data;
                }
                else
                {
                    cout << "правый: null";
                }
                cout << ")";
            }
            cout << endl;

            // Рекурсивно выводим левое и правое поддеревья
            printTreeRecursive(node->left, level + 1);
            printTreeRecursive(node->right, level + 1);
        }
    }

    // Рекурсивный вывод деталей
    void printDetailsRecursive(TreeNode* node, int level) const
    {
        if (node != nullptr)
        {
            string indent(level * 4, ' ');

            // Выводим полную информацию об узле
            cout << indent << "Уровень " << level << ": " << node->data << " | Адрес: " << node;

            // Информация о левом потомке
            if (node->left != nullptr)
            {
                cout << " | Левый: " << node->left->data << " (" << node->left << ")";
            }
            else
            {
                cout << " | Левый: null";
            }

            // Информация о правом потомке
            if (node->right != nullptr)
            {
                cout << " | Правый: " << node->right->data << " (" << node->right << ")";
            }
            else
            {
                cout << " | Правый: null";
            }
            cout << endl;

            // Рекурсивно выводим поддеревья
            printDetailsRecursive(node->left, level + 1);
            printDetailsRecursive(node->right, level + 1);
        }
    }

    // Рекурсивное сохранение в текстовый файл (префиксный порядок)
    void saveToTextFileRecursive(TreeNode* node, ofstream& file) const
    {
        if (node != nullptr)
        {
            file << node->data << endl;
            saveToTextFileRecursive(node->left, file);
            saveToTextFileRecursive(node->right, file);
        }
        else
        {
            file << "null" << endl;
        }
    }

    // Рекурсивная загрузка из текстового файла
    TreeNode* loadFromTextFileRecursive(ifstream& file)
    {
        string line;
        if (!getline(file, line) || line == "null")
        {
            return nullptr;
        }

        try
        {
            int value = stoi(line);
            TreeNode* node = new TreeNode(value);
            node->left = loadFromTextFileRecursive(file);
            node->right = loadFromTextFileRecursive(file);
            size++;
            return node;
        }
        catch (const invalid_argument& e)
        {
            throw runtime_error("Invalid number format in file: " + line);
        }
    }

    // Рекурсивное сохранение в бинарный файл
    void saveToBinaryFileRecursive(TreeNode* node, ofstream& file) const
    {
        if (node != nullptr)
        {
            // Сохраняем данные узла
            file.write(reinterpret_cast<const char*>(&node->data), sizeof(node->data));

            // Сохраняем наличие левого поддерева
            bool hasLeft = (node->left != nullptr);
            file.write(reinterpret_cast<const char*>(&hasLeft), sizeof(hasLeft));
            if (hasLeft)
            {
                saveToBinaryFileRecursive(node->left, file);
            }

            // Сохраняем наличие правого поддерева
            bool hasRight = (node->right != nullptr);
            file.write(reinterpret_cast<const char*>(&hasRight), sizeof(hasRight));
            if (hasRight)
            {
                saveToBinaryFileRecursive(node->right, file);
            }
        }
    }

    // Рекурсивная загрузка из бинарного файла
    TreeNode* loadFromBinaryFileRecursive(ifstream& file)
    {
        int value;
        if (!file.read(reinterpret_cast<char*>(&value), sizeof(value)))
        {
            return nullptr;
        }

        TreeNode* node = new TreeNode(value);

        // Загружаем левое поддерево
        bool hasLeft;
        file.read(reinterpret_cast<char*>(&hasLeft), sizeof(hasLeft));
        if (hasLeft)
        {
            node->left = loadFromBinaryFileRecursive(file);
        }

        // Загружаем правое поддерево
        bool hasRight;
        file.read(reinterpret_cast<char*>(&hasRight), sizeof(hasRight));
        if (hasRight)
        {
            node->right = loadFromBinaryFileRecursive(file);
        }

        size++;
        return node;
    }

    // Вспомогательная функция для копирования дерева
    TreeNode* copyTree(TreeNode* otherRoot)
    {
        if (otherRoot == nullptr)
        {
            return nullptr;
        }

        TreeNode* newNode = new TreeNode(otherRoot->data);
        newNode->left = copyTree(otherRoot->left);
        newNode->right = copyTree(otherRoot->right);
        return newNode;
    }

   public:
    // Сложность: O(1)
    BinarySearchTree() : root(nullptr), size(0)
    {
    }

    // Конструктор копирования: O(n)
    BinarySearchTree(const BinarySearchTree& other)
    {
        root = copyTree(other.root);
        size = other.size;
    }

    // Оператор присваивания: O(n)
    BinarySearchTree& operator=(const BinarySearchTree& other)
    {
        if (this != &other)
        {
            clear();
            root = copyTree(other.root);
            size = other.size;
        }
        return *this;
    }

    // Сложность: O(n)
    ~BinarySearchTree()
    {
        clear();
    }

    // Сложность: O(h), O(log n) в сбалансированном дереве
    void insert(int value)
    {
        root = insertRecursive(root, value);
        size++;
    }

    // Сложность: O(h), O(log n) в сбалансированном дереве
    bool search(int value) const
    {
        return searchRecursive(root, value) != nullptr;
    }

    // Сложность: O(h), O(log n) в сбалансированном дереве
    void remove(int value)
    {
        if (search(value))
        {
            root = removeRecursive(root, value);
            size--;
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
        return root == nullptr;
    }

    // Сложность: O(n)
    void clear()
    {
        clearRecursive(root);
        root = nullptr;
        size = 0;
    }

    // Сложность: O(n)
    void printTree() const
    {
        if (root == nullptr)
        {
            cout << "Дерево пусто" << endl;
            return;
        }

        cout << "Бинарное дерево поиска:" << endl;
        cout << "Корень: " << root->data << endl;
        cout << "Структура дерева:" << endl;
        printTreeRecursive(root, 0);
    }

    // Сложность: O(n) - необходимо посетить все узлы
    void printDetails() const
    {
        if (root == nullptr)
        {
            cout << "Дерево пусто" << endl;
            return;
        }

        cout << "Подробный вывод бинарного дерева:" << endl;
        cout << "Корень: " << root->data << " (адрес: " << root << ")" << endl;
        cout << "Все узлы дерева:" << endl;
        printDetailsRecursive(root, 0);
    }

    // Получение корня (для специальных операций)
    TreeNode* getRoot() const
    {
        return root;
    }

    // Обходы дерева

    // Сложность: O(n)
    void printInorder() const
    {
        cout << "Inorder traversal: ";
        printInorderRecursive(root);
        cout << endl;
    }

    void printInorderRecursive(TreeNode* node) const
    {
        if (node != nullptr)
        {
            printInorderRecursive(node->left);
            cout << node->data << " ";
            printInorderRecursive(node->right);
        }
    }

    // Сложность: O(n)
    void printPreorder() const
    {
        cout << "Preorder traversal: ";
        printPreorderRecursive(root);
        cout << endl;
    }

    void printPreorderRecursive(TreeNode* node) const
    {
        if (node != nullptr)
        {
            cout << node->data << " ";
            printPreorderRecursive(node->left);
            printPreorderRecursive(node->right);
        }
    }

    // Сложность: O(n)
    void printPostorder() const
    {
        cout << "Postorder traversal: ";
        printPostorderRecursive(root);
        cout << endl;
    }

    void printPostorderRecursive(TreeNode* node) const
    {
        if (node != nullptr)
        {
            printPostorderRecursive(node->left);
            printPostorderRecursive(node->right);
            cout << node->data << " ";
        }
    }

    // Сложность: O(n)
    void printLevelOrder() const
    {
        if (root == nullptr)
        {
            cout << "Tree is empty" << endl;
            return;
        }

        cout << "Level order traversal: ";
        queue<TreeNode*> q;
        q.push(root);

        while (!q.empty())
        {
            TreeNode* current = q.front();
            q.pop();
            cout << current->data << " ";

            if (current->left != nullptr)
            {
                q.push(current->left);
            }
            if (current->right != nullptr)
            {
                q.push(current->right);
            }
        }
        cout << endl;
    }

    // Текстовая сериализация: O(n)
    void saveToTextFile(const string& filename) const
    {
        ofstream file(filename);
        if (!file.is_open())
        {
            throw runtime_error("Cannot open file for writing: " + filename);
        }

        saveToTextFileRecursive(root, file);
        file.close();
    }

    // Текстовая десериализация: O(n)
    void loadFromTextFile(const string& filename)
    {
        ifstream file(filename);
        if (!file.is_open())
        {
            throw runtime_error("Cannot open file for reading: " + filename);
        }

        clear();
        try
        {
            root = loadFromTextFileRecursive(file);
        }
        catch (const exception& e)
        {
            clear();
            throw;
        }
        file.close();
    }

    // Бинарная сериализация: O(n)
    void saveToBinaryFile(const string& filename) const
    {
        ofstream file(filename, ios::binary);
        if (!file.is_open())
        {
            throw runtime_error("Cannot open file for writing: " + filename);
        }

        // Сохраняем размер дерева
        file.write(reinterpret_cast<const char*>(&size), sizeof(size));

        // Сохраняем структуру дерева
        saveToBinaryFileRecursive(root, file);
        file.close();
    }

    // Бинарная десериализация: O(n)
    void loadFromBinaryFile(const string& filename)
    {
        ifstream file(filename, ios::binary);
        if (!file.is_open())
        {
            throw runtime_error("Cannot open file for reading: " + filename);
        }

        clear();
        // Читаем размер дерева
        file.read(reinterpret_cast<char*>(&size), sizeof(size));

        // Загружаем структуру дерева
        root = loadFromBinaryFileRecursive(file);
        file.close();
    }

    // Получение высоты дерева: O(n)
    int getHeight() const
    {
        return getHeightRecursive(root);
    }

    int getHeightRecursive(TreeNode* node) const
    {
        if (node == nullptr)
        {
            return 0;
        }
        int leftHeight = getHeightRecursive(node->left);
        int rightHeight = getHeightRecursive(node->right);
        return max(leftHeight, rightHeight) + 1;
    }

    // Проверка сбалансированности: O(n)
    bool isBalanced() const
    {
        return isBalancedRecursive(root) != -1;
    }

    int isBalancedRecursive(TreeNode* node) const
    {
        if (node == nullptr)
        {
            return 0;
        }

        int leftHeight = isBalancedRecursive(node->left);
        if (leftHeight == -1) return -1;

        int rightHeight = isBalancedRecursive(node->right);
        if (rightHeight == -1) return -1;

        if (abs(leftHeight - rightHeight) > 1)
        {
            return -1;
        }

        return max(leftHeight, rightHeight) + 1;
    }

    // Поиск минимального значения: O(h)
    int findMin() const
    {
        if (root == nullptr)
        {
            throw runtime_error("Tree is empty");
        }
        TreeNode* minNode = findMin(root);
        return minNode->data;
    }

    // Поиск максимального значения: O(h)
    int findMax() const
    {
        if (root == nullptr)
        {
            throw runtime_error("Tree is empty");
        }
        TreeNode* current = root;
        while (current->right != nullptr)
        {
            current = current->right;
        }
        return current->data;
    }
};

#endif