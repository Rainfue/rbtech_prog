#include "lab.hpp"

namespace lab {
using namespace std;

void swapValues(int& a, int& b) {
    int t = a;
    a = b;
    b = t;
}

void flip(int* a, int n) {
    for (int i = 0; i < n/2; ++i)
        swapValues(a[i], a[n-1-i]);
}

void rotateLeft(int arr[], int size, int k) {
    k %= size;
    flip(arr, k);
    flip(arr + k, size - k);
    flip(arr, size);
}

void rotateRight(int arr[], int size, int k) {
    rotateLeft(arr, size, size - k % size);
}

void task4() {
    int a[N];
    int n = ask("Размер: ", 1, N);
    for (int i = 0; i < n; ++i)
        a[i] = ask("Элемент: ", -1000000, 1000000);
    printArray(a, n);
    int k = ask("Влево: ", 0, 1000000000);
    rotateLeft(a, n, k);
    printArray(a, n);
    rotateRight(a, n, k);
    k = ask("Вправо: ", 0, 1000000000);
    rotateRight(a, n, k);
    printArray(a, n);
}

} // namespace lab
