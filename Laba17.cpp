#include <iostream>
#include "t1.h"
#include "t2.h"
#include "ch.h"

int safeInput1(std::string msg, int min, int max) {
    using namespace std;
    int x;
    while (true) {
        cout << msg;
        cin >> x;

        if (cin.fail() || x < min || x > max) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Ошибка! Повторите.\n";
        }
        else {
            cin.ignore(10000, '\n');
            return x;
        }
    }
}
void printCat() {
    std::cout << R"(
           ~             
   ~          /       ~ 
       /\_/\ /       
      ( ^.^ )    ~     
    ~  > w < \         ~
      /     \ \            
     |       | /            ~
 ~   |       |/   ~  
      \_____/       
     ~                  ~
      Мяу - мяу!
)" << std::endl;
}

int main() {
    using namespace std;
    int task;
    setlocale(LC_ALL, "RU");

    do {
        cout << "\n=========================\n";
        cout << "          МЕНЮ\n";
        cout << "=========================\n";
        cout << "1 - Задача 1\n";
        cout << "2 - Задача 2\n";
        cout << "0 - Выход\n";

        task = safeInput1("Ваш выбор: ", 0, 2);

        switch (task) {
        case 1: {
            int input;
            cout << "\n=========================\n";
            cout << "        Задача 1\n";
            cout << "=========================\n";
            cout << "1 - Из файла\n";
            cout << "2 - С клавиатуры\n";
            cout << "3 - Случайная генерация\n";
            cout << "0 - Назад\n";

            input = safeInput1("Ваш выбор: ", 0, 3);

            switch (input) {
            case 1: {
                BinaryTree tree;
                tree.inputFile("filename.txt");
                break;
            }
            case 2: {
                BinaryTree tree;
                tree.inputKeyboard();
                break;
            }
            case 3: {
                BinaryTree tree;
                int depth = safeInput1("Глубина дерева (1-10): ", 1, 10);
                tree.inputRandom(depth);
                break;
            }
            case 0:
                break;
            default:
                cout << "Неверный выбор!\n";
            }
            printCat();
            break;
        }
        case 2: {
            int input;
            cout << "\n=========================\n";
            cout << "        Задача 2\n";
            cout << "=========================\n";
            cout << "1 - Из файла\n";
            cout << "2 - С клавиатуры\n";
            cout << "3 - Генерация\n";
            cout << "0 - Назад\n";

            input = safeInput1("Ваш выбор: ", 0, 3);

            switch (input) {
            case 1: {
                ExprTree tree;
                string filename;
                cout << "Имя файла с выражением: ";
                cin >> filename;
                tree.inputFile(filename);
                break;
            }
            case 2: {
                ExprTree tree;
                tree.inputKeyboard();
                break;
            }
            case 3: {
                ExprTree tree;
                tree.inputRandom();
                break;
            }
            }
            printCat();
            break;
        }
        case 0:
            cout << "Выход\n";
            break;
        default:
            cout << "Неверный выбор!\n";
        }
    } while (task != 0);

    return 0;
}