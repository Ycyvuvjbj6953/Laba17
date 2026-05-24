#include "ch.h"
#include "n.h"
#include <cctype>
#include <sstream>
bool Check::isEmpty(Node* root) {
    if (!root) {
        std::cout << "Дерево пустое!\n";
        return true;
    }
    return false;
}

int Check::safeInt(std::string msg) {
    int x;
    while (true) {
        std::cout << msg;
        std::cin >> x;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Ошибка! Введите целое число.\n";
        }
        else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return x;
        }
    }
}

int Check::safeIntRange(std::string msg, int min, int max) {
    int x;
    while (true) {
        std::cout << msg;
        std::cin >> x;
        if (std::cin.fail() || x < min || x > max) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Ошибка! Введите число от " << min << " до " << max << ".\n";
        }
        else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return x;
        }
    }
}

bool Check::validateExpression(const std::string& expr, int x) {
    using namespace std;

    if (expr.empty()) {
        cout << "Ошибка: пустое выражение!\n";
        return false;
    }
    // Убираем пробелы для проверок
    string clean;
    for (char c : expr) {
        if (c != ' ') clean += c;
    }

    if (clean.empty()) {
        cout << "Ошибка: выражение состоит только из пробелов!\n";
        return false;
    }

    // Проверка на недопустимые символы
    for (char c : expr) {
        if (c != ' ' && c != 'x' && c != 'X' && c != '(' && c != ')' &&
            c != '+' && c != '-' && c != '*' && c != '/' && c != '%' && c != '^' &&
            !isdigit(c)) {
            cout << "Ошибка: недопустимый символ '" << c << "' в выражении!\n";
            return false;
        }
    }
    // Проверка на два подряд идущих оператора (++, --, **, //, ^^, +-, и т.д.)
    string ops = "+-*/%^";
    for (int i = 0; i < (int)clean.length() - 1; i++) {
        if (ops.find(clean[i]) != string::npos && ops.find(clean[i + 1]) != string::npos) {
            cout << "Ошибка: два оператора подряд '" << clean[i] << clean[i + 1] << "'!\n";
            return false;
        }
    }

    // Проверка на оператор в начале (кроме скобок и x)
    if (ops.find(clean[0]) != string::npos) {
        cout << "Ошибка: выражение начинается с оператора '" << clean[0] << "'!\n";
        return false;
    }

    // Проверка на оператор в конце
    if (ops.find(clean.back()) != string::npos) {
        cout << "Ошибка: выражение заканчивается оператором '" << clean.back() << "'!\n";
        return false;
    }

    // Проверка на )( или () или пустые скобки
    for (int i = 0; i < (int)clean.length() - 1; i++) {
        if (clean[i] == '(' && clean[i + 1] == ')') {
            cout << "Ошибка: пустые скобки!\n";
            return false;
        }
        if (clean[i] == ')' && clean[i + 1] == '(') {
            cout << "Ошибка: пропущен оператор между скобками!\n";
            return false;
        }
    }

    // Проверка баланса скобок
    int balance = 0;
    for (char c : clean) {
        if (c == '(') balance++;
        if (c == ')') balance--;
        if (balance < 0) {
            cout << "Ошибка: лишняя закрывающая скобка!\n";
            return false;
        }
    }
    if (balance != 0) {
        cout << "Ошибка: не хватает " << balance << " закрывающих скобок!\n";
        return false;
    }

    // Проверка: оператор перед закрывающей скобкой
    for (int i = 1; i < (int)clean.length(); i++) {
        if (clean[i] == ')' && ops.find(clean[i - 1]) != string::npos) {
            cout << "Ошибка: оператор '" << clean[i - 1] << "' перед закрывающей скобкой!\n";
            return false;
        }
    }

    // Проверка: открывающая скобка и сразу оператор (кроме минуса? но у нас нет унарного минуса)
    for (int i = 0; i < (int)clean.length() - 1; i++) {
        if (clean[i] == '(' && ops.find(clean[i + 1]) != string::npos && clean[i + 1] != '-') {
            cout << "Ошибка: оператор '" << clean[i + 1] << "' после открывающей скобки!\n";
            return false;
        }
    }

    // Проверка: число или x перед открывающей скобкой (нужен оператор)
    for (int i = 1; i < (int)clean.length(); i++) {
        if (clean[i] == '(' && (isdigit(clean[i - 1]) || clean[i - 1] == 'x' || clean[i - 1] == 'X')) {
            cout << "Ошибка: пропущен оператор перед скобкой!\n";
            return false;
        }
    }

    // Проверка: число или x после закрывающей скобки (нужен оператор)
    for (int i = 0; i < (int)clean.length() - 1; i++) {
        if (clean[i] == ')' && (isdigit(clean[i + 1]) || clean[i + 1] == 'x' || clean[i + 1] == 'X')) {
            cout << "Ошибка: пропущен оператор после скобки!\n";
            return false;
        }
    }


    // Проверка чисел, показателей степени и деления на x
    for (int i = 0; i < expr.length(); i++) {
        // Проверка деления на x
        if (expr[i] == '/' || expr[i] == '%') {
            int j = i + 1;
            while (j < expr.length() && expr[j] == ' ') j++;

            if (j < expr.length() && (expr[j] == 'x' || expr[j] == 'X')) {
                if (x == 0) {
                    cout << "Ошибка: деление на x, а x = 0!\n";
                    return false;
                }
            }

            if (j < expr.length() && expr[j] == '(') {
                int k = j + 1;
                while (k < expr.length() && expr[k] == ' ') k++;
                if (k < expr.length() && (expr[k] == 'x' || expr[k] == 'X')) {
                    if (x == 0) {
                        cout << "Ошибка: деление на x в скобках, а x = 0!\n";
                        return false;
                    }
                }
            }
        }

        // Проверка показателя степени
        if (expr[i] == '^') {
            int j = i + 1;
            while (j < expr.length() && expr[j] == ' ') j++;

            // Отрицательное число
            if (j < expr.length() && expr[j] == '-') {
                cout << "Ошибка: показатель степени не может быть отрицательным!\n";
                return false;
            }

            // Отрицательное число в скобках
            if (j < expr.length() && expr[j] == '(') {
                int k = j + 1;
                while (k < expr.length() && expr[k] == ' ') k++;
                if (k < expr.length() && expr[k] == '-') {
                    cout << "Ошибка: показатель степени не может быть отрицательным!\n";
                    return false;
                }
            }

            // x в степени
            if (j < expr.length() && (expr[j] == 'x' || expr[j] == 'X')) {
                if (x < 0) {
                    cout << "Ошибка: x = " << x << " отрицательный, а используется как показатель степени!\n";
                    return false;
                }
            }

            // (x) в скобках в степени
            if (j < expr.length() && expr[j] == '(') {
                int k = j + 1;
                while (k < expr.length() && expr[k] == ' ') k++;
                if (k < expr.length() && (expr[k] == 'x' || expr[k] == 'X')) {
                    if (x < 0) {
                        cout << "Ошибка: x = " << x << " отрицательный, а используется как показатель степени!\n";
                        return false;
                    }
                }
            }
        }

        // Проверка чисел на диапазон [1; 30]
        for (int i = 0; i < (int)clean.length(); i++) {
            if (isdigit(clean[i])) {
                string num;
                while (i < clean.length() && isdigit(clean[i])) {
                    num += clean[i];
                    i++;
                }

                // Если число слишком длинное (больше 2 цифр), оно точно > 30
                if (num.length() > 2) {
                    cout << "Ошибка: число " << num << " слишком большое! Допустимы числа от 1 до 30.\n";
                    return false;
                }

                int val = stoi(num);
                if (val < 1 || val > 30) {
                    cout << "Ошибка: число " << val << " вне диапазона [1; 30]!\n";
                    return false;
                }
                i--;
            }
        }
    }
    return true;
}

