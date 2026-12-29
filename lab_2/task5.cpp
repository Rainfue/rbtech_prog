#include <iostream>

using namespace std;

int main()
{
    const float dollar = 82;
    float sum;

    cout << "Введите сумму в рублях: ";
    cin >> sum;

    cout << sum << " в рублях: " << sum / dollar << endl;

    return 0;
}