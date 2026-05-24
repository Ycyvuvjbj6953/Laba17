#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <string>
#include "t1.h"
#include "ch.h"
#include <limits>

BinaryTree::BinaryTree() { //КОНСТРУКТОР
    root = nullptr; //указатель на корень дерева
    errorFlag = false; //флаг ошибки(если будет ошибка то сразу прекращение работы)
}

BinaryTree::~BinaryTree() { //ДЕСТРУКТОР
    deleteTree(root);
}

void BinaryTree::deleteTree(Node* node) { //УДАЛЕНИЕ ДЕРЕВА
    if (!node) return;
    deleteTree(node->left);//удаляем левое
    deleteTree(node->right);//потом правое
    delete node; //удаляем сам узел
}

Node* BinaryTree::buildPrefixTree(std::ifstream& fin) {// Построение дерева из ФАЙЛА 
    int val;
    if (!(fin >> val)) return nullptr;

    Node* node = new Node(val);
    //если это операция(значит нужные два поддерева)
    if (val < 0) {
        node->left = buildPrefixTree(fin);
        node->right = buildPrefixTree(fin);
    }

    return node;
}

Node* BinaryTree::Tree(int& pos, int* arr, int size) { // Построение дерева из массива(который преобразовали операции в закод числа)
    if (pos >= size) {
        std::cout << "Ошибка: недостаточно элементов в выражении!\n";
        return nullptr;
    }

    int val = arr[pos++];
    Node* node = new Node(val);

    // Если это операция - рекурсивно строим поддеревья
    if (val < 0) {
        node->left = Tree(pos, arr, size);
        node->right = Tree(pos, arr, size);
    }

    return node;
}

int BinaryTree::evaluate(Node* node) {// Вычисление значения поддерева
    if (!node || errorFlag) return 0;

    if (node->data >= 0) return node->data;//если число - просто вернем его

    //сначала вычисляем поддеревья
    int leftVal = evaluate(node->left);
    int rightVal = evaluate(node->right);

    switch (node->data) {
    case -1: return leftVal + rightVal; //сложение
    case -2: return leftVal - rightVal;
    case -3: return leftVal * rightVal;
    case -4:
        if (rightVal == 0) {
            std::cout << "Ошибка: деление на 0!\n";
            errorFlag = true;
            return 0;
        }
        return leftVal / rightVal;
    case -5:
        if (rightVal == 0) {
            std::cout << "Ошибка: деление на 0!\n";
            errorFlag = true;
            return 0;
        }
        return leftVal % rightVal;
    case -6: //цикл степени(вручную умножаем неск раз на 2)
        if (rightVal < 0) return 0;
        int result = 1;
        for (int i = 0; i < rightVal; i++)
            result *= leftVal;
        return result;
    }
    return 0;
}

Node* BinaryTree::transformTree(Node* node) {// Преобразование дерева (замена поддеревьев, которые вычисляются в 0, на узел 0)
    if (!node) return nullptr;

    if (node->data >= 0) return node;// Если это лист (операнд) - возвращаем как есть

    // Сначала вычисляем значения поддеревьев до преобразования
    int leftVal = evaluate(node->left);
    int rightVal = evaluate(node->right);

    if (leftVal == 0) {// Проверяем левое поддерево
        // Заменяем левое поддерево на число 0
        deleteTree(node->left); 
        node->left = new Node(0);
    }
    else {
        node->left = transformTree(node->left);// Иначе продолжаем идти дальешь рекурсивно преобразуем левое поддерево
    }

    if (rightVal == 0) { // Проверяем правое поддерево
        // Заменяем правое поддерево на число 0
        deleteTree(node->right); 
        node->right = new Node(0);
    }
    else {
        // Иначе рекурсивно преобразуем правое поддерево
        node->right = transformTree(node->right);
    }

    return node;
}

void BinaryTree::printTree1(Node* node, int h, bool isRight) {//печать дерева
    using namespace std;
    if (!node) return;

    printTree1(node->right, h + 1, true); //сначала правое

    for (int i = 0; i < h; i++) //текущий узел
        cout << "        ";

    if (h == 0)
        cout << "—— ";
    else if (isRight)
        cout << "/—— ";
    else
        cout << "\\—— ";

    switch (node->data) {
    case -1: cout << "+" << endl; break;
    case -2: cout << "-" << endl; break;
    case -3: cout << "*" << endl; break;
    case -4: cout << "/" << endl; break;
    case -5: cout << "%" << endl; break;
    case -6: cout << "^" << endl; break;
    default: cout << node->data << endl; break;
    }

    printTree1(node->left, h + 1, false); //потом левое
}

void BinaryTree::print() {
    using namespace std;
    if (Check::isEmpty(root)) return;
    printTree1(root, 0, false);
}

