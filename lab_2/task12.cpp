#include <iostream>
#include <iomanip>

using namespace std;

int main()
{
    int totalSeconds;

    cout << "Введите количество секунд: ";
    cin >> totalSeconds;

    int seconds = totalSeconds % 60;
    int minutes = totalSeconds / 60 % 60;
    int hours = totalSeconds / 3600 % 24;
    int days = totalSeconds / 86400;

    cout << setfill('0');

    cout << days << ":"
         << setw(2) << hours << ":"
         << setw(2) << minutes << ":"
         << setw(2) << seconds << endl;

    return 0;
}