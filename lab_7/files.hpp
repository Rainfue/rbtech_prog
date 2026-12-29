#pragma once
#include "lab.hpp"
#include <filesystem>

inline bool validDate(const std::string& s) {
    if (s.size()!=10 || s[4]!='-' || s[7]!='-') return false;
    for (int i = 0; i < 10; ++i)
        if (i != 4 && i != 7 && (s[i] < '0' || s[i] > '9')) return false;
    int y = std::stoi(s.substr(0,4));
    int m = std::stoi(s.substr(5,2));
    int d = std::stoi(s.substr(8,2));
    if (y == 0 || m < 1 || m > 12) return false;
    int days[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
    if (y%400 == 0 || (y%4 == 0 && y%100 != 0)) days[2] = 29;
    return d >= 1 && d <= days[m];
}

inline std::string dateInput(std::string prompt) {
    for (;;) {
        auto s = readLine(prompt + " (ГГГГ-ММ-ДД): ");
        if (validDate(s)) return s;
        std::cout << "Неверная дата\n";
    }
}

inline std::ifstream openData(const std::string& name) {
    std::ifstream input;
    if (std::filesystem::exists(name)) {
        input.open(name, std::ios::binary);
        if (!input) throw std::runtime_error("Не удалось открыть " + name);
        input.exceptions(std::ios::badbit);
    }
    return input;
}

// Заменяем файл только после успешной записи и закрытия.
template<class Writer>
void saveFile(const std::string& name, Writer write) {
    std::string temp = name + ".tmp";
    std::ofstream out(temp, std::ios::binary);
    if (!out) throw std::runtime_error("Нет доступа к " + temp);
    write(out);
    out.close();
    if (!out) throw std::runtime_error("Ошибка записи " + temp);
    std::filesystem::rename(temp,name);
}

inline void checkData(bool valid) {
    if (!valid) throw std::runtime_error("Повреждён файл данных. Запись отменена.");
}
