#include "lab.hpp"

namespace lab {
using namespace std;

void findValue(const Matrix& a, int r, int c, int x,
               int& n, int& row, int& col) {
    n = 0;
    row = col = -1;
    for (int i = 0; i < r; ++i)
        for (int j = 0; j < c; ++j)
            if (a[i][j] == x) {
                if (n == 0) {
                    row = i;
                    col = j;
                }
                ++n;
            }
}

void replaceValue(Matrix& a, int r, int c, int x, int y) {
    for (int i = 0; i < r; ++i)
        for (int j = 0; j < c; ++j)
            if (a[i][j] == x) a[i][j] = y;
}

void task7() {
    Matrix a;
    int r, c, n, i, j;
    init(a,r,c);
    int x = ask("Найти: ", 0, 9);
    findValue(a,r,c,x,n,i,j);
    cout << "Вхождений: " << n << endl;
    if (!n) return;
    cout << "Строка " << i+1 << ", столбец " << j+1
         << endl;
    int y = ask("Заменить на: ", -9999, 9999);
    replaceValue(a,r,c,x,y);
    printMatrix(a,r,c);
}

}