void BinaryTree::task1() { //решение самой задачи
    
    // Проверяем значение до преобразования
    errorFlag = false;
    int val = evaluate(root);
    if (errorFlag) {
        std::cout << "\nВыражение содержит ошибку (деление на 0)!\n";
        return;
    }
    std::cout << "\n==== ИСХОДНОЕ ДЕРЕВО =====\n";
    print();
    


    root = transformTree(root);

    std::cout << "\n=== ПРЕОБРАЗОВАННОЕ ДЕРЕВО ===\n";
    print();
    

    std::cout << "\nУказатель на корень: " << root;
    if (root) std::cout << ", значение: ";
    if (root) {
        switch (root->data) {
        case -1: std::cout << "+"; break;
        case -2: std::cout << "-"; break;
        case -3: std::cout << "*"; break;
        case -4: std::cout << "/"; break;
        case -5: std::cout << "%"; break;
        case -6: std::cout << "^"; break;
        default: std::cout << root->data;
        }
    }
    std::cout << std::endl;
}

void BinaryTree::inputFile(std::string filename) {
    using namespace std;
    ifstream fin(filename);

    if (!fin) {
        cout << "Ошибка открытия файла!\n";
        return;
    }

    root = buildPrefixTree(fin);
    fin.close();

    if (Check::isEmpty(root)) return;
    task1();
}

void BinaryTree::inputKeyboard() {
    using namespace std;
    const int maxSize = 1000;
    int* arr = new int[maxSize];
    int size = 0;
    string input;

    cout << "\n===================================\n";
    cout << "   \nВВОД ВЫРАЖЕНИЯ В ПРЕФИКСНОЙ ФОРМЕ\n";
    cout << "\n===================================\n\n";
    cout << " ---------------------------------- \n";
    cout << "|   Операции: +, -, *, /, %, ^     |\n";
    cout << "|   Операнды: числа от 0 до 9      |\n";
    cout << " ---------------------------------- \n";
    cout << "Пример: + 3 5  (это 3 + 5)\n";
    cout << "Пример: * + 4 2 ^ 3 2  (это (4 + 2) * (3 ^ 2))\n";
    cout << "Пример: + * 5 2 / ^ 3 2 1  (это (5 * 2) + ((3 ^ 2) / 1))\n\n";

    cin.ignore();
    cout << "Введите выражение в одну строку: ";
    getline(cin, input);

    if (!Check::validatePrefixExpression(input, arr, size, maxSize)) {
        delete[] arr;
        return;
    }

    cout << "\nВведённое выражение (коды): ";
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    int pos = 0;
    Node* tempRoot = Tree(pos, arr, size);

    deleteTree(root);
    root = tempRoot;
    delete[] arr;

    if (Check::isEmpty(root)) return;
    task1();
}

void BinaryTree::inputRandom(int depth) {
    using namespace std;
    srand(time(0));

    if (depth < 1) depth = 1;
    if (depth > 8) depth = 8;

    const int maxNodes = 500;
    int* expr = new int[maxNodes];
    int exprSize = 0;

    // Рекурсивная функция генерации префиксного выражения
    struct GenerateHelper {
        static void gen(int* expr, int& size, int maxSize, int currentDepth, int maxDepth) {
            if (size >= maxSize) return;

            // На максимальной глубине - только операнд
            if (currentDepth >= maxDepth) {
                expr[size++] = rand() % 10;
                return;
            }

           
            // Для корня (currentDepth == 0) всегда операция
            bool generateOp = (currentDepth == 0) || (rand() % 100 < 60);

            if (generateOp) {
                // Выбираем случайную операцию (-1 до -6)
                expr[size++] = -(rand() % 6 + 1);
                // Левое поддерево
                gen(expr, size, maxSize, currentDepth + 1, maxDepth);
                // Правое поддерево
                gen(expr, size, maxSize, currentDepth + 1, maxDepth);
            }
            else {
                // Операнд (0-9)
                expr[size++] = rand() % 10;
            }
        }
    };

    GenerateHelper::gen(expr, exprSize, maxNodes, 0, depth); //рекурсивынй генератор

    // Вывод сгенерированного выражения в символьном виде
    cout << "Сгенерированное выражение: ";
    for (int i = 0; i < exprSize; i++) {
        switch (expr[i]) {
        case -1: cout << "+ "; break;
        case -2: cout << "- "; break;
        case -3: cout << "* "; break;
        case -4: cout << "/ "; break;
        case -5: cout << "% "; break;
        case -6: cout << "^ "; break;
        default: cout << expr[i] << " "; break;
        }
    }
    cout << "\nРазмер выражения: " << exprSize << " элементов\n";

    // Сохраняем в файл
    string filename = "temp_expr.txt";
    ofstream fout(filename);
    for (int i = 0; i < exprSize; i++) {
        fout << expr[i] << " ";
    }
    fout.close();

    // Строим дерево из массива
    int pos = 0;
    Node* tempRoot = Tree(pos, expr, exprSize);

    if (!tempRoot || pos != exprSize) {
        cout << "Ошибка при построении дерева!\n";
        deleteTree(tempRoot);
        delete[] expr;
        return;
    }

    deleteTree(root);
    root = tempRoot;

    delete[] expr;

    if (Check::isEmpty(root)) return;
    task1();
}