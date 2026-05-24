#include "t2.h"
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <cctype>
#include <iomanip>
#include <random>

// Специальные коды для операций и переменной
const int OP_ADD = -1;   // код операции сложения
const int OP_SUB = -2;   //  вычитания
const int OP_MUL = -3;   //  умножения
const int OP_DIV = -4;   //  деления
const int OP_MOD = -5;  // остатка от деления
const int OP_POW = -6;  //  возведения в степень
const int VAR_X = -7;   // код переменной x

// Конструктор: инициализирует пустое дерево
ExprTree::ExprTree() {
    root = nullptr;      // корень дерева - пустой указатель
    errorFlag = false;   // флаг ошибки сбрасываем
}

// Деструктор: освобождает всю память дерева
ExprTree::~ExprTree() {
    deleteTree(root);    // рекурсивно удаляем все узлы
}

// Рекурсивное удаление всех узлов дерева
void ExprTree::deleteTree(Node* node) {
    if (!node) return;      // если узел пустой - выходим
    deleteTree(node->left);  // удаляем левое поддерево
    deleteTree(node->right); // удаляем правое поддерево
    delete node;        // удаляем текущий узел
}

// Определение приоритета операции
int ExprTree::priority(char operation) {
    if (operation == '+' || operation == '-') return 1;    // самый низкий приоритет
    if (operation == '*' || operation == '/' || operation == '%') return 2;  // средний приоритет
    if (operation == '^') return 3;   // самый высокий приоритет
    return -1;  // число или переменная (не операция)
}

// Поиск парной открывающей скобки для закрывающей
int ExprTree::searchBracket(const string& s, int k) {
    int counter = 1;         // счётчик вложенности, начинаем с 1
    while (counter != 0) {   // пока не нашли парную скобку
        k--;                       // двигаемся влево по строке
        if (s[k] == ')') counter++;  // встретили закрывающую - увеличиваем счётчик
        if (s[k] == '(') counter--;  // встретили открывающую - уменьшаем счётчик
    }
    return k; // возвращаем позицию парной скобки
}

// Поиск операции с заданным приоритетом вне скобок
int ExprTree::searchOperation(const string& s, int priorityLevel) {
    int k = s.length() - 1;// начинаем с конца строки
    bool found = false;    // флаг, что операция найдена

    while (k >= 0 && !found) {  // пока не дошли до начала и не нашли
        if (s[k] == ')') {    // если встретили закрывающую скобку
            k = searchBracket(s, k);   // находим открывающую
            k--;        // продолжаем поиск перед скобкой
        }
        if (k >= 0 && priority(s[k]) == priorityLevel) {  // если нашли операцию нужного приоритета
            found = true; // отмечаем, что нашли
        }
        else {
            k--;  // иначе продолжаем поиск
        }
    }

    return found ? k : -1;  // возвращаем позицию или -1 если не нашли
}

// Преобразование символа операции в числовой код
int ExprTree::operationCode(char ch) {
    switch (ch) {
    case '+': return OP_ADD;   
    case '-': return OP_SUB;   
    case '*': return OP_MUL;    
    case '/': return OP_DIV;   
    case '%': return OP_MOD;  
    case '^': return OP_POW;    
    default: return 0;      // неизвестная операция
    }
}

// Создание узла для числа
Node* ExprTree::createNumberNode(const string& s) {
    int val = stoi(s);     // преобразуем строку в число
    if (val < 1 || val > 30) {   // проверяем диапазон
        cout << "Ошибка: число " << val << " вне диапазона [1; 30]!\n";
        errorFlag = true;    // устанавливаем флаг ошибки
        return nullptr;
    }
    return new Node(val);  // создаём и возвращаем узел
}

// Создание узла для переменной x
Node* ExprTree::createVariableNode() {
    return new Node(VAR_X); // создаём узел со спецкодом
}

// Создание узла для операции
Node* ExprTree::createOperationNode(char oper, Node* left, Node* right) {
    Node* newNode = new Node(operationCode(oper));  // создаём узел с кодом операции
    newNode->left = left;     // присоединяем левое поддерево
    newNode->right = right;     // присоединяем правое поддерево
    return newNode;   // возвращаем узел
}

