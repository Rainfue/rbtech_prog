#include "lab.hpp"
using namespace std;

#include "letters.hpp"

char32_t shiftLetter(char32_t c, int shift) {
    static const u32string alphabets[] = {
        U"abcdefghijklmnopqrstuvwxyz", U"ABCDEFGHIJKLMNOPQRSTUVWXYZ",
        U"абвгдеёжзийклмнопрстуфхцчшщъыьэюя",
        U"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"
    };
    for (const auto& alphabet : alphabets) {
        auto pos = alphabet.find(c);
        if (pos == u32string::npos) continue;
        int n = int(alphabet.size());
        // При отрицательном сдвиге индекс тоже должен быть неотрицательным.
        return alphabet[(int(pos) + shift % n + n) % n];
    }
    return c;
}

void task2() {
    auto text = decode(readLine("Текст: ",true,4096));
    int shift = number("Сдвиг: ",-1000000,1000000);
    map<char32_t,int> freq;
    u32string shifted, word;
    vector<u32string> palindromes;
    int words = 0, digits = 0, sentences = 0;
    bool content = false;
    for (char32_t c : text) {
        ++freq[c];
        shifted += shiftLetter(c,shift);
        if (c >= U'0' && c <= U'9') ++digits;
        if (letter(c) || (c >= U'0' && c <= U'9')) content = true;
        if (c == U'.' || c == U'!' || c == U'?') {
            if (content) ++sentences;
            content = false;
        }
    }
    if (content) ++sentences;
    // Пробел в конце завершает последнее слово.
    for (char32_t c : text + U" ") {
        if (letter(c)) word += lowerLetter(c);
        else if (!word.empty()) {
            ++words;
            if (equal(word.begin(),word.end(),word.rbegin()))
                palindromes.push_back(word);
            word.clear();
        }
    }
    cout << "После сдвига: " << encode(shifted) << "\nЧастоты:\n";
    for (auto p : freq)
        cout << (p.first == ' ' ? "пробел" : encode({p.first})) << ": " << p.second << endl;
    cout << "Палиндромы: ";
    for (const auto& w : palindromes) cout << encode(w) << ' ';
    cout << "\nСимволов: " << text.size() << ", слов: " << words
         << ", предложений: " << sentences << ", цифр: " << digits << endl;
}
