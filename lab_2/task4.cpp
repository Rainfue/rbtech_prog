#include <iostream>

using namespace std;

int main()
{
    double length, width;

    cout << "Введите длину: ";
    cin >> length;
    cout << "Введите ширину: ";
    cin >> width;

    cout << "Площадь прямоугольника: " << length * width << endl;

    return 0;
}