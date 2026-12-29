#include <iostream>

using namespace std;

int main()
{
    bool a = true;
    bool b = false;
    bool c = true;

    cout << ( (a && !b) || (c && !a) ) && (b || !c);

    return 0;
}