bool Check::validatePrefixExpression(const std::string& input, int* arr, int& size, int maxSize) {//тут сразу будет преобразование в закодированные числа
    using namespace std;

    if (input.empty()) {
        cout << "Ошибка: пустой ввод!\n";
        return false;
    }

    // Проверка на недопустимые символы
    for (char c : input) {
        if (c != ' ' && c != '+' && c != '-' && c != '*' && c != '/' && c != '%' && c != '^' && !isdigit(c)) {
            cout << "Ошибка: недопустимый символ '" << c << "' в выражении!\n";
            return false;
        }
    }

    // Разбор через поток (работает и с пробелами, и без)
    istringstream iss(input);
    string token;
    size = 0;

    while (iss >> token && size < maxSize) {
        if (token == "+") {
            arr[size++] = -1;
        }
        else if (token == "-") {
            arr[size++] = -2;
        }
        else if (token == "*") {
            arr[size++] = -3;
        }
        else if (token == "/") {
            arr[size++] = -4;
        }
        else if (token == "%") {
            arr[size++] = -5;
        }
        else if (token == "^") {
            arr[size++] = -6;
        }
        else {
            // Проверяем, что вся строка — число
            bool isNumber = true;
            for (char c : token) {
                if (!isdigit(c)) {
                    isNumber = false;
                    break;
                }
            }
            if (!isNumber) {
                cout << "Ошибка: недопустимый токен '" << token << "'!\n";
                return false;
            }

            if (token.length() > 1) {
                cout << "Ошибка: число " << token << " слишком большое! Допустимы числа от 0 до 9.\n";
                return false;
            }

            int val = stoi(token);
            if (val < 0 || val > 9) {
                cout << "Ошибка: число " << val << " вне диапазона [0; 9]!\n";
                return false;
            }
            arr[size++] = val;
        }
    }

    if (size == 0) {
        cout << "Ошибка: выражение пустое!\n";
        return false;
    }

    // Проверка деления на 0: справа от / или % не должно быть 0
    for (int i = 0; i < size - 1; i++) {
        if ((arr[i] == -4 || arr[i] == -5) && arr[i + 1] == 0) {
            cout << "Ошибка: деление на 0!\n";
            return false;
        }
    }

    // Проверка баланса операций и операндов
    int operands = 0;
    int operators = 0;

    for (int i = 0; i < size; i++) {
        if (arr[i] < 0) operators++;
        else operands++;

        if (operands > operators + 1) {
            cout << "Ошибка: некорректное префиксное выражение (лишний операнд)!\n";
            return false;
        }
    }

    if (operands != operators + 1) {
        cout << "Ошибка: некорректное префиксное выражение!\n";
        cout << "Операндов: " << operands << ", операций: " << operators;
        cout << " (должно быть операндов = операций + 1)\n";
        return false;
    }

    if (arr[size - 1] < 0) {
        cout << "Ошибка: выражение заканчивается операцией!\n";
        return false;
    }

    if (size > 1 && arr[0] >= 0) {
        cout << "Ошибка: выражение должно начинаться с операции!\n";
        return false;
    }

    // Проверка через стек
    int stackSize = 0;
    for (int i = size - 1; i >= 0; i--) {
        if (arr[i] >= 0) stackSize++;
        else stackSize--;

        if (stackSize <= 0 && i > 0) {
            cout << "Ошибка: некорректная структура префиксного выражения!\n";
            return false;
        }
    }

    if (stackSize != 1) {
        cout << "Ошибка: выражение не сбалансировано!\n";
        return false;
    }

    return true;
}