// Рекурсивное построение дерева выражения из строки
Node* ExprTree::createCalcTree(const string& s) {
    string expr = s;  // копируем строку

    // Удаляем все пробелы из строки
    string temp;
    for (char c : expr) {
        if (c != ' ') temp += c;
    }
    expr = temp;

    // Если выражение обёрнуто в парные скобки, удаляем их
    if (expr.length() > 0 && expr[expr.length() - 1] == ')' &&
        expr[0] == '(' && searchBracket(expr, expr.length() - 1) == 0) {
        expr.erase(0, 1);       // удаляем первую скобку
        expr.erase(expr.length() - 1, 1);    // удаляем последнюю скобку
    }

    // Ищем операцию в порядке убывания приоритета
    int k = searchOperation(expr, 1);         // ищем + или -
    if (k == -1) k = searchOperation(expr, 2); // ищем * / %
    if (k == -1) k = searchOperation(expr, 3); // ищем ^

    // Если операция не найдена - это лист
    if (k == -1) {
        if (expr == "x" || expr == "X") {    // если переменная x
            return createVariableNode();
        }
        return createNumberNode(expr); // если число
    }

    // Нашли операцию - разделяем на левую и правую части
    char oper = expr[k];      // запоминаем операцию
    string leftExpr = expr.substr(0, k);       // левая часть выражения
    string rightExpr = expr.substr(k + 1); // правая часть выражения

    // Рекурсивно строим левое и правое поддеревья
    Node* leftTree = createCalcTree(leftExpr);
    Node* rightTree = createCalcTree(rightExpr);

    if (errorFlag) {          // если была ошибка
        deleteTree(leftTree);    // удаляем левое поддерево
        deleteTree(rightTree);   // удаляем правое поддерево
        return nullptr;  // возвращаем пустой указатель
    }

    return createOperationNode(oper, leftTree, rightTree);  // создаём узел операции
}

// Вычисление значения выражения
int ExprTree::evaluate(Node* node, int x) {
    if (!node || errorFlag) return 0;  // если узел пустой или была ошибка

    if (node->data == VAR_X) return x;    // если переменная x - возвращаем её значение
    if (node->data >= 0) return node->data;  // если число - возвращаем его

    int leftVal = evaluate(node->left, x);  // вычисляем левое поддерево
    int rightVal = evaluate(node->right, x);  // вычисляем правое поддерево

    if (errorFlag) return 0;   // если ошибка - выходим

    // Выполняем операцию в зависимости от кода
    switch (node->data) {
    case OP_ADD:
        return leftVal + rightVal;          
    case OP_SUB:
        return leftVal - rightVal;             
    case OP_MUL:
        return leftVal * rightVal;         
    case OP_DIV:
        if (rightVal == 0) {                 
            cout << "Ошибка: деление на 0!\n";
            errorFlag = true;
            return 0;
        }
        return leftVal / rightVal;  // целочисленное деление
    case OP_MOD:
        if (rightVal == 0) {       
            cout << "Ошибка: остаток от деления на 0!\n";
            errorFlag = true;
            return 0;
        }
        return leftVal % rightVal; // остаток от деления
    case OP_POW:
        if (rightVal < 0) {                    
            cout << "Ошибка: отрицательный показатель степени!\n";
            errorFlag = true;
            return 0;
        }
        int result = 1;
        for (int i = 0; i < rightVal; i++) {    // возведение в степень через цикл
            result *= leftVal;
        }
        return result;
    }
    return 0;
}

// метод вычисления
int ExprTree::calculate(int x) {
    errorFlag = false;          // сбрасываем флаг ошибки
    return evaluate(root, x);   // запускаем вычисление
}

// Проверка наличия переменной x в поддереве
bool ExprTree::hasVariable(Node* node) {
    if (!node) return false;     // пустой узел - нет переменной
    if (node->data == VAR_X) return true;   // нашли переменную
    return hasVariable(node->left) || hasVariable(node->right);  // ищем в поддеревьях
}

// Преобразование дерева: замена поддеревьев с x на значения
Node* ExprTree::transformTree(Node* node, int x) {
    if (!node) return nullptr;   // пустой узел

    bool hadVariable = hasVariable(node);  // запоминаем, была ли переменная

    node->left = transformTree(node->left, x);  // преобразуем левое поддерево
    node->right = transformTree(node->right, x);  // преобразуем правое поддерево

    if (node->data == VAR_X) { // если узел - переменная x
        node->data = x;   // заменяем на число
        return node;
    }

    // Если это операция, в поддереве была переменная, и оба потомка - числа
    if (node->data < 0 && node->left && node->right && hadVariable) {
        bool leftLeaf = (node->left->left == nullptr && node->left->right == nullptr);
        bool rightLeaf = (node->right->left == nullptr && node->right->right == nullptr);

        // Если оба потомка - листья-числа, вычисляем значение
        if (leftLeaf && rightLeaf &&
            node->left->data >= 0 && node->right->data >= 0) {

            int result = evaluate(node, x);    // вычисляем значение
            deleteTree(node->left);   // удаляем левое поддерево
            deleteTree(node->right);  // удаляем правое поддерево
            node->left = nullptr;   // обнуляем указатель
            node->right = nullptr;    // обнуляем указатель
            node->data = result;  // заменяем операцию на число
        }
    }

    return node;
}

