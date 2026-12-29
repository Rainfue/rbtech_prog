#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

int main()
{
    srand(time(0));

    int num = rand() % 100;
    int sum = num / 10 + num % 10;

    cout << "Случайное число: " << num << endl;

    cout << "Двузначное? "
         << (num >= 10 ? "Да" : "Нет") << endl;

    cout << "Кратно 3 и 5? "
         << (num % 3 == 0 && num % 5 == 0 ? "Да" : "Нет") << endl;

    cout << "Счастливое? "
         << (sum == 7 || sum == 13 ? "Да" : "Нет") << endl;

    return 0;
}