#include "lab.hpp"

namespace lab {
using namespace std;

bool isLucky(int number) {
    int diff = 0, i = 0;
    while (i < 6) {
        int digit = number % 10;
        diff += (i < 3 ? digit : -digit);
        number /= 10;
        ++i;
    }
    return diff == 0;
}

int countLuckyInRange(int from, int to) {
    int count = 0;
    while (from <= to)
        if (isLucky(from++)) ++count;
    return count;
}

void printFirstNLucky(int n) {
    int x = 0;
    cout << setfill('0');
    while (n > 0 && x <= 999999) {
        if (isLucky(x)) {
            cout << setw(6) << x << ' ';
            --n;
        }
        ++x;
    }
    cout << setfill(' ') << endl;
}

void task1() {
    int x = ask("Номер билета: ", 0, 999999);
    cout << (isLucky(x) ? "Счастливый" : "Обычный")
         << endl;
    int a = ask("Начало: ", 0, 999999);
    int b = ask("Конец: ", a, 999999);
    cout << "Количество: " << countLuckyInRange(a,b)
         << endl;
    int n = ask("Сколько вывести? ", 1, 55252);
    printFirstNLucky(n);
}

}