// метод преобразования
void ExprTree::transform(int x) {
    errorFlag = false;     // сбрасываем флаг ошибки
    root = transformTree(root, x);  // запускаем преобразование
}

// Преобразование кода узла в строку для вывода
static string nodeToString(int data) {
    switch (data) {
    case OP_ADD: return "+"; 
    case OP_SUB: return "-";  
    case OP_MUL: return "*";  
    case OP_DIV: return "/";        
    case OP_MOD: return "%";      
    case OP_POW: return "^";       
    case VAR_X: return "x";        
    default: return to_string(data); // число
    }
}

// Рекурсивный вывод дерева в консоль (повёрнутое)
void ExprTree::printTree(Node* node, int level, bool isRight) {
    if (!node) return;                                

    printTree(node->right, level + 1, true);          

    for (int i = 0; i < level; i++)                 
        cout << "        ";

    if (level == 0)                                 
        cout << "—— ";
    else if (isRight)                                
        cout << "/—— ";
    else                                          
        cout << "\\—— ";

    cout << nodeToString(node->data) << endl;         

    printTree(node->left, level + 1, false);          
}

// Вывод дерева в файл с отступами по 8 позиций
void ExprTree::printTreeToFile(Node* node, int level, ofstream& fout) {
    if (!node) return; // пустой узел

    printTreeToFile(node->right, level + 1, fout);   // сначала правое поддерево

    fout << string(level * 8, ' ');    // отступы
    fout << setw(3) << right << nodeToString(node->data) << endl;  // выравнивание по правому краю

    printTreeToFile(node->left, level + 1, fout);   // потом левое поддерево
}

// Рекурсивный инфиксный обход с скобками
void ExprTree::inorderRec(Node* node) {
    if (!node) return;    // пустой узел

    if (node->data < 0) cout << "(";   // открывающая скобка для операции

    inorderRec(node->left);     // обход левого поддерева
    cout << nodeToString(node->data) << " ";   // вывод текущего узла
    inorderRec(node->right);    // обход правого поддерева

    if (node->data < 0) cout << ")";  // закрывающая скобка
}


void ExprTree::print() {
    if (!root) {
        cout << "Дерево пустое!\n";
        return;
    }
    printTree(root, 0, false);    
}


void ExprTree::inorder() {
    if (!root) return;
    cout << "\nИнфиксная запись:\n";
    inorderRec(root);           
    cout << endl;
}


void ExprTree::solve(const string& expr, int x, const string& outputFile) {
    cout << "\nВыражение: " << expr << endl;     
    cout << "x = " << x << endl;                  

    root = createCalcTree(expr);               

    if (!root || errorFlag) {                    
        cout << "Ошибка построения дерева!\n";
        return;
    }

    errorFlag = false;
    int result = evaluate(root, x); // вычисляем значение

    if (errorFlag) {                      
        cout << "Вычисление прервано из-за ошибки!\n";
        return;
    }

    cout << "\n=== ИСХОДНОЕ ДЕРЕВО ===\n";
    print();           // выводим исходное дерево
    cout << "\nЗначение выражения: " << result << endl;

    transform(x);     // преобразуем дерево

    if (errorFlag) {                              
        cout << "Преобразование прервано из-за ошибки!\n";
        return;
    }

    cout << "\n=== ПРЕОБРАЗОВАННОЕ ДЕРЕВО ===\n";
    print();             // выводим преобразованное дерево
    inorder();  // выводим инфиксную запись

    ofstream fout(outputFile);                    
    if (!fout) {
        cout << "Ошибка открытия файла!\n";
        return;
    }

  
    fout << "Выражение: " << expr << endl;
    fout << "x = " << x << endl;
    fout << "Результат: " << result << endl;
    fout << "\nПреобразованное дерево:\n";
    fout << string(60, '=') << endl;
    printTreeToFile(root, 0, fout);               
    fout.close();

    cout << "\nРезультат записан в файл " << outputFile << endl;
}


