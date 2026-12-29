#include "lab.hpp"
using namespace std;

void task1() {
    const int size = 15;
    int grades[size], count[6] = {}, sum = 0;
    cout << "Оценки: ";
    for (int& grade : grades) {
        grade = 2 + rand() % 4;
        ++count[grade];
        sum += grade;
        cout << grade << ' ';
    }
    int mode = 2;
    for (int grade = 2; grade <= 5; ++grade) {
        cout << "\nОценка " << grade << ": " << count[grade];
        if (count[grade] > count[mode]) mode = grade;
    }
    cout << "\nСредний балл: " << double(sum) / size
         << "\nНеуспевающих: " << count[2]
         << "\nОтличников: " << 100.0 * count[5] / size << "%\nМода: ";
    for (int g = 2; g <= 5; ++g)
        if (count[g] == count[mode]) cout << g << ' ';
    cout << endl;
}
