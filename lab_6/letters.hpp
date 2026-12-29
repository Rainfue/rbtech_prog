#pragma once
#include <codecvt>
#include <locale>
#include <string>

// В UTF-8 русская буква занимает несколько байтов.
inline std::u32string decode(const std::string& s) {
    std::wstring_convert<std::codecvt_utf8<char32_t>, char32_t> cv;
    auto result = cv.from_bytes(s);
    if (cv.converted() != s.size()) throw std::runtime_error("Неполный символ UTF-8");
    return result;
}

inline std::string encode(const std::u32string& s) {
    std::wstring_convert<std::codecvt_utf8<char32_t>, char32_t> cv;
    return cv.to_bytes(s);
}

inline char32_t lowerLetter(char32_t c) {
    if (c == U'Ё') return U'ё';
    if ((c >= U'А' && c <= U'Я') || (c >= U'A' && c <= U'Z')) return c + 32;
    return c;
}

inline bool letter(char32_t c) {
    c = lowerLetter(c);
    return (c >= U'а' && c <= U'я') || c == U'ё' || (c >= U'a' && c <= U'z');
}
