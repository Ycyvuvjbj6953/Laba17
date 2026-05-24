
#pragma once
#ifndef T1_H
#define T1_H
#include <iostream>
#include <string>
#include <fstream>
#include "ch.h"
#include "n.h"

class BinaryTree {
private:
    Node* root;
    bool errorFlag;
    // Построение дерева из потока файла
    Node* buildPrefixTree(std::ifstream& fin);

    // Построение дерева из массива
    Node* Tree(int& pos, int* arr, int size);

    // Вычисление значения поддерева
    int evaluate(Node* node);

    // Преобразование дерева (замена поддеревьев с нулевым операндом)
    Node* transformTree(Node* node);

    // Вспомогательные функции
    void printTree1(Node* node, int h, bool isRight);
    void deleteTree(Node* node);

public:
    BinaryTree();
    ~BinaryTree();

    void print();
    void task1();

    void inputFile(std::string filename);
    void inputKeyboard();
    void inputRandom(int depth);
};

#endif