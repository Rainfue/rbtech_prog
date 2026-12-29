#include "lab.hpp"
using namespace std;

struct Matrix {
    int rows, cols;
    unique_ptr<int[]> storage;
    unique_ptr<int*[]> lines;
    Matrix(int r, int c) : rows(r), cols(c),
        storage(new int[r*c]), lines(new int*[r]) {
        // Строки указывают на разные участки одного блока памяти.
        for (int i = 0; i < r; ++i) lines[i] = storage.get() + i*c;
    }
};

void show(int** a, int rows, int cols) {
    for (int i = 0; i < rows; ++i) {
        int sum = 0;
        for (int j = 0; j < cols; ++j) {
            sum += a[i][j];
            cout << setw(5) << a[i][j];
        }
        cout << " | " << sum << endl;
    }
    cout << "Суммы столбцов:\n";
    for (int j = 0; j < cols; ++j) {
        int sum = 0;
        for (int i = 0; i < rows; ++i) sum += a[i][j];
        cout << setw(5) << sum;
    }
    cout << endl;
}

void task4() {
    int r = number("Строк: ",1,1000);
    int c = number("Столбцов: ",1,1000);
    Matrix source(r,c), result(c,r);
    int** a = source.lines.get();
    int** b = result.lines.get();
    for (int i = 0; i < r; ++i)
        for (int j = 0; j < c; ++j) {
            a[i][j] = rand() % 10;
            b[j][i] = a[i][j];
        }
    cout << "Исходная матрица и суммы строк:\n";
    show(a,r,c);
    cout << "После транспонирования:\n";
    show(b,c,r);
}
