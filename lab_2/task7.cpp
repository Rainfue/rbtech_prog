#include <iostream>

using namespace std;

int main()
{
    int x = 5;

    int a = ++x;  // префиксный
    int b = x++;  // постфиксный
    cout << "Сумма: " << a + b << endl;
    cout << "Окончательное значение: " << x << endl;
    return 0;
}