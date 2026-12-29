#include "lab.hpp"

namespace lab {
using namespace std;

int sumMainDiagonal(const Matrix& a, int r, int c) {
    int s = 0;
    for (int i = 0; i < r && i < c; ++i) s += a[i][i];
    return s;
}

int sumSecondaryDiagonal(const Matrix& a, int r, int c) {
    int s = 0;
    for (int i = 0; i < r && i < c; ++i)
        s += a[i][c-1-i];
    return s;
}

int sumAboveMain(const Matrix& a, int r, int c) {
    int s = 0;
    for (int i = 0; i < r; ++i)
        for (int j = i+1; j < c; ++j) s += a[i][j];
    return s;
}

int sumBelowMain(const Matrix& a, int r, int c) {
    int s = 0;
    for (int i = 0; i < r; ++i)
        for (int j = 0; j < i && j < c; ++j)
            s += a[i][j];
    return s;
}

void printDiagonals(const Matrix& a, int r, int c) {
    int mainD[M], side[M], n = r < c ? r : c;
    for (int i = 0; i < n; ++i) {
        mainD[i] = a[i][i];
        side[i] = a[i][c-1-i];
    }
    cout << "Главная: ";
    printArray(mainD,n);
    cout << "Побочная: ";
    printArray(side,n);
}

void task8() {
    Matrix a;
    int r, c;
    init(a,r,c);
    printDiagonals(a,r,c);
    cout << "Сумма главной: "
         << sumMainDiagonal(a,r,c) << endl
         << "Сумма побочной: "
         << sumSecondaryDiagonal(a,r,c) << endl
         << "Выше: " << sumAboveMain(a,r,c) << endl
         << "Ниже: " << sumBelowMain(a,r,c) << endl;
}

}