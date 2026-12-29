#include "lab.hpp"
using namespace std;

#include "letters.hpp"
const int limit = 200;

void input(char* dest) {
    string s = readLine("Строка (до 200 байт): ",true,limit);
    for (char c : s) *dest++ = c;
    *dest = 0;
}

int normalize(const char* s, char32_t* out) {
    int n = 0;
    for (char32_t c : decode(s))
        if (c != ' ' && c != '\t') out[n++] = lowerLetter(c);
    return n;
}

bool anagram(const char32_t* a, const char32_t* b, int n) {
    bool used[limit] = {};
    for (int i = 0; i < n; ++i) {
        int j = 0;
        while (j < n && (used[j] || a[i] != b[j])) ++j;
        if (j == n) return false;
        used[j] = true;
    }
    return true;
}

void reverseText(char* s) {
    // Переставляем целые буквы, а не отдельные байты UTF-8.
    auto data = decode(s);
    char32_t* first = data.data();
    char32_t* end = first + data.size();
    while (first < end) {
        --end;
        char32_t tmp = *first;
        *first++ = *end;
        *end = tmp;
    }
    for (char c : encode(data)) *s++ = c;
    *s = 0;
}

void task3() {
    char first[limit+1], second[limit+1];
    input(first);
    input(second);
    char32_t a[limit], b[limit];
    int n = normalize(first,a), m = normalize(second,b);
    bool pal = true;
    for (int i = 0; i < n/2; ++i)
        if (a[i] != a[n-1-i]) pal = false;
    cout << "Палиндром: " << (pal ? "да" : "нет")
         << "\nАнаграммы: " << (n == m && anagram(a,b,n) ? "да" : "нет") << endl;
    int words = 0;
    u32string word, longest, clean;
    for (char32_t c : decode(first)) {
        if (letter(c)) {
            if (word.empty()) ++words;
            word += c;
            clean += c;
            if (word.size() > longest.size()) longest = word;
        } else word.clear();
    }
    reverseText(first);
    cout << "Реверс: " << first << "\nСлов: " << words
         << "\nСамое длинное: " << encode(longest)
         << "\nТолько буквы: " << encode(clean) << endl;
}
