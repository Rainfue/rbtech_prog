#include <iostream>

using namespace std;

int main()
{
    int a, b;
    char op;

    cout << "Введите первое число: ";
    cin >> a;

    cout << "Введите оператор (+, -, *, /, %): ";
    cin >> op;

    cout << "Введите второе число: ";
    cin >> b;

    switch (op)
    {
        case '+':
            cout << "Результат: " << a + b << endl;
            break;

        case '-':
            cout << "Результат: " << a - b << endl;
            break;

        case '*':
            cout << "Результат: " << a * b << endl;
            break;

        case '/':
            if (b != 0)
                cout << "Результат: " << double(a) / b << endl;
            else
                cout << "Ошибка: деление на ноль!" << endl;
            break;

        case '%':
            if (b != 0)
                cout << "Результат: " << a % b << endl;
            else
                cout << "Ошибка: деление на ноль!" << endl;
            break;

        default:
            cout << "Ошибка: неизвестный оператор!" << endl;
    }

    return 0;
}