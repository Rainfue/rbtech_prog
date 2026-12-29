#pragma once
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <stdexcept>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <vector>
#include <map>
#include <fstream>
#include <memory>
#include <numeric>
#include <utility>
#include <limits>

struct EndInput {};

inline std::string readLine(const std::string& prompt, bool empty = false,
                            size_t limit = 200) {
    for (;;) {
        std::cout << prompt;
        std::string s;
        if (!std::getline(std::cin, s)) throw EndInput{};
        if (s.size() <= limit && (empty || s.find_first_not_of(" \t") != std::string::npos))
            return s;
        std::cout << "Проверьте ввод. Ограничение в байтах: " << limit << '\n';
    }
}

// Проверяем всю строку, чтобы ввод 3abc не принимался как 3.
template<class T>
T number(const std::string& prompt, T lo, T hi) {
    for (;;) {
        std::istringstream input(readLine(prompt));
        T x;
        char rest;
        if (input >> x && !(input >> rest) && x >= lo && x <= hi)
            return x;
        std::cout << "Допустимый диапазон от " << lo << " до " << hi << '\n';
    }
}

inline int indexOf(int count) {
    return number("Номер записи: ", 1, count) - 1;
}

void task1();
void task2();
void task3();
void task4();
