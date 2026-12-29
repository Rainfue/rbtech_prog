#include "lab.hpp"

using namespace std;
using namespace lab;

int main() {
    srand(unsigned(time(nullptr)));
    while (true) {
        cout << "=== ЛАБОРАТОРНАЯ РАБОТА 3 ===\n"
             << "1. Подсчёт цифр и разрядов числа\n"
             << "2. Ёлочка из символов\n"
             << "3. Массив: чётные и нечётные\n"
             << "4. Сдвиг массива\n"
             << "5. Строка: подсчёт и замена\n"
             << "6. Строки C-style: указатели\n"
             << "7. Матрица: поиск и замена\n"
             << "8. Матрица: диагонали\n0. Выход\n";
        int t = ask("Выберите задачу: ", 0, 8);
        if (!t) return 0;
        do {
            switch (t) {
                case 1: task1(); break;
                case 2: task2(); break;
                case 3: task3(); break;
                case 4: task4(); break;
                case 5: task5(); break;
                case 6: task6(); break;
                case 7: task7(); break;
                case 8: task8(); break;
            }
            cout << "Задача завершена.\n"
                 << "1. Выполнить задачу ещё раз\n"
                 << "2. Вернуться в главное меню\n";
        } while (ask("Выберите действие: ",1,2) == 1);
    }
}
