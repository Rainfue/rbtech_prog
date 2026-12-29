#include "lab.hpp"

namespace lab {
using namespace std;

int myStrlen(const char* str) {
    const char* p = str;
    while (*p) ++p;
    return int(p - str);
}

bool myStreq(const char* a, const char* b) {
    while (*a && *a == *b) {
        ++a;
        ++b;
    }
    return *a == *b;
}

void myStrcpy(char* dest, const char* src) {
    while (*src) *dest++ = *src++;
    *dest = 0;
}

void myStrcat(char* dest, const char* src) {
    myStrcpy(dest + myStrlen(dest), src);
}

int countVowelsCStr(const char* str) {
    int n = 0;
    while (*str) {
        char c = char(tolower(*str++));
        if (c == 'a' || c == 'e' || c == 'i'
            || c == 'o' || c == 'u') ++n;
    }
    return n;
}

void toUpperCStr(char* str) {
    while (*str) {
        *str = char(toupper(*str));
        ++str;
    }
}

void task6() {
    char a[L+1], b[L+1], buf[2*L+1];
    myStrcpy(a, text("Строка 1 (ASCII): ").c_str());
    myStrcpy(b, text("Строка 2 (ASCII): ").c_str());
    cout << "Длина: " << myStrlen(a) << endl;
    cout << "Равны: " << (myStreq(a,b) ? "да" : "нет")
         << endl;
    myStrcpy(buf,a);
    cout << "Копия: " << buf << endl;
    myStrcat(buf,b);
    cout << "Объединение: " << buf << endl;
    cout << "Гласных: " << countVowelsCStr(a) << endl;
    toUpperCStr(a);
    cout << "Верхний регистр: " << a << endl;
}

}