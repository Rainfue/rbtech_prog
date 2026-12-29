#pragma once

#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <cctype>

namespace lab {
const int N = 100, M = 15, L = 200;
using Matrix = int[M][M];

void task1();
void task2();
void task3();
void task4();
void task5();
void task6();
void task7();
void task8();

inline std::string line(std::string prompt) {
    std::cout << prompt;
    std::string s;
    if (!std::getline(std::cin, s)) std::exit(0);
    return s;
}

inline int ask(std::string prompt, int lo, int hi) {
    while (true) {
        std::istringstream in(line(prompt));
        int x;
        char extra;
        if (in >> x && !(in >> extra)
            && lo <= x && x <= hi) return x;
        std::cout << "Введите целое число от " << lo
             << " до " << hi << std::endl;
    }
}

inline std::string text(std::string prompt, bool one = false) {
    while (true) {
        std::string s = line(prompt);
        bool ok = one ? s.size() == 1 : s.size() <= L;
        for (unsigned char c : s)
            if (c < 32 || c > 126) ok = false;
        if (ok) return s;
        std::cout << (one ? "Нужен один символ ASCII."
                     : "До 200 печатных символов ASCII.")
             << std::endl;
    }
}

inline char symbol(std::string prompt) {
    return text(prompt, true)[0];
}

inline void printArray(const int a[], int n) {
    for (int i = 0; i < n; ++i) std::cout << a[i] << ' ';
    std::cout << std::endl;
}

inline void fillMatrixRandom(Matrix& a, int r, int c) {
    for (int i = 0; i < r; ++i)
        for (int j = 0; j < c; ++j)
            a[i][j] = std::rand() % 10;
}

inline void printMatrix(const Matrix& a, int r, int c) {
    for (int i = 0; i < r; ++i) printArray(a[i], c);
}

inline void init(Matrix& a, int& r, int& c) {
    r = ask("Строк: ", 1, M);
    c = ask("Столбцов: ", 1, M);
    fillMatrixRandom(a,r,c);
    printMatrix(a,r,c);
}

} // namespace lab
