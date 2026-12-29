#include <iostream>

using namespace std;

int main()
{
    int number;

    cout << "Введите число: ";
    cin >> number;
    cout << number << " - чётное? " << (number % 2 == 0 ? "Да": "Нет") << endl;
    cout << "Делится на 5? " << (number % 5 == 0 ? "Да": "Нет") << endl;
    cout << "Принадлежит диапазону [10, 50]? " << (10 <= number && number <= 50 ? "Да": "Нет") << endl;

    return 0;
}