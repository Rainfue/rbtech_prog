#include <iostream>

using namespace std;

int main()
{   
    int number;

    cout << "Введите двухзначное число: ";
    cin >> number;

    int tens = number / 10;
    int ones = number % 10;

    cout << "В числе " << number << ": " << "десятков - " << tens << ", единиц - " << ones;

    return 0;
}