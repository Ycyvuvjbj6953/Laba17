#pragma once
#ifndef T2_H
#define T2_H

#include <string>
#include <fstream>
#include "n.h"
#include "ch.h"



class ExprTree {
private:
    Node* root;
    bool errorFlag;

    // Вспомогательные функции
    void deleteTree(Node* node);
    int evaluate(Node* node, int x);
    bool hasVariable(Node* node);
    Node* transformTree(Node* node, int x);

    // Парсер выражений
    int priority(char operation);
    int searchBracket(const std::string& s, int k);
    int searchOperation(const std::string& s, int priority);
    int operationCode(char ch);
    Node* createNumberNode(const std::string& s);
    Node* createVariableNode();
    Node* createOperationNode(char oper, Node* left, Node* right);

public:
    ExprTree();
    ~ExprTree();

    // Построение дерева из строки
    Node* createCalcTree(const std::string& s);

    // Вычисление и преобразование
    int calculate(int x);
    void transform(int x);

    // Вывод
    void printTree(Node* node, int level, bool isRight);
    void printTreeToFile(Node* node, int level, std::ofstream& fout);
    void inorderRec(Node* node);
    void print();
    void inorder();

    // Основные методы
    void solve(const std::string& expr, int x, const std::string& outputFile);
    void solveFromFile(const std::string& inputFile, const std::string& outputFile);

    // Ввод данных
    void inputKeyboard();
    void inputFile(const std::string& filename);
    void inputRandom();
    std::string generateRandomExpr(int depth, int maxDepth);
    // Геттер
    Node* getRoot() { return root; }
    bool hasError() { return errorFlag; }
};

#endif