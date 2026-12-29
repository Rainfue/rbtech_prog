#include "lab.hpp"
using namespace std;

int main() {
    srand(static_cast<unsigned>(time(nullptr)));
    try {
        while (true) {
            cout << "\n=== ЛАБОРАТОРНАЯ РАБОТА 6 ===\n"
                 << "1. Умный анализатор успеваемости\n"
                 << "2. Текст-шифровальщик\n"
                 << "3. База данных студентов\n"
                 << "4. Система управления библиотекой\n"
                 << "0. Выход\n";
            int choice = number("Выберите задачу: ", 0, 4);
            if (choice == 0) return 0;
            do {
                try {
                    switch (choice) {
                        case 1: task1(); break;
                        case 2: task2(); break;
                        case 3: task3(); break;
                        case 4: task4(); break;
                    }
                } catch (const bad_alloc&) {
                    cout << "Недостаточно памяти.\n";
                } catch (const exception& e) {
                    cout << "Ошибка: " << e.what() << '\n';
                }
                cout << "\n1. Выполнить задачу ещё раз\n2. Вернуться в главное меню\n";
            } while (number("Выберите действие: ", 1, 2) == 1);
        }
    } catch (EndInput&) {
        return 0;
    }
}
