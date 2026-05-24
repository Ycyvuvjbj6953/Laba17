#pragma once
#ifndef CH_H
#define CH_H
#include <iostream>
#include <string>
#include <limits>
#include "n.h"

class Check {
public:
    static bool isEmpty(Node* root);
    static int safeInt(std::string msg);
    static int safeIntRange(std::string msg, int min, int max);

    static bool validateExpression(const std::string& expr, int x);
    static bool validatePrefixExpression(const std::string& input, int* arr, int& size, int maxSize);
};

#endif