void ExprTree::inputKeyboard() {
    cout << "\n=========================================\n";
    cout << "   ВВОД ВЫРАЖЕНИЯ В ИНФИКСНОЙ ФОРМЕ\n";
    cout << "=========================================\n";
    cout << "Операции: +, -, *, /, %, ^\n";
    cout << "Операнды: числа (1-30) и переменная x\n\n";

    cin.ignore();                                 
    string expr;
    cout << "Введите выражение: ";
    getline(cin, expr);                            

    int x = Check::safeInt("Введите значение x: "); 

    string outputFile;
    cout << "Имя файла для вывода результатов: ";
    getline(cin, outputFile);                      
    if (outputFile.empty()) outputFile = "FN2.txt"; 

    solve(expr, x, outputFile);                     
}

// Ввод выражения из файла
void ExprTree::inputFile(const string& filename) {
    ifstream fin(filename);                       
    if (!fin) {
        cout << "Ошибка открытия файла " << filename << "!\n";
        return;
    }

    string expr;
    int x;

    getline(fin, expr);                            
    if (!(fin >> x)) {                             
        cout << "Ошибка: не указано значение x!\n";
        fin.close();
        return;
    }
    fin.close();

    cout << "Прочитано из файла:\n";
    cout << "Выражение: " << expr << endl;
    cout << "x = " << x << endl;

    string outputFile = "FN2.txt";            
    solve(expr, x, outputFile);               
}

// Рекурсивная генерация случайного выражения
string ExprTree::generateRandomExpr(int depth, int maxDepth) {
    // Базовый случай: достигли максимальной глубины - генерируем лист
    if (depth >= maxDepth) {
        if (rand() % 2 == 0) {
            return "x";  // возвращаем переменную x
        }
        else {
            return to_string(rand() % 30 + 1);       // возвращаем число 1-30
        }
    }

    // Вероятность создать операцию (уменьшается с глубиной)
    int opChance = 70 - depth * 10;
    if (opChance < 20) opChance = 20;

    // Генерируем операцию или лист
    if (rand() % 100 < opChance) {
        char ops[] = { '+', '-', '*', '/', '%', '^' };
        char op = ops[rand() % 6];                  // случайная операция

        string left, right;

        if (op == '^') {
            // Для степени: основание - число 1-5 или x
            if (rand() % 2 == 0) {
                left = "x";
            }
            else {
                left = to_string(rand() % 5 + 1);
            }
            // Показатель степени: небольшое неотрицательное число 0-4
            right = to_string(rand() % 5);
        }
        else {
            // Для остальных операций рекурсивно генерируем подвыражения
            left = generateRandomExpr(depth + 1, maxDepth);
            right = generateRandomExpr(depth + 1, maxDepth);
        }

        // С вероятностью 50% добавляем скобки
        if (rand() % 2 == 0) {
            return "(" + left + " " + op + " " + right + ")";
        }
        else {
            return left + " " + op + " " + right;
        }
    }
    else {
        // Генерируем лист (x или число)
        if (rand() % 2 == 0) {
            return "x";
        }
        else {
            return to_string(rand() % 30 + 1);
        }
    }
}

//  случайной генерации
void ExprTree::inputRandom() {
    using namespace std;

    srand(time(0));

    cout << "\n=========================================\n";
    cout << "        СЛУЧАЙНАЯ ГЕНЕРАЦИЯ\n";
    cout << "=========================================\n";

    int maxDepth = Check::safeIntRange("Максимальная глубина дерева (1-8): ", 1, 8);

    string expr;
    int attempts = 0;
    bool valid = false;

    do {
        expr = generateRandomExpr(0, maxDepth); 
        attempts++;

        if (!expr.empty()) {
            valid = true;   // просто проверяем что не пустое
        }

        if (attempts > 10) {   // защита от бесконечного цикла
            expr = "x + 1";  // запасной вариант
            valid = true;
        }

    } while (!valid);

    int x = rand() % 30 + 1;   // случайное x от 1 до 30

    cout << "\nСгенерированное выражение: " << expr << endl;
    cout << "x = " << x << endl;

    string outputFile;
    cout << "Имя файла для вывода результатов: ";
    cin >> outputFile;                              // ввод имени файла
    if (outputFile.empty()) outputFile = "FN2.txt";

    solve(expr, x, outputFile);    // запускаем решение
}