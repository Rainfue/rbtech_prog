#include "lab.hpp"

namespace lab {
using namespace std;

void row(int spaces, int width, char c) {
    for (int j = 0; j < spaces; ++j) cout << ' ';
    for (int j = 0; j < width; ++j) cout << c;
    cout << endl;
}

void drawFirTree(int height, char needle, char trunk) {
    for (int i = 0; i < height; ++i)
        row(height - i - 1, 2*i + 1, needle);
    for (int i = 0; i < 2; ++i)
        row(height - 1, 1, trunk);
}

void drawDiamond(int size, char symbol) {
    for (int i = 1 - size; i < size; ++i)
        row(abs(i), 2*(size - abs(i)) - 1, symbol);
}

void task2() {
    int h = ask("Высота: ", 1, 40);
    char c = symbol("Хвоя: ");
    drawFirTree(h, c, symbol("Ствол: "));
    int n = ask("Размер ромба: ", 1, 40);
    drawDiamond(n, symbol("Символ ромба: "));
}

}