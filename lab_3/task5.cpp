#include "lab.hpp"

namespace lab {
using namespace std;

int countChar(const string& s, char c) {
    int n = 0;
    for (char x : s) if (x == c) ++n;
    return n;
}

int countWords(const string& s) {
    int n = 0;
    bool start = true;
    for (char x : s) {
        if (start && x != ' ') ++n;
        start = x == ' ';
    }
    return n;
}

string removeChar(const string& s, char c) {
    string r;
    for (char x : s) if (x != c) r += x;
    return r;
}

string replaceChar(const string& s, char from, char to) {
    string r = s;
    for (char& x : r) if (x == from) x = to;
    return r;
}

string capitalizeWords(const string& s) {
    string r = s;
    bool start = true;
    for (char& x : r) {
        if (start) x = char(toupper(x));
        start = x == ' ';
    }
    return r;
}

string longestWord(const string& s) {
    string word, best;
    for (char x : s) {
        if (x == ' ') word.clear();
        else word += x;
        if (word.size() > best.size()) best = word;
    }
    return best;
}

void task5() {
    string s = text("Строка (ASCII): ");
    char c = symbol("Искомый символ: ");
    char t = symbol("Заменить на: ");
    cout << "Вхождений: " << countChar(s,c) << endl
         << "Слов: " << countWords(s) << endl
         << "Удаление: " << removeChar(s,c) << endl
         << "Замена: " << replaceChar(s,c,t) << endl
         << "Регистр: " << capitalizeWords(s) << endl
         << "Длиннейшее: " << longestWord(s) << endl;
}

}