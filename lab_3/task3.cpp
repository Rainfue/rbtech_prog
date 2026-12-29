#include "lab.hpp"

namespace lab {
using namespace std;

void fillRandom(int a[], int n) {
    for (int i = 0; i < n; ++i)
        a[i] = 1 + rand() % 100;
}

void splitEvenOdd(const int a[], int n, int even[],
                  int& e, int odd[], int& o) {
    e = o = 0;
    for (int i = 0; i < n; ++i) {
        if (a[i] % 2 == 0) even[e++] = a[i];
        else odd[o++] = a[i];
    }
}

int maxEven(const int a[], int n) {
    int best = -1;
    for (int i = 0; i < n; ++i)
        if (a[i] % 2 == 0 && a[i] > best)
            best = a[i];
    return best;
}

int minOdd(const int a[], int n) {
    int best = -1;
    for (int i = 0; i < n; ++i)
        if (a[i] % 2 && (best == -1 || a[i] < best))
            best = a[i];
    return best;
}

void task3() {
    int a[N], even[N], odd[N], e, o;
    int n = ask("Размер: ", 1, N);
    fillRandom(a, n);
    printArray(a, n);
    splitEvenOdd(a, n, even, e, odd, o);
    cout << "Чётные: ";
    printArray(even, e);
    cout << "Нечётные: ";
    printArray(odd, o);
    cout << "Максимум чётных: " << maxEven(a,n)
         << endl;
    cout << "Минимум нечётных: " << minOdd(a,n)
         << endl;
}

}